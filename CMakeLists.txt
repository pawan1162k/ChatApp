cmake_minimum_required(VERSION 3.16)
project(ChatApp LANGUAGES CXX)

function(add_chat_executable target source)
    add_executable(${target} ${source})
    target_include_directories(${target} PRIVATE include)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )
endfunction()

add_chat_executable(server apps/server.cpp)

include(CTest)
if(BUILD_TESTING)
    add_chat_executable(socket_test tests/socket_test.cpp)
    add_test(NAME socket_ownership COMMAND socket_test)
endif()
