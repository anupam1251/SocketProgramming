cmake_minimum_required(VERSION 3.10)
project(exmaple1)

add_executable(exampleserverExe server.cpp)
add_executable(exampleclientExe client.cpp)

set_target_properties(exampleclientExe exampleclientExe
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/example1"
)