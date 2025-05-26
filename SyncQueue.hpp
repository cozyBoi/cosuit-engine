#include <queue>
#include <mutex>

template<typename T>
class SyncQueue{
public:
    void push(T data);
    void pop();
    T front();
private:
    std::mutex q_mutex;
    std::queue<T> q;
};