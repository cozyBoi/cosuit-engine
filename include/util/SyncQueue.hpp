#pragma once
#include <queue>
#include <mutex>

template<class T>
class SyncQueue{
public:
    void push(const T& data){
        std::lock_guard<std::mutex> lg(lock_);
        q_.push(data);
    }

    void push(T&& data){
        std::lock_guard<std::mutex> lg(lock_);
        q_.push(std::move(data));
    }

    int size(){
        std::lock_guard<std::mutex> lg(lock_);
        return q_.size();
    }

    T popFront(){
        std::lock_guard<std::mutex> lg(lock_);
        if (q_.empty()) {
            throw std::runtime_error("Queue is empty");
        }
        T data = std::move(q_.front());
        q_.pop();
        return data;
    }
private:
    std::queue<T> q_;
    std::mutex lock_;
};