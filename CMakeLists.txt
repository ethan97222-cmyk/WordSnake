cmake_minimum_required(VERSION 3.16)
project(WordSnake VERSION 0.4 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(BUILD_GAME "Build SDL3 game" ON)

add_library(word_core
    src/Snake.cpp src/Board.cpp src/Dictionary.cpp
    src/WordleEngine.cpp src/GameSession.cpp)
target_include_directories(word_core PUBLIC include)

if(BUILD_GAME)
    find_package(SDL3 3.2 CONFIG REQUIRED)
    add_executable(WordSnake src/main.cpp src/Game.cpp src/Renderer.cpp)
    target_link_libraries(WordSnake PRIVATE word_core SDL3::SDL3)
    add_custom_command(TARGET WordSnake POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:WordSnake>/assets")
endif()

enable_testing()
add_executable(CoreTests tests/CoreTests.cpp)
target_link_libraries(CoreTests PRIVATE word_core)
if(MSVC)
    target_compile_options(CoreTests PRIVATE /UNDEBUG)
else()
    target_compile_options(CoreTests PRIVATE -UNDEBUG)
endif()
add_test(NAME WordSnakeCoreTests COMMAND CoreTests)
