cmake_minimum_required(VERSION 3.20)
project(advent_of_code_2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(MSVC)
    add_compile_options(/W4 /WX /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror)
endif()

add_subdirectory(common)

file(GLOB DAY_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/day*")
foreach(DAY_DIR ${DAY_DIRS})
    get_filename_component(DAY ${DAY_DIR} NAME)
    file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "${DAY_DIR}/*.cpp" "${DAY_DIR}/*.hpp")
    if(NOT DAY_SOURCES MATCHES "\.cpp")
        continue()
    endif()
    add_executable(${DAY} ${DAY_SOURCES})
    target_link_libraries(${DAY} PRIVATE common)
    set_target_properties(${DAY} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${DAY_DIR}")
endforeach()
