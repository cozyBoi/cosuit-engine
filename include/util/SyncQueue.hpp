#pragma once
#include <queue>
#include <mutex>

template<typename T>
class SyncQueue{
public:
    void push(T data){
        std::lock_guard<std::mutex> g(q_mutex);
        q.push(std::move(data));
    }

    int size(){
        std::lock_guard<std::mutex> g(q_mutex);
        return q.size();
    }

    T frontAndPop(){
        std::lock_guard<std::mutex> g(q_mutex);
        assert(!q.empty() && "Tried to frontAndPop from empty queue");
        T data = std::move(q.front());
        q.pop();
        return data;
    }
private:
    std::mutex q_mutex;
    std::queue<T> q;
};