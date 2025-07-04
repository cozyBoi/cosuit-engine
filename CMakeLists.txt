cmake_minimum_required(VERSION 3.14)
project(cosuit_engine)
# C++ 버전 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# test coverage
# add_compile_options(--coverage -g)  # --coverage 플래그 추가
# add_link_options(--coverage)
# add_compile_options(-g)//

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
    ${CMAKE_SOURCE_DIR}/include/errorCode
    ${CMAKE_SOURCE_DIR}/include/log
    ${CMAKE_SOURCE_DIR}/include/module
    ${CMAKE_SOURCE_DIR}/include/util
    ${CMAKE_SOURCE_DIR}/include/driver
    ${CMAKE_SOURCE_DIR}/include/type
    ${CMAKE_SOURCE_DIR}/include/lcm
    ${CMAKE_SOURCE_DIR}/include/lcm/motor
    ${CMAKE_SOURCE_DIR}/include/lcm/sensor
    ${CMAKE_SOURCE_DIR}/include/exception
)

# 소스 파일
# main 함수 제외하고 추가 (gtest를 위함)
file(GLOB SOURCES
    ${CMAKE_SOURCE_DIR}/src/module/*.cpp
    ${CMAKE_SOURCE_DIR}/src/driver/*.cpp
    ${CMAKE_SOURCE_DIR}/src/log/*.cpp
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
  testExec
  ${TEST_SOURCES}
)

target_include_directories(testExec PRIVATE
    ${CMAKE_SOURCE_DIR}/test/mock
)

target_link_libraries(testExec
  cosuit_engine_lib
  GTest::gtest_main
  GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(testExec)

# # integration test
add_executable(motorMock integrationTest/motorMock.cpp)
target_include_directories(motorMock PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(motorMock lcm)

add_executable(sensorMock integrationTest/sensorMock.cpp)
target_include_directories(sensorMock PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sensorMock lcm)

# add_executable(motorActivator integrationTest/motorActivator.cpp)
# target_include_directories(motorActivator PRIVATE ${PROJECT_SOURCE_DIR}/include)
# target_link_libraries(motorActivator lcm)