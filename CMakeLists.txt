cmake_minimum_required(VERSION 3.16)
project(main CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
# Uzyj zainstalowanego raylib, a jesli go brak, pobierz i zbuduj
find_package(raylib 5.5 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(raylib)
endif()
 
include(FetchContent)
FetchContent_Declare(raygui
    GIT_REPOSITORY https://github.com/raysan5/raygui.git
    GIT_TAG 4.0
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR src)
FetchContent_MakeAvailable(raygui)

add_executable(main main.cpp)
target_include_directories(main PRIVATE ${raygui_SOURCE_DIR}/src)
target_link_libraries(main PRIVATE raylib)
 