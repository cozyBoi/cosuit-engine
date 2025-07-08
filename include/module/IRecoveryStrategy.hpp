#pragma once
class IRecoveryStrategy {
public:
    IRecoveryStrategy() = default;
    virtual ~IRecoveryStrategy() = default;
    virtual bool recovery() = 0;
    virtual bool softShutdown() = 0;
};