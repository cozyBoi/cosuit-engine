#include <gtest/gtest.h>
#include <iterator>
#include "MockMotorHandler.hpp"
#include "MockSensorHandler.hpp"
#include "MockLcmDriver.hpp"
#include "MockCanDriver.hpp"
#include "MockErrorHandler.hpp"
#include "MockStateContext.hpp"
#include "Logger.hpp"

class MotorHandlerTest : public testing::Test {
protected:
    lcm::LCM lc;
    Logger logger_;
    MockMotorHandler motorHandler_;
    std::atomic<EngineState> state_;
    MockCanDriver canDriver_;
    MockLcmDriver lcmDriver_;
    MockSensorHandler sensorHandler_;
    std::shared_ptr<MockErrorHandler> errorHandlerPtr_;

    const std::string motorPath = "../json/motorConfig.json";
    const std::string wrongCanPath = "../json/motorConfig.jsan";
    const std::string falseCanPath = "../test/json/falseMotorConfig.json";
    const int nonError = 0;
    const int error = 1;

    MotorHandlerTest() : logger_(), canDriver_(logger_), lcmDriver_(lc, logger_),
    sensorHandler_(lcmDriver_, canDriver_, logger_),
    motorHandler_(canDriver_, lcmDriver_, logger_) {
        errorHandlerPtr_ = std::make_shared<MockErrorHandler>(sensorHandler_, motorHandler_, logger_, state_);
    }

    ~MotorHandlerTest(){}

    void SetUp() override {}

    void queueResponder(unsigned char error){
        int lId = motorHandler_.getConfig().left_motor_id, rId = motorHandler_.getConfig().right_motor_id;
        auto& q1 = canDriver_.getPromiseQueue()[lId]; // getter 사용 가정
        if (q1.size() > 0) {
            std::promise<can_frame> promise = q1.popFront();
            can_frame response = {
                .can_id = static_cast<unsigned int>(lId),
                .can_dlc = 8,
                .data = {0x00, 0x89, 0xC1, 0x08, 0x48, 0x71, 0x00, error}
            };
            promise.set_value(response);
        }

        auto& q2 = canDriver_.getPromiseQueue()[rId]; // getter 사용 가정
        if (q2.size() > 0) {
            std::promise<can_frame> promise = q2.popFront();
            can_frame response = {
                .can_id = static_cast<unsigned int>(rId),
                .can_dlc = 8,
                .data = {0x00, 0x89, 0xC1, 0x08, 0x48, 0x71, 0x00, error}
            };
            promise.set_value(response);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
};

// TODO: how can I do mocked future communication 
TEST_F(MotorHandlerTest, INIT_SUCCESS) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);
    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);

    //then
    ASSERT_TRUE(status);

    //post
    isRunning = false;
    responder.join();
}

TEST_F(MotorHandlerTest, INIT_FAIL_WHEN_PARSE_FAIL) {
    //given
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);
    bool status = motorHandler_.init(falseCanPath, errorHandlerPtr_);
    //then
    ASSERT_FALSE(status);
}

TEST_F(MotorHandlerTest, INIT_FAIL_WHEN_ENABLE_MOTOR_FAIL) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(error);
        }
    });

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    // init function write fd[0] to enable motor 
    bool status = motorHandler_.init(falseCanPath, errorHandlerPtr_);

    //then
    ASSERT_FALSE(status);

    //post
    isRunning = false;
    responder.join();
}

// TODO INIT fail
TEST_F(MotorHandlerTest, CONTROL_SUCCESS) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);

    // control function write fd[0] to set degree
    gaitEvent ge;
    ge.ls = legSide::RIGHT;
    ge.gp = gaitPhase::HEEL_STRIKE;
    ge.gc = groundCondition::PLANE;
    ge.d = direction::UP;

    motorHandler_.parentControl(ge);

    //then
    SUCCEED();

    //post
    isRunning = false;
    responder.join();
}

// TODO init success
TEST_F(MotorHandlerTest, CONTROL_FAIL_WHEN_INVALID_STATE) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //post 1
    isRunning = false;
    responder.join();

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    //reset
    isRunning = true;
    std::thread responder2([&](){
        while(isRunning){
            queueResponder(error);
        }
    });

    // control function write fd[0] to set degree
    gaitEvent ge;
    ge.ls = legSide::RIGHT;
    ge.gp = gaitPhase::HEEL_STRIKE;
    ge.gc = groundCondition::PLANE;
    ge.d = direction::UP;

    motorHandler_.parentControl(ge);

    //then
    SUCCEED();

    //post
    isRunning = false;
    responder2.join();
}

TEST_F(MotorHandlerTest, CONTROL_FAIL_WHEN_UNKNOWN_GAIT_PHASE) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    gaitEvent ge;
    ge.ls = legSide::RIGHT;
    ge.gp = gaitPhase::NONE;
    ge.gc = groundCondition::PLANE;
    ge.d = direction::UP;

    motorHandler_.parentControl(ge);

    //then
    SUCCEED();

    //post
    isRunning = false;
    responder.join();
}

TEST_F(MotorHandlerTest, CONTROL_FAIL_WHEN_FUTURE_TIMEOUT) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //post : make control no response
    isRunning = false;
    std::cerr << "before join\n";
    responder.join();
    std::cerr << "after join\n";

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    gaitEvent ge;
    ge.ls = legSide::RIGHT;
    ge.gp = gaitPhase::HEEL_STRIKE;
    ge.gc = groundCondition::PLANE;
    ge.d = direction::UP;

    std::cerr << "before control\n";
    motorHandler_.parentControl(ge);
    std::cerr << "after control\n";
    //then
    SUCCEED();
}

TEST_F(MotorHandlerTest, EMERGENCY_STOP_SUCCESS) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);

    status = motorHandler_.parentEmergencyStop();

    //then
    EXPECT_TRUE(status);

    //post
    isRunning = false;
    responder.join();
}

TEST_F(MotorHandlerTest, EMERGENCY_STOP_FAIL_WHEN_FUTURE_TIMEOUT) {
    //given
    std::atomic<bool> isRunning;
    isRunning = true;
    std::thread responder([&](){
        while(isRunning){
            queueResponder(nonError);
        }
    });

    bool status = motorHandler_.init(motorPath, errorHandlerPtr_);
    EXPECT_TRUE(status);

    //post : make emergency stop timeout
    isRunning = false;
    responder.join();

    //when
    status = motorHandler_.parentEmergencyStop();

    //then
    EXPECT_FALSE(status);
}