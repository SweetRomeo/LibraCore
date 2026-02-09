cmake_minimum_required(VERSION 4.0)
project(LibraCore)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(LibraCore src/main.cpp
        include/DatabaseManager.h
        src/DatabaseManager.cpp
        src/models/Book.cpp
        src/models/User.cpp
        include/models/Book.h
        include/models/User.h
        src/sqlite3.h
        src/sqlite3.c
)


add_executable(LibraCoreTests tests/BookTest.cpp
        src/models/Book.cpp
        )
target_link_libraries(LibraCoreTests GTest::gtest_main)
