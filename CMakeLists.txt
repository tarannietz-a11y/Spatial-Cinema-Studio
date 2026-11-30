cmake_minimum_required(VERSION 3.24)

project(SpatialCinemaStudio
    VERSION 0.1.0
    DESCRIPTION "Open spatial-audio and film-production toolkit"
    LANGUAGES CXX
)

option(SCS_BUILD_TESTS "Build Spatial Cinema Studio tests" ON)

add_library(scs_core
    src/core/project.cpp
    src/compatibility/tool_detector.cpp
)
add_library(scs::core ALIAS scs_core)

target_compile_features(scs_core PUBLIC cxx_std_20)
target_include_directories(scs_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(MSVC)
    target_compile_options(scs_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(scs_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(scs
    src/main.cpp
)
target_link_libraries(scs PRIVATE scs::core)

if(SCS_BUILD_TESTS)
    enable_testing()
    add_executable(scs_core_tests tests/core/project_tests.cpp)
    target_link_libraries(scs_core_tests PRIVATE scs::core)
    add_test(NAME scs_core_tests COMMAND scs_core_tests)

    add_executable(scs_compatibility_tests tests/compatibility/tool_detector_tests.cpp)
    target_link_libraries(scs_compatibility_tests PRIVATE scs::core)
    add_test(NAME scs_compatibility_tests COMMAND scs_compatibility_tests)
endif()
