#pragma once
#include <string>
#include <chrono>
#include "judgement_result.hpp"

class BaseLogDTO {
public:
    BaseLogDTO(){
        std::time_t currentTime = std::time(nullptr);
        std::string timeStr = std::asctime(std::localtime(&currentTime));
        timeStr.pop_back();
        timestamp = timeStr;
    }
    std::string timestamp;
};

class JudgementLogDTO : public BaseLogDTO {
public:
    JudgementLogDTO (std::string legSide, std::string gaitPhase, std::string slopeType, std::string direction)
    : legSide(legSide), gaitPhase(gaitPhase), slopeType(slopeType), direction(direction){}

    static JudgementLogDTO from(send_6::judgement_result jr){
        std::string legSide = jr.event[0] == 0 ? "right"
                                : "left";

        std::string gaitPhase = jr.event[1] == 0 ? "none" :
                                jr.event[1] == 1 ? "Heel Strike" :
                                jr.event[1] == 2 ? "Toe Off"
                                : "error";

        std::string slopeType = jr.event[2] == 0 ? "none" :
                                jr.event[2] == 1 ? "squat" :
                                jr.event[2] == 2 ? "plane" :
                                jr.event[2] == 3 ? "slope" :
                                jr.event[2] == 4 ? "stair"
                                : "error";
                                
        std::string direction = jr.event[3] == 0 ? "none" :
                                jr.event[3] == 1 ? "up" :
                                jr.event[3] == 2 ? "down"
                                : "error";
        return JudgementLogDTO(legSide, gaitPhase, slopeType, direction);
    }

    std::string legSide;
    std::string gaitPhase;
    std::string slopeType;
    std::string direction;
};