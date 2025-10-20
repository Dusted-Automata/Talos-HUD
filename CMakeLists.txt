cmake_minimum_required(VERSION 3.16)
project(robotic_sim C)

set(CMAKE_C_STANDARD 99)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")


find_package(raylib QUIET)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/sim.c)

add_subdirectory(thirdparty/SDL EXCLUDE_FROM_ALL)
add_executable(robotic_sim ${SOURCES})

target_link_libraries(robotic_sim PRIVATE SDL3::SDL3)
target_include_directories(robotic_sim PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_compile_options(robotic_sim PRIVATE
    -Wall        # Enable most warnings
    -Wextra      # Enable even more warnings
    -Wno-unused-parameter
    -Wno-unused-variable
    -Wno-unused-function
    -Wno-gnu-anonymous-struct 
    -Wno-nested-anon-types
    -Wno-missing-field-initializers
    # -msse4.1
)

if(UNIX AND NOT APPLE)
    target_link_libraries(robotic_sim PRIVATE GL m pthread dl rt )
endif()
