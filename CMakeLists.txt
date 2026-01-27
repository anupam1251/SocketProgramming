cmake_minimum_required(VERSION 3.10)
project(serverClient)


add_executable(serverExe server.cpp)
add_executable(clientExe client.cpp)

add_subdirectory(example1)