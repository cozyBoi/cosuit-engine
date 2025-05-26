#include "SyncQueue.hpp"    

template<typename T>
void SyncQueue<T>::push(T data){
    std::lock_guard<std::mutex> g(q_mutex);
    q.push(data);
}

template<typename T>
void SyncQueue<T>::pop(){
    std::lock_guard<std::mutex> g(q_mutex);
    q.pop();
}

template<typename T>
T SyncQueue<T>::front(){
    std::lock_guard<std::mutex> g(q_mutex);
    return q.front();
}