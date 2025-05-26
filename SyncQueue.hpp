#include <queue>
#include <mutex>

template<typename T>
class SyncQueue{
public:
    void push(T data);
    int size();
    T frontAndPop();
private:
    std::mutex q_mutex;
    std::queue<T> q;
};