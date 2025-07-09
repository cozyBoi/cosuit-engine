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
#include "PrintLogger.hpp"
#include "CanWriteFailException.hpp"

class CanDriverTest : public testing::Test {
protected:
    lcm::LCM lc;
    PrintLogger logger_;
    CanDriver canDriver_;
    std::atomic<EngineState> state_;
    MockLcmDriver lcmDriver_;
    MockSensorHandler sensorHandler_;
    MockMotorHandler motorHandler_;
    std::shared_ptr<MockErrorHandler> errorHandlerPtr_;

    const std::string canPath = "../json/canConfig.json";
    const std::string wrongCanPath = "../json/canConfig.jsan";
    const std::string falseCanPath = "../test/json/falseCanConfig.json";
    const int wrongFd = -1;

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

TEST_F(CanDriverTest, INIT_FAIL_WHEN_FALSE_CAN_INTERFACE) {
    //given
    //when
    bool status = canDriver_.init(falseCanPath, errorHandlerPtr_);
    //then
    ASSERT_FALSE(status);
}

// TODO test run
// void run();
TEST_F(CanDriverTest, RUN_SUCCESS_WHEN_INPUT_IS_MOTOR_DATA) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_DGRAM, 0, fds), 0);

    canDriver_.setMotorFd(fds[0]);
    epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = fds[0];
    ASSERT_EQ(epoll_ctl(canDriver_.getEpollFd(), EPOLL_CTL_ADD, fds[0], &event), 0);

    const int motorId = 0x123;
    unsigned char dummyMsg[8] = {0xAB, 0xCD};

    // when: writeMotor로 promise 삽입 + frame 전송
    std::future<struct can_frame> future = canDriver_.writeMotor(motorId, dummyMsg);

    struct can_frame mockResponseframe = {};
    mockResponseframe.can_id = motorId;
    mockResponseframe.can_dlc = 2;
    mockResponseframe.data[0] = 0xDE;
    mockResponseframe.data[1] = 0xAD;

    // simulate motor response
    write(fds[1], &mockResponseframe, sizeof(mockResponseframe));
    canDriver_.run();

    //then
    struct can_frame result = future.get();
    EXPECT_EQ(result.can_id, motorId);
    EXPECT_EQ(result.data[0], 0xDE);
    EXPECT_EQ(result.data[1], 0xAD);
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);
}

TEST_F(CanDriverTest, RUN_SUCCESS_WHEN_INPUT_IS_SENSOR_DATA) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);
    canDriver_.setCallback([&](int canId, RawDataPtr rawDataPtr){
        sensorHandler_.handle(canId, rawDataPtr);
    });

    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_DGRAM, 0, fds), 0);

    canDriver_.setSensorFd(fds[1]);
    epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = fds[0];
    ASSERT_EQ(epoll_ctl(canDriver_.getEpollFd(), EPOLL_CTL_ADD, fds[0], &event), 0);

    EXPECT_CALL(sensorHandler_, handle(::testing::_, ::testing::_)).Times(1);
    
    unsigned char dummyMsg[8] = {0xAB, 0xCD};

    // when: writeSensor로 센서 데이터 도착 mocking
    EXPECT_TRUE(canDriver_.writeSensor(SENSOR_PROTO::SEND_START, dummyMsg)); // write to fds[1] and epoll fds[0]
    canDriver_.run();

    // then : EXPECT_CALL(sensorHandler_, handle(::testing::_, ::testing::_)).Times(1); works -> passed
}

TEST_F(CanDriverTest, RUN_FAIL_WHEN_MOTOR_QUEUE_IS_EMPTY) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_DGRAM, 0, fds), 0);

    canDriver_.setMotorFd(fds[0]);
    epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = fds[0];
    ASSERT_EQ(epoll_ctl(canDriver_.getEpollFd(), EPOLL_CTL_ADD, fds[0], &event), 0);

    const int motorId = 0x123;
    unsigned char dummyMsg[8] = {0xAB, 0xCD};

    // when: just response without writing to motor, 
    struct can_frame mockResponseframe = {};
    mockResponseframe.can_id = motorId;
    mockResponseframe.can_dlc = 2;
    mockResponseframe.data[0] = 0xDE;
    mockResponseframe.data[1] = 0xAD;

    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    write(fds[1], &mockResponseframe, sizeof(mockResponseframe));
    canDriver_.run();

    // then : EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1); works -> passed
}

// TODO test write
// std::future<struct can_frame> writeMotor(int motorId, const unsigned char* canMsg);
TEST_F(CanDriverTest, WRITE_SUCCESS_WHEN_MOTOR_WRITE) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    const int motorId = 0x123;
    unsigned char dummyMsg[8] = {0xAB, 0xCD};

    // when
    std::future<struct can_frame> future = canDriver_.writeMotor(motorId, dummyMsg);

    //then
    SUCCEED();
}

TEST_F(CanDriverTest, WRITE_FAIL_WHEN_MOTOR_WRITE_WRONG_FD) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    const int motorId = 0x123;
    unsigned char dummyMsg[8] = {0xAB, 0xCD};

    // when: write data to wrong fd
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);

    canDriver_.setMotorFd(wrongFd);
    std::future<struct can_frame> future = canDriver_.writeMotor(motorId, dummyMsg);

    // then : EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1); works -> passed
}

// // bool writeSensor(SENSOR_PROTO protocol, const unsigned char* canMsg);
TEST_F(CanDriverTest, WRITE_SUCCESS_WHEN_SENSOR_WRITE) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    unsigned char dummyMsg = 0;

    // when
    // then
    EXPECT_TRUE(canDriver_.writeSensor(SENSOR_PROTO::SEND_START, &dummyMsg));
}

TEST_F(CanDriverTest, WRITE_FAIL_WHEN_SENSOR_WRITE_WRONG_FD) {
    //given
    bool status = canDriver_.init(canPath, errorHandlerPtr_);

    unsigned char dummyMsg = 0;

    canDriver_.setSensorFd(wrongFd);
    // when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);
    // then
    EXPECT_FALSE(canDriver_.writeSensor(SENSOR_PROTO::SEND_START, &dummyMsg));
}