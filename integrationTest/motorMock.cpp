#include <iostream>
#include <cstring>
#include <thread>
#include <chrono>
#include <unistd.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>

// ⚙️ 정적 응답값 설정
constexpr float POSITION = 1.5;    // rad
constexpr float VELOCITY = 0.2;    // rad/s
constexpr float TORQUE   = 0.05;   // Nm

// ⚙️ 모터 파라미터 (실제와 동일하게 조정해야 함)
constexpr float P_MIN = -12.5, P_MAX = 12.5;
constexpr float V_MIN = -37.5, V_MAX = 37.5;
constexpr float T_MIN = -32.0, T_MAX = 32.0;

int float_to_uint(float x, float x_min, float x_max, int bits) {
    float span = x_max - x_min;
    float offset = x_min;
    return static_cast<int>((x - offset) * ((float)((1 << bits) - 1)) / span);
}

void encode_state_response(uint8_t motor_id, uint8_t* out_frame) {
    int p_int = float_to_uint(POSITION, P_MIN, P_MAX, 16);
    int v_int = float_to_uint(VELOCITY, V_MIN, V_MAX, 12);
    int t_int = float_to_uint(TORQUE, T_MIN, T_MAX, 12);

    out_frame[0] = motor_id;
    out_frame[1] = p_int >> 8;
    out_frame[2] = p_int & 0xFF;
    out_frame[3] = v_int >> 4;
    out_frame[4] = ((v_int & 0xF) << 4) | (t_int >> 8);
    out_frame[5] = t_int & 0xFF;
    out_frame[6] = 0x00;  // padding
    out_frame[7] = 0x00;
}

int main() {
    int s;
    struct sockaddr_can addr;
    struct ifreq ifr;
    const char* ifname = "vcan1";

    // 1. 소켓 생성
    if ((s = socket(PF_CAN, SOCK_RAW, CAN_RAW)) < 0) {
        perror("Socket");
        return 1;
    }

    int loopback = 1;
    setsockopt(s, SOL_CAN_RAW, CAN_RAW_LOOPBACK, &loopback, sizeof(loopback));
    // 2. 인터페이스 설정
    std::strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(s, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        return 1;
    }

    std::memset(&addr, 0, sizeof(addr));
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(s, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    std::cout << "[Mock] Listening on " << ifname << "...\n";

    while (true) {
        struct can_frame frame;
        int nbytes = read(s, &frame, sizeof(frame));

        if (nbytes < 0) {
            perror("read");
            continue;
        }

        std::cout << "[Mock] Received CAN ID: 0x" << std::hex << frame.can_id << std::dec << "\n";

        // 딜레이 10ms
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        // 응답 프레임 생성
        struct can_frame reply;
        reply.can_id  = frame.can_id;
        reply.can_dlc = 8;
        encode_state_response(frame.data[0], reply.data);

        int sent = write(s, &reply, sizeof(reply));
        if (sent != sizeof(reply)) {
            perror("write");
        } else {
            std::cout << "[Mock] Sent mock response.\n";
        }
    }
    close(s);
    return 0;
}
