cmake_minimum_required(VERSION 3.16)
project(PVZ_BOX_logic_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gear_effects_test tests/gear_effects_test.cpp)
target_include_directories(gear_effects_test PRIVATE pvz-src/Lawn)
add_executable(roguelike_session_test tests/roguelike_session_test.cpp)
target_include_directories(roguelike_session_test PRIVATE pvz-src/Lawn)
add_executable(wave_director_test tests/wave_director_test.cpp)
target_include_directories(wave_director_test PRIVATE pvz-src/Lawn)

enable_testing()
add_test(NAME gear_effects COMMAND gear_effects_test)
add_test(NAME roguelike_session COMMAND roguelike_session_test)
add_test(NAME wave_director COMMAND wave_director_test)
