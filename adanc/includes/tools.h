#pragma once

#include <fstream>
#include <print>
#include <sstream>

static std::string read_file(std::string source_file) {
    std::ifstream file(source_file);
    if (!file.is_open()) {
        std::println("Couldn't read file \"{}\"", source_file);
        return "";
    }

    std::ostringstream stream;
    stream << file.rdbuf();
    
    return stream.str();
}