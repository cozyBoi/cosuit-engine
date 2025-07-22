#include <iostream>
#include <lcm/lcm-cpp.hpp>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>
#include "SensingData.hpp"
#include "RuleBase.hpp"
#include "ShiftStep.h"
#include "walk_probability.h"

class Handler
{
public:
    std::vector<std::vector<double>> gatherstep; // probability generate에 필요한 행렬
    std::vector<double> Lact;                    // Left leg HC,TO 시점 probability 결과 1 : HC, 2 : TO, 3: Others
    std::vector<double> Ract;                    // Right leg HC,TO 시점 probability 결과 1 : HC, 2 : TO, 3: Others
    std::vector<double> times;
    double dibug = 0.0;
    std::vector<double> act_pro; // {Left HC, Left TO, Left Others, Right HC, Right TO, Right Others}
    Handler(lcm::LCM *lcm_) : lcm_ptr(lcm_), start_time_set(false) {}

    // 데이터 받아서 벡터로 넣은 후 확률생성 함수
    void handle_rule_based(const lcm::ReceiveBuffer *rbuf, const std::string &channel,
                           const lcm_header::SensingData *msg)
    {
        if (!start_time_set)
        {
            start_time = std::chrono::steady_clock::now();
            start_time_set = true;
        }

        if (msg->Timestamp[0] == last_processed_Sensing_ts)
            return;

        last_processed_Sensing_ts = msg->Timestamp[0];

        std::vector<double> selectstep(4);
        // selectstep: {Left Thigh gyro y, Right Thigh gyro y, Left Shank gyro y, Right Shank gyro y}

        // 필요한 데이터 선택하여 selectstep vector로 저장
        // vector status : {Left Thigh, Right Thigh, Left Shank, Right Shank}
        selectstep[0] = msg->DataSet[1];  // left thigh (deg/s)
        selectstep[1] = msg->DataSet[0];  // right thigh (deg/s)
        selectstep[2] = msg->DataSet[12]; // left shank (deg/s)
        selectstep[3] = msg->DataSet[6];  // right shank (deg/s)
        times.resize(1);
        times[0] = msg->Timestamp[0];
        gatherstep = shift_step.addstep(selectstep); // timestep을 shift 시켜서 객체생성 때 지정한 벡터갯수를 넘어가면
                                                     // 가장 오래된 벡터를 제거하고 최신 데이터가 있는 벡터를 넣음
        // gatherstep : {Left Thigh, Right Thigh, Left Shank, Right Shank;
        //               preLeft Thigh, preRight Thigh, preLeft Shank, preRight Shank}
        rule_probability_generate(); // probability_generate에 필요한 Timestep이 있는지 확인한 이후 probability를 생성하여 보냄
    }
    void rule_probability_generate()
    {
        Ract.resize(3, 0), Lact.resize(3, 0);

        if (shift_step.vectorfull()) // timestep이 객체생성때 지정한 벡터의 갯수랑 같아졌을 때 true
        {
            Lact = Lwalk.flat_rule(gatherstep); // Left leg walk
            Ract = Rwalk.flat_rule(gatherstep); // Right leg walk
        }
        sendData();
        dibug = times[0];
    }
    void sendData()
    { // lcm으로 보내기
        lcm_header::RuleBase msg;

        for (int i = 0; i < 3; ++i)
        {
            msg.Probability[i] = Lact[i];
            msg.Probability[i + 3] = Ract[i];
        }

        msg.Timestamp[0] = dibug;
        auto now_time = std::chrono::steady_clock::now();
        int64_t elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now_time - start_time).count();
        msg.Timestamp[1] = elapsed_ms;
        lcm_ptr->publish("MSG_RULEBASED", &msg);
    }

private:
    lcm::LCM *lcm_ptr;
    bool first;
    ShiftStep shift_step{2};
    // 2개의 timestep을 순차적으로 저장 후 최신데이터가 들어오면 가장 오래된
    // 데이터 제거하는 클래스 생성 (몇개의 timestep을 저장할 건지 선언)
    std::chrono::steady_clock::time_point start_time;
    bool start_time_set; // 시작 시간이 설정되었는지 여부

    walk_flat Lwalk{0};                     // Left leg walk class
    walk_flat Rwalk{1};                     // Right leg walk class
    int64_t last_processed_Sensing_ts = -1; // subscribe 중복을 피하기 위한 코드
};

int main()
{
    lcm::LCM lcm;
    if (!lcm.good())
    {
        std::cerr << "LCM initialization failed" << std::endl;
        return 1;
    }
    std::cout << "[INFO] Listening on 'input' channels...\n";
    Handler handler(&lcm);
    lcm.subscribe("MSG_SENSINGDATA", &Handler::handle_rule_based, &handler);
    while (true)
    {
        lcm.handle();
    }

    return 0;
}