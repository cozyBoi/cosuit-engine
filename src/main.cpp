#include "LcmHandler.hpp"

int main(int argc, char **argv)
{
    LcmHandler handler;
    handler.init();

    while (true)
    {
        handler.checkTimeout();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    handler.deInit();

    return 0;
}
