#include "LcmHandler.hpp"
#include "Judgement.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc;
    Judgement judgement;
    LcmHandler handler(lc, judgement);
    handler.init();

    while (handler.isShutdownCheck())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    handler.deInit();

    return 0;
}
