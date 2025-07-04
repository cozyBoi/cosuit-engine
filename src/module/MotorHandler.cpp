#include "MotorHandler.hpp"
#include "CanDriver.hpp"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <exception>
#include "MotorConfigFailException.hpp"
#include "MotorInitFailException.hpp"
#include "MotorUnknownEventException.hpp"
#include "MotorStateErrorException.hpp"
using json = nlohmann::json;

bool MotorHandler::init(std::string motorConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr){
    logger_.log("MotorHandler init");
    errorSinkPtr_ = errorSinkPtr;

    std::ifstream motorConfigFile(motorConfigPath);
    json motorJson = json::parse(motorConfigFile);
    if(!config_.parse(motorJson)){
        errorSinkPtr_->throwException(std::make_exception_ptr(MotorConfigFailException()));
        return false;
    }

    left_motor_id_ = config_.left_motor_id;
    right_motor_id_ = config_.right_motor_id;
    motor_type_ = config_.motor_type;
    current_params_ = config_.current_params;
    MOTOR_TIMEOUT_MS = config_.timeout_ms;
    MAX_ZERO_RETRY = config_.max_zero_retry;

    lcmDriver_.setCallback(
        [&](gaitEvent ge){
            this->control(ge);
        }
    );

    if(!isValidState(enableMotor(left_motor_id_))){
        errorSinkPtr_->throwException(std::make_exception_ptr(MotorInitFailException()));
        return false;
    }
    if(!isValidState(enableMotor(right_motor_id_))){
        errorSinkPtr_->throwException(std::make_exception_ptr(MotorInitFailException()));
        return false;
    }

    is_motor_enabled_[left_motor_id_] = true;
    is_motor_enabled_[right_motor_id_] = true;
    return true;
}

void MotorHandler::deInit(){
    disableMotor(left_motor_id_);
    disableMotor(right_motor_id_);

    is_motor_enabled_[left_motor_id_] = false;
    is_motor_enabled_[right_motor_id_] = false;
}

void MotorHandler::control(gaitEvent ge){
    motorCommand command;
    if(ge.gp == gaitPhase::HEEL_STRIKE){
        command = config_.activeCmd;
    }
    else if(ge.gp == gaitPhase::TOE_OFF){
        command = config_.deactiveCmd;
    }
    else{
        errorSinkPtr_->throwException(std::make_exception_ptr(MotorUnknownEventException()));
        return;
    }

    int motor_id;
    if(ge.ls == legSide::LEFT){
        motor_id = left_motor_id_;
    }
    else if(ge.ls == legSide::RIGHT){
        motor_id = right_motor_id_;
    }

    logger_.log("data send to motor");

    motorState state = sendDegreeCommand(motor_id, command);
    if(!isValidState(state)){
        errorSinkPtr_->throwException(std::make_exception_ptr(MotorStateErrorException(state.errorCode)));
        return;
    }
}

motorState MotorHandler::writeAndWait(int motor_id, const unsigned char* msg){
    motorState state = ERROR_STATE;
    std::future<struct can_frame> futureResponse = canDriver_.writeMotor(motor_id, msg);
    std::future_status fStatus = futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT_MS));
    if(fStatus == std::future_status::timeout){
        return ERROR_STATE;
    }
    else{
        logger_.log("successfully get data from future without timeout");
        try{
            struct can_frame response = futureResponse.get();
            state = decodeCANFrame(response.data, motor_id);
        }
        catch(const std::exception& e){
            return ERROR_STATE;
        }
    }
    return state;
}

motorState MotorHandler::enableMotor(int motor_id){
    setZeroPosition(motor_id);
    motorState state = writeAndWait(motor_id, motorEnableMsg);
    return state;
}

motorState MotorHandler::disableMotor(int motor_id)
{
    motorState state;
    unsigned char CAN_msg[8];

    encodeCANFrame(zeroCmdStruct, CAN_msg);
    state = writeAndWait(motor_id, CAN_msg);

    state = writeAndWait(motor_id, motorDisableMsg);

    return state;
}

motorState MotorHandler::setZeroPosition(int motor_id){
    motorState state;

    state = writeAndWait(motor_id, motorSetZeroPositionMsg);

    int retry = 0;
    while (state.position > (1 * (PI / 180)))
    {
        state = writeAndWait(motor_id, motorSetZeroPositionMsg);
        if(++retry > MAX_ZERO_RETRY){
            break;
            // throw std::runtime_error("motor zero pos fail"); //TODO make custom error
        }
    }
    return state;
}


motorState MotorHandler::sendRadCommand(int motor_id, motorCommand motor_rad_command) {
    motorState state;
    unsigned char CAN_msg[8];

    encodeCANFrame(motor_rad_command, CAN_msg);

    state = writeAndWait(motor_id, CAN_msg);

    return state;
}

