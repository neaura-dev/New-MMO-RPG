cmake_minimum_required(VERSION 3.16)

project(MMO-RPG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    foreach(flag_var CMAKE_C_FLAGS_DEBUG CMAKE_CXX_FLAGS_DEBUG)
        if(${flag_var} MATCHES "/Zi")
            string(REGEX REPLACE "/Zi" "/Z7" ${flag_var} "${${flag_var}}")
        endif()
        if(${flag_var} MATCHES "/ZI")
            string(REGEX REPLACE "/ZI" "/Z7" ${flag_var} "${${flag_var}}")
        endif()
    endforeach()
endif()

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)