include(FetchContent)

# Catch2: unit testing. Link a test target with Catch2::Catch2WithMain.
# EXCLUDE_FROM_ALL keeps it from being compiled until a target links to it.
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.1
    GIT_SHALLOW    TRUE
    EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(Catch2)
