#include "LcmHandler.hpp"
#include "Judgement.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc;
    Judgement judgement;
    LcmHandler handler(lc, judgement);
    if(handler.init()){
        std::cout << "lcm handler init success!\n";
    }

    while(1);
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));

    handler.deInit();

    return 0;
}
