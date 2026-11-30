cmake_minimum_required(VERSION 3.16)

project(PWJC_26Z_PROJ LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Najpierw Catch2 zainstalowany w systemie (np. apt install catch2); gdy go brak, pobieramy z GitHuba.
find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.7.1
    )
    FetchContent_MakeAvailable(Catch2)
endif()

# Cała logika programu; prog i testy korzystają z tej samej biblioteki.
add_library(pwjc_core STATIC
    ArgumentParser.cpp
    BasicSolver.cpp
    DataLoader.cpp
    distances.cpp
    MatchingValidator.cpp
    NumberParsing.cpp
    ResultWriter.cpp
)
target_include_directories(pwjc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
    target_compile_options(pwjc_core PUBLIC /W4)
else()
    target_compile_options(pwjc_core PUBLIC -Wall -Wextra -pedantic)
endif()

add_executable(prog main.cpp)
target_link_libraries(prog PRIVATE pwjc_core)

include(CTest)

# Każdy plik tests/test_<nazwa>.cpp to osobny program testowy i osobny test CTest.
foreach(test_name IN ITEMS arguments basic_solver data_model data_parser result_writer)
    add_executable(test_${test_name} tests/test_${test_name}.cpp)
    target_link_libraries(test_${test_name} PRIVATE pwjc_core Catch2::Catch2WithMain)
    target_compile_definitions(test_${test_name} PRIVATE PROJECT_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    add_test(NAME ${test_name} COMMAND test_${test_name})
endforeach()
