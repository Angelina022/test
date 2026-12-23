cmake_minimum_required(VERSION 3.20)

project(ClientCore)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

add_executable(ClientCore
    main.cpp
    client.cpp
    database.cpp
)

target_link_libraries(ClientCore
    PRIVATE PostgreSQL::PostgreSQL
)
