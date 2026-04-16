cmake_minimum_required(VERSION 3.14)
project(gtest-demo VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── 开启代码覆盖率（GCC/Clang）────────────────────────────────────────────
option(ENABLE_COVERAGE "Enable code coverage" OFF)
if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ── 业务库 ────────────────────────────────────────────────────────────────
add_library(calculator src/calculator.cpp)
target_include_directories(calculator PUBLIC src)

# ── 自动下载 GoogleTest ────────────────────────────────────────────────────
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/v1.14.0.zip
)
# 不安装 gtest 到系统路径
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ── 测试可执行文件 ─────────────────────────────────────────────────────────
enable_testing()

add_executable(calculator_test tests/calculator_test.cpp)
target_link_libraries(calculator_test
    PRIVATE calculator GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(calculator_test)
