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
    ${CMAKE_SOURCE_DIR}/include/lcm/send_2
)

# 소스 파일
file(GLOB SOURCES
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

# 실행 파일 생성
add_executable(cosuit_engine
    ${SOURCES}
)

# 정적 LCM 라이브러리 링크
target_link_libraries(cosuit_engine
    lcm
)

enable_testing()

# 소스 파일
file(GLOB TEST_SOURCES
    ${CMAKE_SOURCE_DIR}/test/*.cpp
)

add_executable(
  LcmHandlerTest
  ${TEST_SOURCES}
)
target_link_libraries(
  LcmHandlerTest
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(LcmHandlerTest)