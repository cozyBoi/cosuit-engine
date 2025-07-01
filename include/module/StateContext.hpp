#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include "EngineState.hpp"

class StateContext {
public:
    StateContext(std::atomic<EngineState>& state, std::condition_variable& cv, std::mutex& lock)
        : state_(state), cv_(cv), lock_(lock) {}

    bool waitUntilRunning() const {
        std::unique_lock<std::mutex> lk(lock_);
        cv_.wait(lk, [&] {
            EngineState s = state_.load();
            return s == EngineState::RUNNING || s == EngineState::SHUTDOWN;
        });
        return state_.load() == EngineState::RUNNING;
    }

    void makeRunning(){
        state_.store(EngineState::RUNNING);
    }

    void makeShutdown(){
        state_.store(EngineState::SHUTDOWN);
    }

    void makeError(){
        state_.store(EngineState::ERROR);
    }

    void wakeUpAll(){
        cv_.notify_all();
    }

    EngineState getState(){
        return state_;
    }

private:
    std::atomic<EngineState>& state_;
    std::condition_variable& cv_;
    std::mutex& lock_;
};