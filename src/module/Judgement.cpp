#include "Judgement.hpp"

int Judgement::leg(send_4::gait_phase gp){
    return gp.isLeftFoot;
}

int Judgement::gaitPhase(send_4::gait_phase gp, send_3::gait_phase_2 gp2){
    return gp.isHS == 1 ? 1 : 2;
}

int Judgement::ground(shap_1::ground_angle ga){
    if(ga.angle > STAIR_UP_MIN){
        return 4;
    }
    else if(ga.angle > SLOPE_UP_MIN){
        return 3;
    }
    else if(SLOPE_DOWN_MIN <= ga.angle && ga.angle <= SLOPE_UP_MIN){
        return 2;
    }
    else if(ga.angle < SLOPE_DOWN_MIN){
        return 3;
    }
    else if(ga.angle < STAIR_DOWN_MIN){
        return 4;
    }
    return 0;
}

int Judgement::upDown(send_4::gait_phase gp, send_5::ground_slope gs){
    if(gp.timestamp >= gs.timestamp){
        return gp.isUp;
    }
    else{
        return gs.isUp;
    }
    return 0;
}
