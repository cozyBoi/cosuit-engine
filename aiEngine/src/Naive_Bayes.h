#ifndef Naive_
#define Naive_
#include <vector>
#include <iostream>
#include <numeric>
#include <algorithm>

class Naive
{
private:
    using vect = std::vector<double>;
    vect prior_pro; // {HC, TO, Others}
    bool initialized = false;
    int right, right_pro, detection; // Others: 0, HC: 1, TO: 2
public:
    Naive(int right) : right(right)
    {
        prior_pro.resize(3);
        prior_pro[0] = 0.4; // HC
        prior_pro[1] = 0.4; // TO
        prior_pro[2] = 0.2; // Others
        right_pro = right * 3;
    }
    vect merge(const vect &rule, const vect &ai)
    {
        vect rule_pro(3), ai_pro(3), merge_pro(3), post_pro(3);
        for (int i = 0; i < prior_pro.size(); ++i)
        {
            rule_pro[i] = rule[i + right_pro];
            ai_pro[i] = ai[i + right_pro];
        }
        for (int j = 0; j < prior_pro.size(); ++j)
        {
            post_pro[j] = prior_pro[j] * rule_pro[j] * ai_pro[j];
        }
        double sum_post = std::accumulate(post_pro.begin(), post_pro.end(), 0.0);
        for (int k = 0; k < prior_pro.size(); ++k)
        {
            merge_pro[k] = post_pro[k] / sum_post;
        }
        return merge_pro; // {HC, TO, Others}
    }
    vect Rule(const vect &rule, const vect &ai)
    {
        vect rule_pro(3);
        for (int i = 0; i < rule_pro.size(); ++i)
        {
            rule_pro[i] = rule[i + right_pro];
        }
        return rule_pro; // {HC, TO, Others}
    }
    vect AI(const vect &rule, const vect &ai)
    {
        vect ai_pro(3);
        for (int i = 0; i < ai_pro.size(); ++i)
        {
            ai_pro[i] = ai[i + right_pro];
        }
        return ai_pro; // {HC, TO, Others}
    }
    int gait_detection(const std::vector<vect> &detection_pro)
    {
        int check_detection = 0; // Others = 0, HC = 3, TO = 10, Error = 13
        int detection = 0;
        if (detection_pro[2][0] < detection_pro[1][0] && // HC
            detection_pro[1][0] >
                detection_pro[0][0] &&
            detection_pro[1][0] > 0.3)
        {
            check_detection += 3;
        }
        if (detection_pro[2][1] < detection_pro[1][1] && // TO
            detection_pro[1][1] >
                detection_pro[0][1] &&
            detection_pro[1][1] > 0.3)
        {
            check_detection += 10;
        }
        switch (check_detection)
        {
        case 0:
            detection = 0;
            break;
        case 3:
            detection = 1;
            break;
        case 10:
            detection = 2;
            break;
        case 13:
            std::cout << "Error Gait Detection!!!" << std::endl;
            detection = 5;
            break;
        }
        return detection;
    }
};
#endif
