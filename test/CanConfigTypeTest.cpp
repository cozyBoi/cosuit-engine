#include <gtest/gtest.h>
#include <fstream>
#include <iostream>
#include "CanConfigType.hpp"
#include "json.hpp"
using json = nlohmann::json;

class CanConfigTypeTest : public testing::Test {
protected:
    CanConfig canConfig_;
    std::ifstream canInterfaceFile_;
    std::ifstream wrongFile_;

    CanConfigTypeTest() {
        canInterfaceFile_ = std::ifstream("../json/canConfig.json"); // since current directory is build/
        wrongFile_ = std::ifstream("../json/motorConfig.json");
    }

    ~CanConfigTypeTest(){
        if(canInterfaceFile_.is_open()){
            canInterfaceFile_.close();
        }
    }

    void SetUp() override {
    }

};

TEST_F(CanConfigTypeTest, CAN_CONFIG_PARSE_SUCCESS) {
    json canJson = json::parse(canInterfaceFile_);
    ASSERT_TRUE(canConfig_.parse(canJson));
    ASSERT_FALSE(canConfig_.arduinoCanName.empty());
    ASSERT_FALSE(canConfig_.motorCanName.empty());
}

TEST_F(CanConfigTypeTest, CAN_CONFIG_PARSE_FAIL_WHEN_WRONG_FILE) {
    json canJson = json::parse(wrongFile_);
    ASSERT_FALSE(canConfig_.parse(canJson));
}