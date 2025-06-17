#pragma once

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
};

struct Fsr{
    float value;
};

struct Dist{
    float value;
};