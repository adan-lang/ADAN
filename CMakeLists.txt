cmake_minimum_required(VERSION 4.5.2)

project(ADAN VERSION 1.3.3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++23, not -std=gnu++23
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)    # No C++20 modules here; turn on to use `import`

file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/adanc/includes/*.h")
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/adanc/src/*.cpp")

foreach (header IN LISTS PROJECT_HEADERS)
    get_filename_component(directory "${header}" DIRECTORY)
    list(APPEND PROJECT_INCLUDE_DIRS "${directory}")
endforeach()
list(REMOVE_DUPLICATES PROJECT_INCLUDE_DIRS)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/dependencies.cmake)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} ${PROJECT_HEADERS})
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME adan)

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE_DIRS})

include(cmake/tests.cmake)
