//
// Created by lily on 12/22/26.
//

#include <print>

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

int main(const int argc, char* argv[]) {
    bool show_help{};
    bool show_version{};

    std::string file_path;
    for (std::size_t i{1}; i < argc; ++i) {
        if (std::string arg = argv[i]; arg == "--help" || arg == "-h") {
            show_help = true;
        } else if (arg == "--version" || arg == "-v") {
            show_version = true;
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

    if (file_path.empty()) {
        show_main_message();
        return 1;
    }

    const std::string source{read_file(file_path)};

    Lexer lexer{source};

    std::println("\033[1m{:<9} {:<16} {}\033[0m", "POS", "KIND", "LEXEME");
    std::println("\033[2m{:-<40}\033[0m", "");

    for (;;) {
        Token next = lexer.next();
        if (next.kind == TokenKind::Eof) {
            break;
        }

        auto pos = std::format("{}:{}", next.line, next.column);
        std::println("\033[2m{:<9}\033[0m \033[36m{:<16}\033[0m {}",
                     pos, get_token_name(next.kind), next.lexeme);
    }
}