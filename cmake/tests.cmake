# Test programs. EXCLUDE_FROM_ALL keeps them (and Catch2) out of a plain build;
# `make test` builds them by name.

# Everything except the program's entry point.
set(TESTED_SOURCES ${PROJECT_SOURCES})
list(FILTER TESTED_SOURCES EXCLUDE REGEX "/adanc/src/main\\.cpp$")

# Unit tests.
add_executable(adan_tests EXCLUDE_FROM_ALL tests/lexer-tests.cpp ${TESTED_SOURCES})
target_include_directories(adan_tests PRIVATE ${PROJECT_INCLUDE_DIRS})
target_link_libraries(adan_tests PRIVATE Catch2::Catch2WithMain)

# Fuzzer. Needs Clang, which includes libFuzzer. The lexer is compiled again here
# because the sanitizers have to instrument it.
set(FUZZ_SANITIZERS -fsanitize=fuzzer,address,undefined)
add_executable(adan_fuzz EXCLUDE_FROM_ALL tests/lexer-fuzz.cpp ${TESTED_SOURCES})
target_include_directories(adan_fuzz PRIVATE ${PROJECT_INCLUDE_DIRS})
# Without -fno-sanitize-recover, undefined behavior is printed but doesn't fail.
target_compile_options(adan_fuzz PRIVATE ${FUZZ_SANITIZERS} -fno-sanitize-recover=all -g)
target_link_options(adan_fuzz PRIVATE ${FUZZ_SANITIZERS})
