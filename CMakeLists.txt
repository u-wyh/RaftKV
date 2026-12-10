cmake_minimum_required(VERSION 3.16)
project(RaftKV LANGUAGES CXX)

add_library(raftkv src/kv/state_machine.cpp)
target_include_directories(raftkv PUBLIC src)
target_compile_features(raftkv PUBLIC cxx_std_17)

include(CTest)
if(BUILD_TESTING)
    add_executable(raftkv_state_machine_test tests/state_machine_test.cpp)
    target_link_libraries(raftkv_state_machine_test PRIVATE raftkv)
    add_test(NAME state_machine COMMAND raftkv_state_machine_test)
endif()
