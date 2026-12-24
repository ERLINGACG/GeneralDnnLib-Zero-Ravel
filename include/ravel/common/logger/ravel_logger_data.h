//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_LOGGER_DATA_H
#define RAVEL_LOGGER_DATA_H
#include <string>
#include <variant>

namespace ravel::logger
{

    enum class log_level : std::uint8_t {
        l_debug = 0,
        l_info,
        l_warn,
        l_error
    };


    struct krLInfo {
        std::string level = "INFO ";
        std::string color = "\033[32m";
    };

    struct krLWarn  {
        std::string level = "WARN ";
        std::string color = "\033[33m";
    };

    struct krLError {
        std::string level = "ERROR";
        std::string color = "\033[31m";
    };

    struct krLDebug {
        std::string level = "DEBUG";
        std::string color = "\033[36m";
    };

    using krLLevel = std::variant<krLInfo, krLWarn, krLError, krLDebug>;

    struct RavelLogStruct {

        krLLevel   level;
        std::string time_str;
        std::string body;
    };


}
#endif //RAVEL_LOGGER_DATA_H
