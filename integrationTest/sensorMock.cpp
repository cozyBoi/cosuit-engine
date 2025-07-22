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
#include <cmath>
#include <iomanip>  // std::setprecision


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

std::vector<int16_t> parseCsvLine(const std::string& line) {
    std::vector<int16_t> values;
    std::stringstream ss(line);
    std::string token;
    getline(ss, token, ','); // skip Time
    while (getline(ss, token, ',')) {
        values.push_back(std::stof(token));
    }
    return values;
}

std::vector<std::vector<int16_t>> preloadCsv(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    std::vector<std::vector<int16_t>> allData;

    getline(file, line); // Skip header
    while (getline(file, line)) {
        allData.push_back(parseCsvLine(line));
    }
    return allData;
}

std::vector<can_frame> encodeCanFramesWithChecksum_strictFormat(const std::vector<int16_t>& short_data, int start_id) {
    std::vector<can_frame> frames;
    std::vector<uint8_t> all_bytes;

    if (short_data.size() < 24) {
        throw std::runtime_error("Expected at least 24 data fields");
    }

    // --- Frame 0x014 ---
    {
        can_frame f{};
        f.can_id = start_id + 0;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[0], 2);  // IMU1 acc_x
        std::memcpy(f.data + 2, &short_data[1], 2);  // IMU1 acc_y
        std::memcpy(f.data + 4, &short_data[2], 2);  // IMU1 acc_z
        std::memcpy(f.data + 6, &short_data[3], 2);  // IMU1 roll
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Frame 0x015 ---
    {
        can_frame f{};
        f.can_id = start_id + 1;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[4], 2);  // IMU1 pitch
        std::memcpy(f.data + 2, &short_data[5], 2);  // IMU1 yaw
        std::memcpy(f.data + 4, &short_data[6], 2);  // IMU1 gyro_x
        std::memcpy(f.data + 6, &short_data[7], 2);  // IMU1 gyro_y
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Frame 0x016 ---
    {
        can_frame f{};
        f.can_id = start_id + 2;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[8], 2);   // IMU1 gyro_z
        std::memcpy(f.data + 2, &short_data[9], 2);   // IMU2 acc_x
        std::memcpy(f.data + 4, &short_data[10], 2);  // IMU2 acc_y
        std::memcpy(f.data + 6, &short_data[11], 2);  // IMU2 acc_z
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Frame 0x017 ---
    {
        can_frame f{};
        f.can_id = start_id + 3;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[12], 2);  // IMU2 roll
        std::memcpy(f.data + 2, &short_data[13], 2);  // IMU2 pitch
        std::memcpy(f.data + 4, &short_data[14], 2);  // IMU2 yaw
        std::memcpy(f.data + 6, &short_data[15], 2);  // IMU2 gyro_x
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Frame 0x018 ---
    {
        can_frame f{};
        f.can_id = start_id + 4;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[16], 2);  // IMU2 gyro_y
        std::memcpy(f.data + 2, &short_data[17], 2);  // IMU2 gyro_z
        std::memcpy(f.data + 4, &short_data[18], 2);  // FSR1
        std::memcpy(f.data + 6, &short_data[19], 2);  // FSR2
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Frame 0x019 ---
    {
        can_frame f{};
        f.can_id = start_id + 5;
        f.can_dlc = 8;
        std::memcpy(f.data + 0, &short_data[20], 2);  // FSR3
        std::memcpy(f.data + 2, &short_data[21], 2);  // FSR4
        std::memcpy(f.data + 4, &short_data[22], 2);  // Dist1
        std::memcpy(f.data + 6, &short_data[23], 2);  // Dist2
        all_bytes.insert(all_bytes.end(), f.data, f.data + 8);
        frames.push_back(f);
    }

    // --- Checksum Frame 0x01A ---
    {
        uint8_t checksum = 0;
        for (uint8_t b : all_bytes) checksum += b;

        can_frame f{};
        f.can_id = start_id + 6;
        f.can_dlc = 1;
        f.data[0] = checksum;
        frames.push_back(f);
    }

    return frames;
}
void transmitAlternating(
    const std::vector<std::vector<int16_t>>& leftData,
    const std::vector<std::vector<int16_t>>& rightData,
    int socket
) {
    size_t minSize = std::min(leftData.size(), rightData.size());

    for (size_t i = 0; i < minSize; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        std::vector<can_frame> leftFrames = encodeCanFramesWithChecksum_strictFormat(leftData[i], 0x14);
        for (const auto& frame : leftFrames) {
            write(socket, &frame, sizeof(frame));
        }

        std::vector<can_frame> rightFrames = encodeCanFramesWithChecksum_strictFormat(rightData[i], 0x1E);
        for (const auto& frame : rightFrames) {
            write(socket, &frame, sizeof(frame));
        }

        // ✅ 진행 상황 출력
        float progress = 100.0f * (i + 1) / minSize;
        // std::cout << "[SENSOR SEND] " << (i + 1) << " / " << minSize
        //           << " samples sent (" << std::fixed << std::setprecision(2)
        //           << progress << "%)" << std::endl;

        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        if (elapsed.count() < 2500) {
            std::this_thread::sleep_for(std::chrono::microseconds(2500 - elapsed.count()));
        }
    }
}


int main(int argc, char* argv[]) {
    const std::string ifname = "vcan0";

    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <left_file.csv> <right_file.csv>" << std::endl;
        return 1;
    }

    const std::string leftFile = argv[1];
    const std::string rightFile = argv[2];

    std::cout << "Interface: " << ifname << std::endl;
    std::cout << "Left File: " << leftFile << std::endl;
    std::cout << "Right File: " << rightFile << std::endl;

    int sock = setupCanSocket(ifname);

    std::cout << "[INFO] Waiting for CAN frame with ID 0x01 and empty data..." << std::endl;

    while (true) {
        can_frame frame{};
        int nbytes = read(sock, &frame, sizeof(frame));
        if (nbytes < 0) {
            perror("read");
            continue;
        }

        if (frame.can_id == 0x01) {
            std::cout << "[INFO] Received start trigger. Beginning transmission..." << std::endl;
            break;
        }
    }

    std::vector<std::vector<int16_t>> leftData = preloadCsv(leftFile);
    std::vector<std::vector<int16_t>> rightData = preloadCsv(rightFile);

    transmitAlternating(leftData, rightData, sock);

    close(sock);
    return 0;
}
