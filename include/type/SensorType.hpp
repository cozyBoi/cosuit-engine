#pragma once
#include "lcm_imu.hpp"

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

    sensor::imu_data to_lcm_msg(){
        sensor::imu_data msg;
        msg.acc_x = acc_x;
        msg.acc_y = acc_y;
        msg.acc_z = acc_z;
        msg.roll  = roll;
        msg.pitch = pitch;
        msg.yaw   = yaw;
        msg.gyro_x = gyro_x;
        msg.gyro_y = gyro_y;
        msg.gyro_z = gyro_z;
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