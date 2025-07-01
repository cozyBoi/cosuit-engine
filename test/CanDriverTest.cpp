// #include <gtest/gtest.h>
// #include <lcm/lcm-cpp.hpp>
// #include <thread>
// #include <chrono>
// #include <mutex>
// #include "CanDriver.hpp"

// class CanDriverTest : public testing::Test {
// protected:
//     lcm::LCM lc;
//     CanDriver canDriver;
//     std::mutex mtx;
//     std::condition_variable cv;
//     std::atomic<bool> isJudged;
//     std::thread pollingThread;

//     CanDriverTest() : lcmHandler(lc, judgement, logger), isJudged(false) {
//         lcmHandler.init();
//         lc.subscribe(JUDGEMENT_RESULT, &LcmHandlerTest::onMessageJudgement, this);

//         pollingThread = std::thread([&]() {
//             auto start = std::chrono::steady_clock::now();
//             while (!isJudged.load()) {
//                 lc.handleTimeout(10);
//                 if (std::chrono::steady_clock::now() - start > std::chrono::seconds(1)) {
//                    break;
//                 }
//             }
//         });
//     }

//     ~LcmHandlerTest(){
//         pollingThread.join();
//         lcmHandler.deInit();
//     }

//     void SetUp() override {
//     }

//     void onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_6::judgement_result *msg){ 
//         std::lock_guard<std::mutex> lock(mtx);
//         isJudged = true;
//         cv.notify_one();
//     }
// };

// TEST_F(LcmHandlerTest, SYNCHRONIZED_DATAS_CHANGE_JUDGEMENT) {
//     send_2::squat_walk sw;
//     send_4::gait_phase gp;
//     send_5::ground_slope gs;
//     send_3::gait_phase_2 gp2;
//     shap_1::ground_angle  ga;
    
//     lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
//     lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
//     lcmHandler.onMessageGaitPhase2(nullptr, GAIT_PHASE_DETECT_2, &gp2);
//     lcmHandler.onMessageGroundAngle(nullptr, GROUND_ANGLE_DETECT, &ga);

//     std::unique_lock<std::mutex> lock(mtx);
//     bool success = cv.wait_for(lock, std::chrono::milliseconds(500), [&]() {
//         return isJudged.load();
//     });

//     ASSERT_TRUE(isJudged);
// }

// TEST_F(LcmHandlerTest, DIFFRENT_SPEED_DATAS_CHANGE_JUDGEMENT) {
//     send_2::squat_walk sw;
//     send_4::gait_phase gp;
//     send_5::ground_slope gs;
//     send_3::gait_phase_2 gp2;
//     shap_1::ground_angle  ga;
    
//     lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
//     lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);

//     lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
//     lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
//     lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);

//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);

//     lcmHandler.onMessageGaitPhase2(nullptr, GAIT_PHASE_DETECT_2, &gp2);
//     lcmHandler.onMessageGaitPhase2(nullptr, GAIT_PHASE_DETECT_2, &gp2);

//     lcmHandler.onMessageGroundAngle(nullptr, GROUND_ANGLE_DETECT, &ga);

//     std::unique_lock<std::mutex> lock(mtx);
//     bool success = cv.wait_for(lock, std::chrono::milliseconds(500), [&]() {
//         return isJudged.load();
//     });

//     ASSERT_TRUE(isJudged);
// }

// TEST_F(LcmHandlerTest, LACK_OF_DATAS_CANNOT_CHANGE_JUDGEMENT) {
//     send_2::squat_walk sw;
//     send_4::gait_phase gp;
//     send_5::ground_slope gs;
    
//     lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
//     lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
//     lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);

//     std::unique_lock<std::mutex> lock(mtx);
//     bool success = cv.wait_for(lock, std::chrono::milliseconds(500), [&]() {
//         return isJudged.load();
//     });

//     ASSERT_FALSE(success);
// }

// TEST_F(LcmHandlerTest, THREAD_SAFETY_UNDER_CONCURRENT_MESSAGES) {
//     send_2::squat_walk sw;
//     send_4::gait_phase gp;
//     send_5::ground_slope gs;
//     send_3::gait_phase_2 gp2;
//     shap_1::ground_angle  ga;

//     std::thread t1([&] { lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw); });
//     std::thread t2([&] { lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp); });
//     std::thread t3([&] { lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs); });
//     std::thread t4([&] { lcmHandler.onMessageGaitPhase2(nullptr, GAIT_PHASE_DETECT_2, &gp2); });
//     std::thread t5([&] { lcmHandler.onMessageGroundAngle(nullptr, GROUND_ANGLE_DETECT, &ga); });

//     t1.join(); t2.join(); t3.join(); t4.join(); t5.join();

//     std::unique_lock<std::mutex> lock(mtx);
//     bool success = cv.wait_for(lock, std::chrono::milliseconds(500), [&]() {
//         return isJudged.load();
//     });

//     ASSERT_TRUE(success);
// }