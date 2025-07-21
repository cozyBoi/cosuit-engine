#pragma once
#include "SensingData.hpp"

struct Imu {
    float acc_x;
    float acc_y;
    float acc_z;
    float roll;
    float pitch;
    float yaw;
    float gyro_x;
    float gyro_y;
    float gyro_z;

    lcm_header::SensingData fill_right_thigh(lcm_header::SensingData& msg){
        msg.DataSet[0] = gyro_y;
        return msg;
    }

    lcm_header::SensingData fill_left_thigh(lcm_header::SensingData& msg){
        msg.DataSet[1] = gyro_y;
        return msg;
    }

    lcm_header::SensingData fill_right_shank(lcm_header::SensingData& msg){
        msg.DataSet[2] = acc_x;
        msg.DataSet[3] = acc_y;
        msg.DataSet[4] = acc_z;
        msg.DataSet[5] = gyro_x;
        msg.DataSet[6]= gyro_y;
        msg.DataSet[7] = gyro_z;
        return msg;
    }

    lcm_header::SensingData fill_left_shank(lcm_header::SensingData& msg){
        msg.DataSet[8] = acc_x;
        msg.DataSet[9] = acc_y;
        msg.DataSet[10] = acc_z;
        msg.DataSet[11] = gyro_x;
        msg.DataSet[12]= gyro_y;
        msg.DataSet[13] = gyro_z;
        return msg;
    }
};

struct Fsr{
    float value;
};

struct Dist{
    float value;
};

enum class SENSOR_PROTO{
    SEND_START = 1,
    SEND_STOP,
    SYNC
};