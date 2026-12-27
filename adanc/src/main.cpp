#include <exception>
#include <print>
#include <string>

#include "scanner.h"
#include "tokens.h"
#include "tools.h"

int main(const int argc, char* argv[]) {
    if (argc < 2) {
        std::println(stderr, "Usage: {} <file>", argv[0]);
        return 1;
    }

    const std::string source{read_file(argv[1])};
    Lexer scanner(source);

    try {
        for (Token token = scanner.next(); token.token_class != TokenClass::Eof; token = scanner.next()) {
            std::println("{}", token.to_string(false));
        }
    } catch (const std::exception& error) {
        std::println(stderr, "{}", error.what());
        return 1;
    }
}
