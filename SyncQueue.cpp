#include "SyncQueue.hpp"    

template<typename T>
void SyncQueue<T>::push(T data){
    std::lock_guard<std::mutex> g(q_mutex);
    q.push(data);
}

template<typename T>
int SyncQueue<T>::size(){
    std::lock_guard<std::mutex> g(q_mutex);
    return q.size();
}

template<typename T>
T SyncQueue<T>::frontAndPop(){
    std::lock_guard<std::mutex> g(q_mutex);
    T data = q.front();
    q.pop();
    return data;
}