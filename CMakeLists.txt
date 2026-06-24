cmake_minimum_required(VERSION 3.15)
project(OnlineJudge CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

file(GLOB_RECURSE SOURCES
    "main.cpp"
    "vfs/*.cpp"
    "ds/*.cpp"
    "domain/*.cpp"
    "logic/*.cpp"
    "server/*.cpp"
)

add_executable(judge ${SOURCES})

if(WIN32)
    target_link_libraries(judge PRIVATE ws2_32 shell32)
endif()
