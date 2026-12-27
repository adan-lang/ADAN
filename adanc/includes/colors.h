#pragma once

#include <string>

namespace Colors {
    /* Special */
    inline std::string Clear = "\033[0m";

    /* Pastel */
    inline std::string PastelRed = "\033[38;2;255;105;97m";
    inline std::string PastelOrange = "\033[38;2;255;179;71m";
    inline std::string PastelYellow = "\033[38;2;253;253;150m";
    inline std::string PastelGreen = "\033[38;2;150;222;150m";
    inline std::string PastelBlue = "\033[38;2;167;199;231m";
    inline std::string PastelPurple = "\033[38;2;195;177;225m";
} // namespace Colors
