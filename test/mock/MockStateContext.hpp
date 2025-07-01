#pragma once
#include <gmock/gmock.h>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include "EngineState.hpp"
#include "StateContext.hpp"

class MockStateContext : public StateContext {
public:
    MockStateContext() : StateContext(state_, cv_, lock_) {}

    MOCK_METHOD(bool, waitUntilRunning, (), (const));
    MOCK_METHOD(void, makeRunning, (), ());
    MOCK_METHOD(void, makeShutdown, (), ());
    MOCK_METHOD(void, makeError, (), ());
    MOCK_METHOD(void, wakeUpAll, (), ());
    MOCK_METHOD(EngineState, getState, (), ());

private:
    std::atomic<EngineState> state_;
    std::condition_variable cv_;
    std::mutex lock_;
};