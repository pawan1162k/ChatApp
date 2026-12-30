cmake_minimum_required(VERSION 3.16)
project(ChatApp LANGUAGES CXX)

add_executable(server apps/server.cpp)
set_target_properties(server PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
