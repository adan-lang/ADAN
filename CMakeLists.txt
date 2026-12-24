cmake_minimum_required(VERSION 4.4)

project(ADAN VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++23, not -std=gnu++23

file(GLOB_RECURSE PROJECT_HEADERS
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/includes/*.hh"
)

file(GLOB_RECURSE PROJECT_SOURCES
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/*.cpp"
)

foreach (_header IN LISTS PROJECT_HEADERS)
    get_filename_component(_dir "${_header}" DIRECTORY)
    list(APPEND PROJECT_INCLUDE_DIRS "${_dir}")
endforeach ()

list(REMOVE_DUPLICATES PROJECT_INCLUDE_DIRS)

add_executable(adan ${PROJECT_SOURCES})
target_include_directories(adan PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/includes"
)