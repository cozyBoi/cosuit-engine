#ifndef walk_probability
#define walk_probability
#include <vector>
#include <iostream>
class walk_flat
{
private:
    int right;
    bool hip_on = 0, knee_on = 0;
    int hip_Threshold = 100, knee_Threshold = -25;
    std::vector<double> probability; // probability: {HC, TO, Others}
    // if hip on = 1, P_TO generate
    // if knee on = 1, P_HC generate
public:
    walk_flat(int right) : right(right) {}
    // if statecheck state(0), state left leg probablity
    // if statecheck state(1), state right leg probablity
    // vector status : {Left Thigh, Right Thigh, Left Shank, Right Shank;
    //                  preLeft Thigh, preRight Thigh, preLeft Shank, preRight Shank}
    std::vector<double> flat_rule(std::vector<std::vector<double>> &status)
    {
        // present variables: 현재 센서 값
        double hip = status[0][0 + right];                         // Hip = Thigh (deg/s)
        double knee = status[0][0 + right] - status[0][2 + right]; // Knee = Thigh - Shank (deg/s)
        // prevariable: 이전 센서 값
        double prehip = status[1][0 + right];                         // Hip = Thigh (deg/s)
        double preknee = status[1][0 + right] - status[1][2 + right]; // Knee = Thigh - Shank (deg/s)
        // differential variables
        double hipdiff = hip - prehip;    // hip deg/s gyro 센서 차분값
        double kneediff = knee - preknee; // knee deg/s gyro 센서 차분값
        // vector size
        probability.resize(3);
        // Probability condition
        if (((prehip + 50) * (hip + 50) < 0) & (hip_on == 0))
        { // TO condition on
            hip_on = !hip_on;
        }
        if ((hip > hip_Threshold) & (hipdiff < 0) & (hip_on == 1))
        { // TO condition off
            hip_on = !hip_on;
        }
        if ((knee < -100) & (kneediff > 0) & (knee_on == 0))
        { // TO condition on
            knee_on = !knee_on;
        }
        if ((knee > knee_Threshold) & (kneediff < 0) & (knee_on == 1))
        { // TO condition off
            knee_on = !knee_on;
        }
        // Probability generate
        if (hip_on == 1)
        { // TO probability generate
            if (hip > hip_Threshold - 19 & hip < hip_Threshold + 19 & hipdiff > 0)
            {
                probability[1] = 0.98 - std::abs(hip - hip_Threshold) * 0.05;

                if (hip >= hip_Threshold && prehip < hip_Threshold && hipdiff > 0)
                {
                    probability[1] = 0.98;
                }
            }
            else
            {
                probability[1] = 0.01;
            }
        }
        else
        {
            probability[1] = 0.01;
        }
        if (knee_on == 1)
        { // HC probability generate
            if (knee > knee_Threshold - 95 & knee <= knee_Threshold + 95 & kneediff > 0)
            {
                probability[0] = 0.98 - std::abs(knee - knee_Threshold) * 0.01;
                if (knee >= knee_Threshold && preknee < knee_Threshold && kneediff > 0)
                {
                    probability[0] = 0.98;
                }
            }
            else
            {
                probability[0] = 0.01;
            }
        }
        else
        {
            probability[0] = 0.01;
        }
        probability[2] = 1 - (probability[1] + probability[0]);
        return probability; // {HC, TO, Others}
    }
    // std::vector<double> check(){
    //     // std::cout<<hip<<" ";
    //     // std::cout<<knee<<" ";
    //     std::vector<double> check_vector = {hip, knee};
    //     return check_vector;
    // }
};
#endif