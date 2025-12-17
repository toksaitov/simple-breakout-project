cmake_minimum_required(VERSION 3.22)
project(breakout)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

# raylib
set(RAYLIB_VERSION 5.5)
FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
)
FetchContent_MakeAvailable(raylib)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples

if(APPLE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")
elseif(UNIX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -fsanitize=address -fsanitize=undefined")
endif()

add_executable(
    breakout
        breakout.cpp
        game.h
        sprite.h
        sprite.cpp
        assets.h
        assets.cpp
        graphics.h
        graphics.cpp
        level.h
        level.cpp
        ball.h
        ball.cpp
        paddle.h
        paddle.cpp
)
target_link_libraries(breakout PRIVATE raylib glfw)

target_compile_definitions(${PROJECT_NAME} PRIVATE ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/data/")
