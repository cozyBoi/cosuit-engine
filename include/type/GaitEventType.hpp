#pragma once
#include "lcm_event.hpp"

enum class legSide{
    RIGHT = 0,
    LEFT
};

enum class gaitPhase{
    NONE = 0,
    HEEL_STRIKE,
    TOE_OFF
};

enum class groundCondition{
    NONE = 0,
    SQUAT,
    PLANE,
    SLOPE,
    STAIR  
};

enum class direction{
    NONE = 0,
    UP,
    DOWN
};

class gaitEvent {
public:
    static gaitEvent from_lcm_msg(motor::lcm_event le){
        gaitEvent ge;
        ge.ls = static_cast<legSide>(le.event[0]);
        ge.gp = static_cast<gaitPhase>(le.event[1]);
        ge.gc = static_cast<groundCondition>(le.event[2]);
        ge.d = static_cast<direction>(le.event[3]);
        return ge;
    }
    legSide ls;
    gaitPhase gp;
    groundCondition gc;
    direction d;
};