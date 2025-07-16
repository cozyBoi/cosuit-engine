#include <gtest/gtest.h>
#include <iterator>
#include "AllExceptions.hpp"
#include "StateContext.hpp"
#include "MockSensorHandler.hpp"
#include "MockLcmDriver.hpp"
#include "MockCanDriver.hpp"
#include "MockMotorHandler.hpp"
#include "ErrorHandler.hpp"
#include "MockStateContext.hpp"
#include "PrintLogger.hpp"

class ErrorHandlerTest : public testing::Test {
protected:
    std::condition_variable state_cv_;
    std::mutex state_m_;
    std::atomic<EngineState> state_;
    StateContext sc_;

    lcm::LCM lc;
    PrintLogger logger_;
    MockSensorHandler sensorHandler_;
    MockCanDriver canDriver_;
    MockLcmDriver lcmDriver_;
    MockMotorHandler motorHandler_;
    std::shared_ptr<ErrorHandler> errorHandlerPtr_;

    ErrorHandlerTest() : logger_(), canDriver_(logger_), lcmDriver_(lc, logger_), sc_(state_, state_cv_, state_m_),
    sensorHandler_(lcmDriver_, canDriver_, logger_),
    motorHandler_(canDriver_, lcmDriver_, logger_) {
        errorHandlerPtr_ = std::make_shared<ErrorHandler>(sensorHandler_, motorHandler_, logger_, state_);
    }

    ~ErrorHandlerTest(){}

    void SetUp() override {}
};

TEST_F(ErrorHandlerTest, INIT_SUCCESS) {
    //given
    //when
    errorHandlerPtr_->init();
    //then
    SUCCEED();
}

TEST_F(ErrorHandlerTest, ENUM_CONVERT_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(EnumConvertFailException()));
    //when
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::RUNNING);
    ASSERT_TRUE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, PUBLISH_SENSOR_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(PublishSensorFailException()));
    //when
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::RUNNING);
    ASSERT_TRUE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, LCM_INIT_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(LcmInitFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, CAN_CONFIG_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(CanConfigFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, CAN_INIT_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(CanInitFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, MOTOR_CONFIG_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(MotorConfigFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, MOTOR_INIT_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(MotorInitFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, CAN_WRITE_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(CanWriteFailException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, SENSOR_CHECKSUM_FAIL_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(SensorChecksumFailException()));
    //when
    EXPECT_CALL(sensorHandler_, recovery()).Times(1)
        .WillOnce(testing::Return(true));
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::RUNNING);
    ASSERT_TRUE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, SENSOR_CHECKSUM_FAIL_HANDLE_RECOVERY_FAIL) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(SensorChecksumFailException()));
    //when
    EXPECT_CALL(sensorHandler_, recovery()).Times(1)
        .WillOnce(testing::Return(false));
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    EXPECT_CALL(motorHandler_, emergencyStop()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, MOTOR_UNKNOWN_EVENT_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(MotorUnknownEventException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    EXPECT_CALL(motorHandler_, emergencyStop()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, MOTOR_STATE_ERROR_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(MotorStateErrorException(MOTOR_ERROR::ErrorCode::FAULT_CODE_NONE)));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    EXPECT_CALL(motorHandler_, emergencyStop()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, SENSOR_ERROR_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(SensorErrorException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    EXPECT_CALL(motorHandler_, emergencyStop()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}

TEST_F(ErrorHandlerTest, MOTOR_QUEUE_EMPTY_HANDLE_SUCCESS) {
    //given
    errorHandlerPtr_->throwException(std::make_exception_ptr(MotorQueueEmptyException()));
    //when
    EXPECT_CALL(sensorHandler_, softShutdown()).Times(1);
    EXPECT_CALL(motorHandler_, emergencyStop()).Times(1);
    errorHandlerPtr_->handle(sc_);
    //then
    ASSERT_TRUE(sc_.getState() == EngineState::SHUTDOWN);
    ASSERT_FALSE(sc_.waitUntilRunning());
}
