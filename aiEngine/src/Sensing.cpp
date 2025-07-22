#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <lcm/lcm-cpp.hpp>
#include "SensingData.hpp"

using namespace std;

// CSV 파일 한 줄을 파싱해서 double 값 벡터로 변환하는 함수
vector<double> parse_csv_line(const string &line)
{
    vector<double> values;
    stringstream ss(line);
    string token;

    // 콤마(,)를 기준으로 문자열을 나눠서 double로 변환
    while (getline(ss, token, ','))
    {
        values.push_back(stod(token));
    }

    return values;
}

int main(int argc, char* argv[])
{
    lcm::LCM lcm;
    if (!lcm.good())
    {
        cerr << "LCM initialization failed." << endl;
        return 1;
    }

    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <left_file.csv> <right_file.csv>" << std::endl;
        return 1;
    }

    const std::string leftFile = argv[1];
    const std::string rightFile = argv[2];

    // 오른쪽, 왼쪽 다리의 필터링된 CSV 파일을 열기 (칼만필터 + 3:1 다운샘플링)
    ifstream file_r(leftFile);
    ifstream file_l(rightFile);
    if (!file_r.is_open() || !file_l.is_open())
    {
        cerr << "Failed to open one or both files." << endl;
        return 1;
    }

    string line_r, line_l;
    int64_t now;
    bool first = true;

    // 기준 시간 설정 (상대 시간 계산용)
    auto start_time = chrono::steady_clock::now();

    // 두 파일 모두 한 줄씩 읽으며 반복
    while (getline(file_r, line_r) && getline(file_l, line_l))
    {
        // 한 줄씩 파싱
        vector<double> row_r = parse_csv_line(line_r);
        vector<double> row_l = parse_csv_line(line_l);

        // 데이터가 부족할 경우 무시
        if (row_r.size() < 25 || row_l.size() < 25)
        {
            cerr << "Invalid row format." << endl;
            continue;
        }

        // LCM 메시지 객체 생성
        lcm_header::SensingData msg;

        // 필요한 값들 추출하여 메시지에 삽입
        msg.DataSet[0] = row_r[17];
        msg.DataSet[1] = row_l[17];
        msg.DataSet[2] = row_r[1];
        msg.DataSet[3] = row_r[2];
        msg.DataSet[4] = row_r[3];
        msg.DataSet[5] = row_r[7];
        msg.DataSet[6] = row_r[8];
        msg.DataSet[7] = row_r[9];
        msg.DataSet[8] = row_l[1];
        msg.DataSet[9] = row_l[2];
        msg.DataSet[10] = row_l[3];
        msg.DataSet[11] = row_l[7];
        msg.DataSet[12] = row_l[8];
        msg.DataSet[13] = row_l[9];

        // 상대 시간(ms 단위) 계산하여 Timestamp에 저장
        auto now_time = chrono::steady_clock::now();
        msg.Timestamp[0] = chrono::duration_cast<chrono::milliseconds>(now_time - start_time).count();

        // LCM 채널로 메시지 전송
        lcm.publish("MSG_SENSINGDATA", &msg);

        // 콘솔 출력으로 시간 확인 (추후 삭제)
        cout << "Time spent : " << msg.Timestamp[0] << " seconds" << endl;

        // 10ms 간격으로 다음 데이터 전송
        this_thread::sleep_for(chrono::milliseconds(10));
    }

    // 파일 닫기
    file_r.close();
    file_l.close();
    return 0;
}
