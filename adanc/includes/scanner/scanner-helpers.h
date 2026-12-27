#pragma once

#include <cstdint>
#include <string_view>

enum class TokenClass : std::uint8_t;

std::string_view token_class_name(TokenClass token_class);