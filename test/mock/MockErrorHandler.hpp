#include "ErrorHandler.hpp"  // 원본 인터페이스가 정의된 헤더를 반드시 포함해야 함
#include <gmock/gmock.h>

class MockErrorHandler : public ErrorHandler {
public:
    MockErrorHandler(IRecoveryStrategy& recoveryStrategy, IEmergencyStopStrategy& stopStrategy, Logger& logger, std::atomic<EngineState>& state)
    : ErrorHandler(recoveryStrategy, stopStrategy, logger, state){}
    ~MockErrorHandler() = default;
    MOCK_METHOD(void, init, ());
    MOCK_METHOD(void, deInit, ());
    MOCK_METHOD(void, handle, (StateContext& context));
    MOCK_METHOD(void, throwException, (std::exception_ptr ptr), (override));
};
