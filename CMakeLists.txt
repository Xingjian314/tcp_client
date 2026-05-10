cmake_minimum_required(VERSION 3.16)
project(tcp_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(server server.cpp)
target_link_libraries(server Qt6::Widgets Qt6::Network)

add_executable(client client.cpp)
target_link_libraries(client Qt6::Widgets Qt6::Network)
