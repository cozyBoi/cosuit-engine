#pragma once
#include "Judgement.hpp"
#include <exception>
#include "EnumConvertFailException.hpp"
#include "CustomException.hpp"
#include "CanWriteFailException.hpp"
#include <iostream>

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
    static gaitEvent from_lcm_msg(lcm_header::Judgement le){
        gaitEvent ge;
        // ge.gp = getGaitPhase(le.event[1]);
        // ge.ls = getLegSide(le.event[0]);
        // ge.gc = getGroundCondition(le.event[2]);
        // ge.d = getDirection(le.event[3]);
        return ge;
    }
    legSide ls;
    gaitPhase gp;
    groundCondition gc;
    direction d;
private:
    static legSide getLegSide(int num){
        switch(num){
            case 0:
            case 1:
                return static_cast<legSide>(num);
            default:
                throw EnumConvertFailException();
        }
    }

    static gaitPhase getGaitPhase(int num){
        switch(num){
            case 0:
            case 1:
            case 2:
                return static_cast<gaitPhase>(num);
            default:
                throw EnumConvertFailException();
        }
    }

    static groundCondition getGroundCondition(int num){
        switch(num){
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                return static_cast<groundCondition>(num);
            default:
                throw EnumConvertFailException();
        }
    }

    static direction getDirection(int num){
        switch(num){
            case 0:
            case 1:
            case 2:
                return static_cast<direction>(num);
            default:
                throw EnumConvertFailException();
        }
    }
};