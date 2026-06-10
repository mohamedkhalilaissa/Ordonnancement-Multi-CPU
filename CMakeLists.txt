cmake_minimum_required(VERSION 3.16)

project(process_scheduler VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    scheduler_core
    ordonnancement/Processus.cpp
    ordonnancement/Scheduler.cpp
)

target_include_directories(
    scheduler_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/ordonnancement
)

add_executable(prog ordonnancement/main.cpp)
target_link_libraries(prog PRIVATE scheduler_core)

function(enable_project_warnings target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(
            ${target_name}
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )
    endif()
endfunction()

enable_project_warnings(scheduler_core)
enable_project_warnings(prog)

include(CTest)

if(BUILD_TESTING)
    add_executable(scheduler_tests tests/scheduler_tests.cpp)
    target_link_libraries(scheduler_tests PRIVATE scheduler_core)
    enable_project_warnings(scheduler_tests)
    add_test(NAME scheduler_tests COMMAND scheduler_tests)
endif()
