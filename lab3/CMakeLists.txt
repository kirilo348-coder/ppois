cmake_minimum_required(VERSION 3.20)
project(game_development_lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable line coverage instrumentation" OFF)

if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0)
    add_link_options(--coverage)
endif()

include(CTest)

file(GLOB_RECURSE DOMAIN_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
list(FILTER DOMAIN_SOURCES EXCLUDE REGEX "/main\\.cpp$")

add_library(game_development STATIC ${DOMAIN_SOURCES})
target_include_directories(game_development
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(game_lab3 src/main.cpp)
target_link_libraries(game_lab3 PRIVATE game_development)

enable_testing()
add_executable(game_lab3_tests tests/domain_tests.cpp)
target_link_libraries(game_lab3_tests PRIVATE game_development)
add_test(NAME game_lab3_tests COMMAND game_lab3_tests)

install(TARGETS game_lab3 RUNTIME DESTINATION bin)

find_program(GCOVR_EXECUTABLE gcovr)

add_custom_target(coverage
    COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure
    COMMAND ${CMAKE_COMMAND}
        "-DGCOVR_EXECUTABLE=${GCOVR_EXECUTABLE}"
        "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-DOBJECT_DIRECTORY=${CMAKE_BINARY_DIR}/CMakeFiles/game_development.dir"
        "-DREPORT_DIRECTORY=${CMAKE_CURRENT_SOURCE_DIR}/coverage-report"
        -P ${CMAKE_CURRENT_SOURCE_DIR}/scripts/run_coverage.cmake
    COMMENT "Running tests and generating coverage report"
)
add_dependencies(coverage game_lab3_tests game_lab3)
