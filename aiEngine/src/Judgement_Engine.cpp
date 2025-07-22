#include <iostream>
#include <mutex>
#include <lcm/lcm-cpp.hpp>
#include "RuleBase.hpp"
#include "AI.hpp"
#include "Judgement.hpp"
#include "Naive_Bayes.h"
#include "ShiftStep.h"

// 룰 기반과 AI 기반의 결과를 병합하고 판단하는 클래스
class MultiReceiver
{
public:
    explicit MultiReceiver(lcm::LCM *lcm_)
        : lcm_ptr(lcm_), start_time_set(false),
          rule_step(6), ai_step(6), Rmerge_pro(3), Lmerge_pro(3), detect(2, -1)
    {
    }

    // 룰 기반 메시지를 수신했을 때 호출되는 콜백
    void onRuleMessage(const lcm::ReceiveBuffer *rbuf,
                       const std::string &channel,
                       const lcm_header::RuleBase *msg)
    {
        std::lock_guard<std::mutex> lock(mtx);
        last_rule_msg = *msg;
        rule_received = true;
    }

    // AI 메시지를 수신했을 때 호출되는 콜백
    void onAiMessage(const lcm::ReceiveBuffer *rbuf,
                     const std::string &channel,
                     const lcm_header::AI *mssg)
    {
        std::lock_guard<std::mutex> lock(mtx);
        last_ai_msg = *mssg;
        ai_received = true;
    }

    // 두 메시지를 모두 수신했을 때 병합 수행
    void update(const int &mode)
    {
        std::lock_guard<std::mutex> lock(mtx);

        // 두 메시지를 모두 받아야 병합 수행
        if (!(rule_received && ai_received))
            return;

        // 최초 호출 시 기준 시간 저장
        if (!start_time_set)
        {
            start_time = std::chrono::steady_clock::now();
            start_time_set = true;
        }

        // 이미 처리한 메시지면 중복 처리 방지
        if (last_ai_msg.Timestamp[1] == last_processed_ai_ts &&
            last_rule_msg.Timestamp[1] == last_processed_rule_ts)
            return;

        last_processed_ai_ts = last_ai_msg.Timestamp[1];
        last_processed_rule_ts = last_rule_msg.Timestamp[1];

        lcm_header::Judgement msg;

        // AI 기반 확률
        double lhc_raw = last_ai_msg.Probability[0];
        double lto_raw = last_ai_msg.Probability[1];
        double rhc_raw = last_ai_msg.Probability[2];
        double rto_raw = last_ai_msg.Probability[3];
        double oth = last_ai_msg.Probability[4];

        // 0.01 이하로 떨어지면 NaN 방지를 위해 최소값 설정
        double lhc = std::max(lhc_raw, 0.01);
        double lto = std::max(lto_raw, 0.01);
        double rhc = std::max(rhc_raw, 0.01);
        double rto = std::max(rto_raw, 0.01);

        // AI 추론값을 구조화하여 ai_step에 저장
        ai_step[0] = lhc;
        ai_step[1] = lto;
        ai_step[2] = rhc_raw + rto_raw + oth;
        ai_step[3] = rhc;
        ai_step[4] = rto;
        ai_step[5] = lhc_raw + lto_raw + oth;

        // debug 출력을 위한 저장
        for (int i = 0; i < 6; ++i)
        {
            msg.rule_debug[i] = last_rule_msg.Probability[i];
            rule_step[i] = last_rule_msg.Probability[i];
            msg.ai_debug[i] = ai_step[i];
        }

        // 선택된 모드에 따라 병합 방식 결정
        switch (mode)
        {
        case 1:
            Rmerge_pro = Rnaive.merge(rule_step, ai_step);
            Lmerge_pro = Lnaive.merge(rule_step, ai_step);
            break;
        case 2:
            Rmerge_pro = Rnaive.AI(rule_step, ai_step);
            Lmerge_pro = Lnaive.AI(rule_step, ai_step);
            break;
        case 3:
            Rmerge_pro = Rnaive.Rule(rule_step, ai_step);
            Lmerge_pro = Lnaive.Rule(rule_step, ai_step);
            break;
        }

        // 병합 결과를 메시지에 저장
        for (int i = 0; i < 3; ++i)
        {
            msg.merge_debug[i] = Lmerge_pro[i];
            msg.merge_debug[i + 3] = Rmerge_pro[i];
        }

        // ShiftBuffer에 병합 결과 추가
        auto R_shift_step = RShift.addstep(Rmerge_pro);
        auto L_shift_step = LShift.addstep(Lmerge_pro);

        // 우측 판단
        if (RShift.vectorfull())
        {
            detect[1] = Rnaive.gait_detection(R_shift_step);
            msg.signal[1][0] = static_cast<int8_t>(detect[1]);
            msg.signal[1][1] = 2;
            msg.signal[1][2] = 0;
        }

        // 좌측 판단
        if (LShift.vectorfull())
        {
            detect[0] = Lnaive.gait_detection(L_shift_step);
            msg.signal[0][0] = static_cast<int8_t>(detect[0]);
            msg.signal[0][1] = 2;
            msg.signal[0][2] = 0;
        }

        // 타임스탬프 기록
        msg.Timestamp[0] = last_rule_msg.Timestamp[0];
        msg.Timestamp[1] = last_rule_msg.Timestamp[1];
        msg.Timestamp[2] = last_ai_msg.Timestamp[1];
        auto now_time = std::chrono::steady_clock::now();
        int64_t elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now_time - start_time).count();
        msg.Timestamp[3] = elapsed_ms;

