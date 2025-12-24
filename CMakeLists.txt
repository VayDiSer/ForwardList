cmake_minimum_required(VERSION 3.14)
project(ForwardList_Project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(test_forwardlist testForwardLists.cpp)
target_link_libraries(test_forwardlist gtest gtest_main)

enable_testing()
add_test(NAME ForwardListTests COMMAND test_forwardlist)
