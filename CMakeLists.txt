cmake_minimum_required(VERSION 3.20)

project(MundoBot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(dpp CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)

add_executable(MundoBot
    src/main.cpp
    src/bot.cpp
    src/Database/database.cpp
    src/commands.cpp
    src/dice.cpp
)

target_include_directories(MundoBot PRIVATE include)
target_link_libraries(MundoBot PRIVATE 
    dpp::dpp
    SQLite::SQLite3
)