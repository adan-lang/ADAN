//
// Created by lily on 12/22/26.
//

#include <print>

#include <catch2/catch_session.hpp>

#include "lexer/lexer-helper.hh"
#include "lexer/lexer.hh"
#include "lexer/tokens.hh"

static constexpr std::string COMPILER_VERSION = "version-1.0.0";

static void show_main_message()
{
    std::println("\n"
        "\033[1mUsage:\033[0m adan \033[2m[options]\033[0m <file>\n"
        "\n"
        "\033[1mArguments:\033[0m\n"
        "    \033[32m--version\033[0m, \033[32m-v\033[0m     Get your "
        "version of ADAN that's on your machine.\n"
        "    \033[32m--help\033[0m, \033[32m-h\033[0m        Display "
        "this message.\n"
        "    \033[32m--tests\033[0m, \033[32m-t\033[0m       Run the "
        "built-in test suite.\n"
        "\n"
        "ADAN is in BETA and is a passion project of mine.\n"
        "\n"
        "Support the development of ADAN by starring the\n"
        "repository over on GitHub!\n"
        "\n"
        "  \u27a4  \033[1;3;34mhttps://git.adan.sh/\033[0m\n"
        "\n"
        "For reporting a bug, please create a new issue on GitHub."
        "\n");
}

// Runs every Catch2 test compiled into this binary (see tests/). Returns 0 only if all pass.
static int run_tests() {
    const char* args[] = {"adan"};
    return Catch::Session().run(1, args);
}

int main(const int argc, char* argv[]) {
    bool show_help{};
    bool show_version{};
    bool run_test_suite{};

    std::string file_path;
    for (int i{1}; i < argc; ++i) {
        if (std::string arg = argv[i]; arg == "--help" || arg == "-h") {
            show_help = true;
        } else if (arg == "--version" || arg == "-v") {
            show_version = true;
        } else if (arg == "--tests" || arg == "-t") {
            run_test_suite = true;
        } else {
            file_path = arg;
        }
    }

    if (show_help) {
        show_main_message();
        return 0;
    }

    if (show_version) {
        std::println("Compiler on {}\n", COMPILER_VERSION);
        return 0;
    }

    if (run_test_suite) {
        return run_tests();
    }

    if (file_path.empty()) {
        show_main_message();
        return 1;
    }

    const std::string source{read_file(file_path)};

    Lexer lexer{source};

    std::println("\033[1m{:<9} {:<16} {}\033[0m", "POS", "KIND", "LEXEME");
    std::println("\033[2m{:-<40}\033[0m", "");

    for (;;) {
        auto [kind, lexeme, line, column] = lexer.next();
        if (kind == TokenKind::Eof) {
            break;
        }

        auto pos = std::format("{}:{}", line, column);
        std::println("\033[2m{:<9}\033[0m \033[36m{:<16}\033[0m {}",
                     pos, get_token_name(kind), lexeme);
    }
}