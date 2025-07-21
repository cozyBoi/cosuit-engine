#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include <mutex>
#include <memory>
#include "Judgement.hpp"
#include "LcmDriver.hpp"
#include "MockCanDriver.hpp"
#include "MockSensorHandler.hpp"
#include "MockMotorHandler.hpp"
#include "MockErrorHandler.hpp"
#include "MockStateContext.hpp"
#include "PrintLogger.hpp"

class LcmDriverTest : public testing::Test {
protected:
    lcm::LCM lc;
    PrintLogger logger_;
    CanDriver canDriver_;
    std::atomic<EngineState> state_;
    LcmDriver lcmDriver_;
    MockSensorHandler sensorHandler_;
    MockMotorHandler motorHandler_;
    std::shared_ptr<MockErrorHandler> errorHandlerPtr_;

    LcmDriverTest() : logger_(), canDriver_(logger_), lcmDriver_(lc, logger_),
    sensorHandler_(lcmDriver_, canDriver_, logger_),
    motorHandler_(canDriver_, lcmDriver_, logger_) {
        errorHandlerPtr_ = std::make_shared<MockErrorHandler>(sensorHandler_, motorHandler_, logger_, state_);
        lcmDriver_.setCallback(
        [&](gaitEvent ge){
            motorHandler_.control(ge);
        }
    );
    }

    ~LcmDriverTest(){}

    void SetUp() override {}
};

TEST_F(LcmDriverTest, INIT_SUCCESS) {
    //given
    //when
    bool status = lcmDriver_.init(errorHandlerPtr_);
    //then
    ASSERT_TRUE(status);
}

TEST_F(LcmDriverTest, PUBLISH_SENSOR_SUCCESS) {
    //given
    std::vector<Imu> leftImuList, rightImuList;
    Imu data = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    leftImuList.push_back(data);
    leftImuList.push_back(data);
    rightImuList.push_back(data);
    rightImuList.push_back(data);
    //when
    bool status = lcmDriver_.publishSensor(leftImuList, rightImuList);
    //then
    ASSERT_TRUE(status);
}

TEST_F(LcmDriverTest, PUBLISH_SENSOR_FAIL_WHEN_DATA_NUMBER_IS_NOT_MATCH) {
    //given
    std::vector<Imu> leftImuList, rightImuList;
    Imu data = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    leftImuList.push_back(data);
    rightImuList.push_back(data);
    rightImuList.push_back(data);
    //when
    bool status = lcmDriver_.publishSensor(leftImuList, rightImuList);
    //then
    ASSERT_FALSE(status);
}

TEST_F(LcmDriverTest, ON_MESSAGE_JUDGEMENT_SUCCESS) {
    //given
    lcm_header::Judgement le;
    le.signal[0][0] = 0;
    le.signal[0][1] = 0;
    le.signal[0][2] = 0;
    lcmDriver_.init(errorHandlerPtr_);
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);
    EXPECT_CALL(motorHandler_, control(::testing::_)).Times(1);
    lcmDriver_.onMessageJudgement(nullptr, "nullptr", &le);
    //then
    SUCCEED();
}

TEST_F(LcmDriverTest, ON_MESSAGE_JUDGEMENT_FAIL_WHEN_LCM_EVENT_HAS_WRONG_EVENT_DIGIT) {
    //given
    lcm_header::Judgement le;
    le.signal[0][0] = 4;
    le.signal[0][1] = 4;
    le.signal[0][2] = 4;
    lcmDriver_.init(errorHandlerPtr_);
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);
    EXPECT_CALL(motorHandler_, control(::testing::_)).Times(0);
    lcmDriver_.onMessageJudgement(nullptr, "nullptr", &le);
    //then
    SUCCEED();
}