cmake_minimum_required(VERSION 3.20)
project(advent_of_code LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(MSVC)
    add_compile_options(/W4 /WX /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror)
endif()

add_subdirectory(common)

function(add_days YEAR)
    file(GLOB DAY_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/day*")
    foreach(DAY_DIR ${DAY_DIRS})
        get_filename_component(DAY ${DAY_DIR} NAME)
        file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "${DAY_DIR}/*.cpp" "${DAY_DIR}/*.hpp")
        if(NOT DAY_SOURCES MATCHES "\.cpp")
            continue()
        endif()
        set(TARGET ${YEAR}_${DAY})
        add_executable(${TARGET} ${DAY_SOURCES})
        target_link_libraries(${TARGET} PRIVATE common)
        set_target_properties(${TARGET} PROPERTIES
            FOLDER ${YEAR}
            OUTPUT_NAME ${DAY}
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${YEAR}"
            VS_DEBUGGER_WORKING_DIRECTORY "${DAY_DIR}")
    endforeach()
endfunction()

file(GLOB YEAR_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/20[0-9][0-9]")
foreach(YEAR_DIR ${YEAR_DIRS})
    if(EXISTS "${YEAR_DIR}/CMakeLists.txt")
        add_subdirectory(${YEAR_DIR})
    endif()
endforeach()
