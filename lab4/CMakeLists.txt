cmake_minimum_required(VERSION 3.16)
project(ppois_lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(lab4 INTERFACE)
target_include_directories(lab4 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(lab4 INTERFACE cxx_std_17)

if(MSVC)
    set(LAB4_WARNINGS /W4 /permissive-)
else()
    set(LAB4_WARNINGS -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

add_executable(lab4_cli src/main.cpp)
target_link_libraries(lab4_cli PRIVATE lab4)
target_compile_options(lab4_cli PRIVATE ${LAB4_WARNINGS})

option(ENABLE_COVERAGE "Enable GCC coverage instrumentation for tests" OFF)
if(BUILD_TESTING)
    add_executable(lab4_tests tests/test_main.cpp)
    target_link_libraries(lab4_tests PRIVATE lab4)
    target_compile_options(lab4_tests PRIVATE ${LAB4_WARNINGS})
    add_test(NAME lab4_tests COMMAND lab4_tests)
endif()

if(ENABLE_COVERAGE AND BUILD_TESTING AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(lab4_tests PRIVATE --coverage -O0 -g)
    target_link_options(lab4_tests PRIVATE --coverage)
endif()

include(GNUInstallDirs)
install(TARGETS lab4_cli RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
