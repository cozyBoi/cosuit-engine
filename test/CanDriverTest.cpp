#include <gtest/gtest.h>
#include <lcm/lcm-cpp.hpp>
#include <thread>
#include <chrono>
#include <mutex>
#include <memory>
#include "CanDriver.hpp"
#include "MockSensorHandler.hpp"
#include "MockMotorHandler.hpp"
#include "MockErrorHandler.hpp"
#include "MockLcmDriver.hpp"
#include "MockStateContext.hpp"
#include "Logger.hpp"

class CanDriverTest : public testing::Test {
protected:
    lcm::LCM lc;
    Logger logger_;
    CanDriver canDriver_;
    std::atomic<EngineState> state_;
    MockLcmDriver lcmDriver_;
    MockSensorHandler sensorHandler_;
    MockMotorHandler motorHandler_;
    std::shared_ptr<MockErrorHandler> errorHandlerPtr_;
    const std::string canPath = "../json/canConfig.json";
    const std::string wrongCanPath = "../json/canConfig.jsan";
    const std::string falseCanPath = "../test/json/falseCanConfig.json";

    CanDriverTest() : logger_(), canDriver_(logger_), lcmDriver_(lc, logger_),
    sensorHandler_(lcmDriver_, canDriver_, logger_),
    motorHandler_(canDriver_, lcmDriver_, logger_) {
        errorHandlerPtr_ = std::make_shared<MockErrorHandler>(sensorHandler_, motorHandler_, logger_, state_);
    }

    ~CanDriverTest(){}

    void SetUp() override {}
};

TEST_F(CanDriverTest, INIT_SUCCESS) {
    //given
    //when
    bool status = canDriver_.init(canPath, errorHandlerPtr_);
    //then
    ASSERT_TRUE(status);
}

TEST_F(CanDriverTest, INIT_FAIL_WHEN_WRONG_CAN_PATH) {
    //given
    //when
    //then
    ASSERT_THROW(canDriver_.init(wrongCanPath, errorHandlerPtr_), std::exception);
}