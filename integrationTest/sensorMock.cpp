#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include <iostream>
#include <cstring>
#include <thread>
#include <atomic>
#include <vector>
#include <chrono>

std::atomic<bool> running{false};

int setupCanSocket(const std::string& ifname) {
    int s = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (s < 0) {
        perror("socket");
        exit(1);
    }

    struct ifreq ifr;
    std::strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ - 1);
    if (ioctl(s, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        exit(1);
    }

    struct sockaddr_can addr{};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(s, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    return s;
}

std::vector<can_frame> makeLeftData() {
    std::vector<can_frame> data;
    for (int id = 0x14; id <= 0x19; ++id) {
        can_frame f{};
        f.can_id = id;
        f.can_dlc = 8;
        for (int i = 0; i < 8; ++i) f.data[i] = 0x11 + i + 0x10 * i;
        data.push_back(f);
    }
    can_frame last{};
    last.can_id = 0x1A;
    last.can_dlc = 1;
    last.data[0] = 0x58;
    data.push_back(last);
    return data;
}

std::vector<can_frame> makeRightData() {
    std::vector<can_frame> data;
    for (int id = 0x1E; id <= 0x23; ++id) {
        can_frame f{};
        f.can_id = id;
        f.can_dlc = 8;
        for (int i = 0; i < 8; ++i) f.data[i] = 0x11 + i + 0x10 * i;
        data.push_back(f);
    }
    can_frame last{};
    last.can_id = 0x24;
    last.can_dlc = 1;
    last.data[0] = 0x58;
    data.push_back(last);
    return data;
}

void transmitLoop(int socket, const std::vector<can_frame>& frames) {
    for (const auto& frame : frames) {
        if (!running.load()) break;
        write(socket, &frame, sizeof(frame));
    }
}

int main() {
    const std::string ifname = "vcan0";
    int sock = setupCanSocket(ifname);

    std::thread txThread;
    std::vector<can_frame> leftData = makeLeftData();
    std::vector<can_frame> rightData = makeRightData();

    while (true) {
        can_frame frame{};
        int nbytes = read(sock, &frame, sizeof(frame));
        if (nbytes < 0) {
            perror("read");
            break;
        }

        if (frame.can_id == 0x01 && !running.load()) {
            std::cout << "Start transmitting left and right data..." << std::endl;
            running = true;
            txThread = std::thread([&]() {
                while (running.load()) {
                    transmitLoop(sock, leftData);
                    transmitLoop(sock, rightData);
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            });
        }

        if (frame.can_id == 0x02 && running.load()) {
            std::cout << "Stopping transmission." << std::endl;
            running = false;
            if (txThread.joinable()) {
                txThread.join();
            }
        }
    }

    close(sock);
    return 0;
}