motorState MotorHandler::sendDegreeCommand(int motor_id, motorCommand motor_deg_command)
{
    motor_deg_command.p_des *= (PI / 180);
    motor_deg_command.v_des *= (PI / 180);

    motorState motor_rad_state = sendRadCommand(motor_id, motor_deg_command);
    motor_rad_state.position *= (180 / PI);

    return motor_rad_state;
}

void MotorHandler::encodeCANFrame(const motorCommand &cmd_to_send, unsigned char *CAN_msg) const
{
    float p_des = cmd_to_send.p_des * current_params_.AXIS_DIRECTION;
    float v_des = cmd_to_send.v_des * current_params_.AXIS_DIRECTION;
    float tau_ff = cmd_to_send.tau_ff * current_params_.AXIS_DIRECTION;

    // Apply Saturation based on the limits
    p_des = fminf(fmaxf(current_params_.P_MIN, p_des), current_params_.P_MAX);
    v_des = fminf(fmaxf(current_params_.V_MIN, v_des), current_params_.V_MAX);
    tau_ff = fminf(fmaxf(current_params_.T_MIN, tau_ff), current_params_.T_MAX);
    float kp = fminf(fmaxf(current_params_.KP_MIN, cmd_to_send.kp),
                     current_params_.KP_MAX);
    float kd = fminf(fmaxf(current_params_.KD_MIN, cmd_to_send.kd),
                     current_params_.KD_MAX);

    // convert floats to unsigned ints
    int p_int =
        float_to_uint(p_des, current_params_.P_MIN, current_params_.P_MAX, 16);
    int v_int =
        float_to_uint(v_des, current_params_.V_MIN, current_params_.V_MAX, 12);
    int kp_int =
        float_to_uint(kp, current_params_.KP_MIN, current_params_.KP_MAX, 12);
    int kd_int =
        float_to_uint(kd, current_params_.KD_MIN, current_params_.KD_MAX, 12);
    int t_int =
        float_to_uint(tau_ff, current_params_.T_MIN, current_params_.T_MAX, 12);

    // pack ints into the can message
    CAN_msg[0] = p_int >> 8;
    CAN_msg[1] = p_int & 0xFF;
    CAN_msg[2] = v_int >> 4;
    CAN_msg[3] = ((v_int & 0xF) << 4) | (kp_int >> 8);
    CAN_msg[4] = kp_int & 0xFF;
    CAN_msg[5] = kd_int >> 4;
    CAN_msg[6] = ((kd_int & 0xF) << 4) | (t_int >> 8);
    CAN_msg[7] = t_int & 0xff;
}

motorState MotorHandler::decodeCANFrame(const unsigned char *CAN_reply_msg, int can_id) const {
    // unpack ints from can buffer
    int id = can_id;
    int p_int = (CAN_reply_msg[1] << 8) | CAN_reply_msg[2];
    int v_int = (CAN_reply_msg[3] << 4) | (CAN_reply_msg[4] >> 4);
    int i_int = ((CAN_reply_msg[4] & 0xF) << 8) | CAN_reply_msg[5];
    int errorCode = CAN_reply_msg[7];
    // convert unsigned ints to floats
    float p =
        uint_to_float(p_int, current_params_.P_MIN, current_params_.P_MAX, 16);
    float v =
        uint_to_float(v_int, current_params_.V_MIN, current_params_.V_MAX, 12);
    float i = uint_to_float(i_int, -current_params_.T_MAX, current_params_.T_MAX,
                            12); // here -T_MAX, in encode T_MIN

    motorState state{.motor_id = id,
                    .position = p * current_params_.AXIS_DIRECTION,
                    .velocity = v * current_params_.AXIS_DIRECTION,
                    .torque = i * current_params_.AXIS_DIRECTION,
                    .errorCode = static_cast<MOTOR_ERROR::ErrorCode>(errorCode)};

    return state;
}

int MotorHandler::float_to_uint(float x, float x_min, float x_max, int bits) const{
    /// Converts a float to an unsigned int, given range and number of bits ///
    float span = x_max - x_min;
    float offset = x_min;
    return (int)((x - offset) * ((float)((1 << bits) - 1)) / span);
}

float MotorHandler::uint_to_float(int x_int, float x_min, float x_max, int bits) const
{
    /// converts unsigned int to float, given range and number of bits ///
    float span = x_max - x_min;
    float offset = x_min;
    return ((float)x_int) * span / ((float)((1 << bits) - 1)) + offset;
}

bool MotorHandler::isValidState(motorState state){ 
    return state.errorCode == MOTOR_ERROR::ErrorCode::FAULT_CODE_NONE;
}

bool MotorHandler::emergencyStop(){
    std::future<struct can_frame> futureResponse = canDriver_.writeMotor(left_motor_id_, motorDisableMsg);
    std::future_status fStatus = futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT_MS));
    if (fStatus == std::future_status::timeout){
        return false;
    }

    futureResponse = canDriver_.writeMotor(right_motor_id_, motorDisableMsg);
    fStatus = futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT_MS));
    if (fStatus == std::future_status::timeout){
        return false;
    }
    
    return true;
}