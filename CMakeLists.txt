cmake_minimum_required(VERSION 3.10)

project(BoostAsioExample)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 查找Boost库，需要系统已安装boost
find_package(Boost REQUIRED COMPONENTS system)

# 包含Boost头文件
include_directories(${Boost_INCLUDE_DIRS})

# 包含项目头文件目录
include_directories(include)

# 添加可执行文件
add_executable(tcp_client src/tcp_client.cpp)
add_executable(tcp_server src/tcp_server.cpp)
add_executable(async_tcp_server src/async_tcp_server.cpp)

# 链接Boost库
target_link_libraries(tcp_client ${Boost_LIBRARIES})
target_link_libraries(tcp_server ${Boost_LIBRARIES})
target_link_libraries(async_tcp_server ${Boost_LIBRARIES})

# 在Linux系统上链接pthread库
if(UNIX AND NOT APPLE)
    target_link_libraries(tcp_client pthread)
    target_link_libraries(tcp_server pthread)
    target_link_libraries(async_tcp_server pthread)
endif()