        // 최종 메시지 전송
        lcm_ptr->publish("MSG_JUDGEMENT", &msg);
        std::cout << "[SENT] Merge message published\n"
                  << std::endl;

        // 다음 업데이트를 위해 플래그 초기화
        rule_received = false;
        ai_received = false;
    }

private:
    lcm::LCM *lcm_ptr;
    std::mutex mtx;
    bool rule_received = false;
    bool ai_received = false;

    lcm_header::RuleBase last_rule_msg;
    lcm_header::AI last_ai_msg;

    std::vector<double> rule_step;
    std::vector<double> ai_step;
    std::vector<double> Rmerge_pro;
    std::vector<double> Lmerge_pro;
    std::vector<int> detect;

    int64_t last_processed_ai_ts = -1;
    int64_t last_processed_rule_ts = -1;

    std::chrono::steady_clock::time_point start_time;
    bool start_time_set;

    Naive Rnaive{1};
    Naive Lnaive{0};
    ShiftStep RShift{3};
    ShiftStep LShift{3};
    int mode{1};
};

int main()
{
    lcm::LCM lcm;
    if (!lcm.good())
    {
        std::cerr << "LCM initialization failed" << std::endl;
        return 1;
    }

    // 병합 방식 선택 (1: Merge, 2: AI only, 3: Rule only)
    int choice = 1; // 기본값은 Merge 방식 사용

    // 아래 입력 코드는 실제 사용자 입력이 필요할 경우 사용할 수 있음
    // std::cout << "Choice Number: 1.Merge, 2.AI, 3.Rule: ";
    // std::cin >> choice;
    // 위 코드를 사용하면 프로그램 실행 중에 병합 방식 선택 가능

    MultiReceiver receiver(&lcm);
    lcm.subscribe("MSG_RULEBASED", &MultiReceiver::onRuleMessage, &receiver);
    lcm.subscribe("MSG_AI", &MultiReceiver::onAiMessage, &receiver);

    std::cout << "[INFO] Listening on 'rule_base' and 'AI' channels...\n";

    while (true)
    {
        lcm.handleTimeout(5);    // 5ms마다 메시지 수신 확인
        receiver.update(choice); // 병합 및 판단 수행
    }

    return 0;
}
