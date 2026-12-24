//
// Created by lily on 12/23/26.
//

#pragma once

#include <fstream>
#include <print>
#include <sstream>
#include <string>

static std::string read_file(std::string source_file)
{
    std::ifstream file(source_file);
    if (!file.is_open())
    {
        std::println("Couldn't read file: {}", source_file);
        return "";
    }

    std::ostringstream string_stream;
    string_stream << file.rdbuf();

    return string_stream.str();
}