// ShiftStep.h

#ifndef change_data
#define change_data
#include <vector>
#include <iostream>

class ShiftStep
{
private:
    using vecd = std::vector<double>;
    using vec2d = std::vector<vecd>;
    vec2d step;
    const int maxsize;        // timestep size
    bool initialized = false; // first data in to function and set data number
    int current_size = 0;     // in data
public:
    // timestep size set
    ShiftStep(int size) : maxsize(size) {}

    // new data add and old data remove
    vec2d &addstep(const vecd &newdata)
    {
        // if first data come in, vector size set
        if (!initialized)
        {
            step.resize(maxsize, vecd(newdata.size()));
            initialized = true; // 초기화 플래그 설정
        }
        for (int i = maxsize - 1; i > 0; --i)
        {
            step[i] = step[i - 1];
        }
        step[0] = newdata; // 새로운 데이터를 맨 앞에 삽입
        if (current_size < maxsize)
        {
            current_size++;
        }
        // step를 변환
        return step;
    }
    bool vectorfull() const
    { // data가 처음에 지정한 timestep 만큼 쌓였을 때 true
        return current_size == maxsize && initialized;
    }
};
#endif