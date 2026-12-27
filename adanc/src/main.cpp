#include <print>

#include "tokens.h"

int main() {
    Token local_token {
        TokenClass::Local, "local",
        1, 1
    };

    std::println("{}",local_token.to_string());
}