cmake_minimum_required(VERSION 3.25)

project(ADAN VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++23, not -std=gnu++23

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()

# Every .cpp under adanc/ (main.cpp, src/...) is part of the one `adan` binary.
file(GLOB_RECURSE ADAN_SOURCES
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/*.cpp"
)

add_executable(adan ${ADAN_SOURCES})

# Headers are included as "lexer/lexer.hh", "tools.hh", etc.
target_include_directories(adan PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/includes"
)

target_compile_features(adan PRIVATE cxx_std_23)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(adan PRIVATE -Wall -Wextra)
elseif (MSVC)
    target_compile_options(adan PRIVATE /W4)
endif ()

# Dependencies

include(FetchContent)
FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1)
FetchContent_MakeAvailable(Catch2)

# `adan --tests` runs the suite from inside the compiler binary, so the test
# sources and Catch2 (without its own main) are built into `adan` as well.
file(GLOB_RECURSE ADAN_TEST_SOURCES
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"
)
target_sources(adan PRIVATE ${ADAN_TEST_SOURCES})
target_link_libraries(adan PRIVATE Catch2::Catch2)

# Tests. EXCLUDE_FROM_ALL keeps a plain build producing only `adan`;
# build the test runner explicitly with: cmake --build build --target tests
add_executable(tests EXCLUDE_FROM_ALL
        tests/lexer-tests.cpp
        adanc/src/lexer/lexer.cpp
)
target_include_directories(tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/adanc/includes"
)
target_compile_features(tests PRIVATE cxx_std_23)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)

# The integration test lexes quick-reference.adn straight from the source tree.
target_compile_definitions(adan PRIVATE
        ADAN_QUICK_REFERENCE="${CMAKE_CURRENT_SOURCE_DIR}/quick-reference.adn")
target_compile_definitions(tests PRIVATE
        ADAN_QUICK_REFERENCE="${CMAKE_CURRENT_SOURCE_DIR}/quick-reference.adn")
