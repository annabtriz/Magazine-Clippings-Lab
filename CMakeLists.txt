cmake_minimum_required(VERSION 3.24)

project(magazine_clippings)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(ramsonNote_test tests/ramsonNote_test.cpp src/ramsonNote.cpp)

target_link_libraries(ramsonNote_test PRIVATE Catch2::Catch2WithMain)
