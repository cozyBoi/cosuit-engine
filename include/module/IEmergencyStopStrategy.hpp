#pragma once
class IEmergencyStopStrategy {
public:
    IEmergencyStopStrategy() = default;
    virtual ~IEmergencyStopStrategy() = default;
    virtual bool emergencyStop() = 0;
};