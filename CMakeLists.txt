cmake_minimum_required(VERSION 3.20)
project(RoboGM VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        "src/*.cpp"
        "src/*.h"
)

configure_file(${CMAKE_SOURCE_DIR}/assets/levels.txt ${CMAKE_BINARY_DIR}/levels.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/assets/controls.toml ${CMAKE_BINARY_DIR}/controls.toml COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/assets/theme.toml ${CMAKE_BINARY_DIR}/theme.toml COPYONLY)

if (MINGW)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libgcc -static-libstdc++ -static")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif ()

if (MSVC)
    add_compile_options(/utf-8)
else ()
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif ()

add_executable(${PROJECT_NAME} ${SOURCES})
