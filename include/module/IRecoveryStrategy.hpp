#pragma once
class IRecoveryStrategy {
public:
    IRecoveryStrategy() = default;
    virtual ~IRecoveryStrategy() = default;
    virtual bool recovery() = 0;
};