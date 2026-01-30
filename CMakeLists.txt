cmake_minimum_required(VERSION 3.10)
project(CaesarCipher)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение флагов для профилирования
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pg -O2")
endif()

add_executable(CaesarCipher main.cpp CaesarCipher.cpp)s