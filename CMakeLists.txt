cmake_minimum_required(VERSION 3.14)
project(cosuit_engine)
# C++ 버전 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# google test
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

# lcm 설정
find_package(lcm REQUIRED)
include(${LCM_USE_FILE})

# include 경로 설정
include_directories(
    ${CMAKE_SOURCE_DIR}/include/
    ${CMAKE_SOURCE_DIR}/include/lcm/shap_1
    ${CMAKE_SOURCE_DIR}/include/lcm/send_2
    ${CMAKE_SOURCE_DIR}/include/lcm/send_3
    ${CMAKE_SOURCE_DIR}/include/lcm/send_4
    ${CMAKE_SOURCE_DIR}/include/lcm/send_5
    ${CMAKE_SOURCE_DIR}/include/lcm/send_6
    ${CMAKE_SOURCE_DIR}/include/errorCode
    ${CMAKE_SOURCE_DIR}/include/log
    ${CMAKE_SOURCE_DIR}/include/module
    ${CMAKE_SOURCE_DIR}/include/util
    ${CMAKE_SOURCE_DIR}/include/driver
    ${CMAKE_SOURCE_DIR}/include/type
)

# 소스 파일
# main 함수 제외하고 추가 (gtest를 위함)
file(GLOB SOURCES
    ${CMAKE_SOURCE_DIR}/src/module/*.cpp
    ${CMAKE_SOURCE_DIR}/src/driver/*.cpp
    ${CMAKE_SOURCE_DIR}/src/log/*.cpp
    ${CMAKE_SOURCE_DIR}/src/EventHandler.cpp
)

# main을 제외한 라이브러리 생성
add_library(cosuit_engine_lib STATIC
    ${SOURCES}
)

# 정적 LCM 라이브러리 링크
target_link_libraries(cosuit_engine_lib
    lcm
)

# 실행 파일 생성
add_executable(cosuit_engine
    src/main.cpp
)

target_link_libraries(cosuit_engine cosuit_engine_lib)


enable_testing()

# 소스 파일
file(GLOB TEST_SOURCES
    ${CMAKE_SOURCE_DIR}/test/*.cpp
)

add_executable(
  LcmHandlerTest
  ${TEST_SOURCES}
)

target_link_libraries(LcmHandlerTest
  cosuit_engine_lib
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(LcmHandlerTest)

# integration test
add_executable(ruleBasedModule integrationTest/ruleBasedModule.cpp)
target_include_directories(ruleBasedModule PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(ruleBasedModule lcm)

add_executable(motorActivator integrationTest/motorActivator.cpp)
target_include_directories(motorActivator PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(motorActivator lcm)