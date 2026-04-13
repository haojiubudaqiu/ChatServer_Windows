cmake_minimum_required(VERSION 3.16)
project(ChatServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_SILENCE_ALL_MSVC_EXT_CHECKS)
endif()

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/thirdparty)

find_package(Boost REQUIRED COMPONENTS system thread)

set(MYSQL_ROOT "E:/MYSQL" CACHE PATH "MySQL root directory")
set(MYSQL_INCLUDE_DIR "${MYSQL_ROOT}/include" CACHE PATH "MySQL include directory")
set(MYSQL_LIBRARY "${MYSQL_ROOT}/lib/libmysql.lib" CACHE PATH "MySQL library")

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_subdirectory(src)
