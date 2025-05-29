#include "Judgement.hpp"

int Judgement::leg(send_2::gait_phase gp){
    return gp.values[0];
}

int Judgement::gaitPhase(send_2::gait_phase gp, send_2::gait_phase_2 gp2){
    if(gp.timestamp >= gp2.timestamp){
        return gp.values[1];
    }
    else{
        return gp2.values[1];
    }
}

int Judgement::ground(send_2::ground_angle ga){
    if(ga.values[0] > 18){
        return 4;
    }
    else if(ga.values[0] > 4){
        return 3;
    }
    else if(ga.values[0] > -4){
        return 2;
    }
    else if(ga.values[0] > -18){
        return 3;
    }
    else{
        return 4;
    }
}

int Judgement::upDown(send_2::gait_phase gp){
    return gp.values[0];
}
