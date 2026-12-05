cmake_minimum_required(VERSION 3.20)

project(laba_n6)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_library(laba_n6_lib
     src/objects.cpp
     src/criterion.cpp
     src/store.cpp
 "src/service.cpp")

target_include_directories(laba_n6_lib PUBLIC
    src
)

add_executable(laba_oop_s3_n6
    main.cpp
)

target_link_libraries(laba_oop_s3_n6
    laba_n6_lib
)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(laba_n6_tests
    tests/test.cpp
)

target_link_libraries(laba_n6_tests
    laba_n6_lib
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(laba_n6_tests)