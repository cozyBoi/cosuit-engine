#include <iostream>
#include <lcm/lcm-cpp.hpp>
#include "judgement_result.hpp"

class Handler {
public:
    void handleMessage(const lcm::ReceiveBuffer* rbuf,
                       const std::string& chan,
                       const send_6::judgement_result* msg) {
        std::cout << "[Motor Activator] Received on " << chan
                  << " | data: " << msg->event[0] << msg->event[1] << msg->event[2] << msg->event[3] << std::endl;
        isHandled = true;
    }
    bool isHandled = false;
};

int main() {
    lcm::LCM lc;
    if (!lc.good()) {
        std::cerr << "LCM init failed" << std::endl;
        return 1;
    }

    Handler handler;
    lc.subscribe("JUDGEMENT_RESULT", &Handler::handleMessage, &handler);

    while (!handler.isHandled) {
        lc.handle(); 
    }
    
    std::cout << "integration test success!\n";

    return 0;
}
