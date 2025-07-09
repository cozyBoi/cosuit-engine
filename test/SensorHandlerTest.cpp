#include <gtest/gtest.h>
#include <iterator>
#include "SensorHandler.hpp"
#include "MockLcmDriver.hpp"
#include "MockCanDriver.hpp"
#include "MockMotorHandler.hpp"
#include "MockErrorHandler.hpp"
#include "MockStateContext.hpp"
#include "PrintLogger.hpp"

class SensorHandlerTest : public testing::Test {
protected:
    lcm::LCM lc;
    PrintLogger logger_;
    SensorHandler sensorHandler_;
    std::atomic<EngineState> state_;
    MockCanDriver canDriver_;
    MockLcmDriver lcmDriver_;
    MockMotorHandler motorHandler_;
    std::shared_ptr<MockErrorHandler> errorHandlerPtr_;

    SensorHandlerTest() : logger_(), canDriver_(logger_), lcmDriver_(lc, logger_),
    sensorHandler_(lcmDriver_, canDriver_, logger_),
    motorHandler_(canDriver_, lcmDriver_, logger_) {
        errorHandlerPtr_ = std::make_shared<MockErrorHandler>(sensorHandler_, motorHandler_, logger_, state_);
    }

    ~SensorHandlerTest(){}

    void SetUp() override {}
};

TEST_F(SensorHandlerTest, INIT_SUCCESS) {
    //given
    //when
    bool status = sensorHandler_.init(errorHandlerPtr_);
    //then
    ASSERT_TRUE(status);
}

TEST_F(SensorHandlerTest, HANDLE_SUCCESS) {
    //given
    const int iter = 6;
    unsigned char rawData[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    unsigned char checksum = 0x58;
    int leftCanId = 20, rightCanId = 30;
    RawData dataFrame(std::begin(rawData), std::end(rawData)), checksumFrame;
    checksumFrame.push_back(checksum);
    sensorHandler_.init(errorHandlerPtr_);
    
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);
    for(int i = 0; i < iter; i++){
        sensorHandler_.handle(leftCanId, std::make_shared<RawData>(dataFrame));
    }
    sensorHandler_.handle(leftCanId, std::make_shared<RawData>(checksumFrame));

    for(int i = 0; i < iter; i++){
        sensorHandler_.handle(rightCanId, std::make_shared<RawData>(dataFrame));
    }
    sensorHandler_.handle(rightCanId, std::make_shared<RawData>(checksumFrame));

    //then
    SUCCEED();
}

TEST_F(SensorHandlerTest, HANDLE_FAIL_WHEN_WRONG_CAN_ID) {
    //given
    const int iter = 6;
    unsigned char rawData[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    int wrongCanId = 2030;
    RawData dataFrame(std::begin(rawData), std::end(rawData));
    sensorHandler_.init(errorHandlerPtr_);
    
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);
    sensorHandler_.handle(wrongCanId, std::make_shared<RawData>(dataFrame));

    //then
    SUCCEED();
}

TEST_F(SensorHandlerTest, HANDLE_FAIL_WHEN_WRONG_CHECKSUM) {
    //given
    const int iter = 6;
    unsigned char rawData[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    unsigned char checksum = 0x57;
    int leftCanId = 20, rightCanId = 30;
    RawData dataFrame(std::begin(rawData), std::end(rawData)), checksumFrame;
    checksumFrame.push_back(checksum);
    sensorHandler_.init(errorHandlerPtr_);
    
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(1);
    for(int i = 0; i < iter; i++){
        sensorHandler_.handle(leftCanId, std::make_shared<RawData>(dataFrame));
    }
    sensorHandler_.handle(leftCanId, std::make_shared<RawData>(checksumFrame));

    for(int i = 0; i < iter; i++){
        sensorHandler_.handle(rightCanId, std::make_shared<RawData>(dataFrame));
    }
    sensorHandler_.handle(rightCanId, std::make_shared<RawData>(checksumFrame));

    //then
    SUCCEED();
}

TEST_F(SensorHandlerTest, RECOVERY_SUCCESS) {
    //given
    sensorHandler_.init(errorHandlerPtr_);
    
    //when
    EXPECT_CALL(*errorHandlerPtr_, throwException(::testing::_)).Times(0);
    sensorHandler_.recovery();

    //then
    SUCCEED();
}