#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <cstring>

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

std::vector<float> parseCsvLine(const std::string& line) {
    std::vector<float> values;
    std::stringstream ss(line);
    std::string token;
    getline(ss, token, ','); // skip Time
    while (getline(ss, token, ',')) {
        values.push_back(std::stof(token));
    }
    return values;
}

std::vector<std::vector<float>> preloadCsv(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    std::vector<std::vector<float>> allData;

    // getline(file, line); // Skip header
    while (getline(file, line)) {
        allData.push_back(parseCsvLine(line));
    }
    return allData;
}

std::vector<can_frame> encodeCanFrames(const std::vector<float>& data, int start_id) {
    std::vector<can_frame> frames;
    int dataIdx = 0;
    int can_id = start_id;

    while (dataIdx + 2 <= data.size()) {
        can_frame f{};
        f.can_id = can_id++;
        f.can_dlc = 8;

        for (int i = 0; i < 2; ++i) {
            float val = data[dataIdx++];
            std::memcpy(f.data + i * 4, &val, 4);
        }

        frames.push_back(f);
    }

    return frames;
}

void transmitAlternating(
    const std::vector<std::vector<float>>& leftData,
    const std::vector<std::vector<float>>& rightData,
    int socket
) {
    size_t minSize = std::min(leftData.size(), rightData.size());

    for (size_t i = 0; i < minSize; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        std::vector<can_frame> leftFrames = encodeCanFrames(leftData[i], 0x14);
        for (const auto& frame : leftFrames) {
            write(socket, &frame, sizeof(frame));
        }

        std::vector<can_frame> rightFrames = encodeCanFrames(rightData[i], 0x1E);
        for (const auto& frame : rightFrames) {
            write(socket, &frame, sizeof(frame));
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        if (elapsed.count() < 2500) {
            std::this_thread::sleep_for(std::chrono::microseconds(2500 - elapsed.count()));
        }
    }
}

int main() {
    const std::string ifname = "vcan0";
    const std::string leftFile = "left.csv";
    const std::string rightFile = "right.csv";

    int sock = setupCanSocket(ifname);

    std::vector<std::vector<float>> leftData = preloadCsv(leftFile);
    std::vector<std::vector<float>> rightData = preloadCsv(rightFile);

    transmitAlternating(leftData, rightData, sock);

    close(sock);
    return 0;
}
