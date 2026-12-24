//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_LOGGER_UTILS_H
#define RAVEL_LOGGER_UTILS_H
#include <cstdio>
#include <chrono>
#include <ctime>
#include <ostream>
#include <print>
#include <string>

namespace  ravel::logger {

    static std::string get_time_str() {
        thread_local int64_t cached_sec = -1;
        thread_local char    cached_prefix[24];   // "2026-11-10T18:38:09"
        thread_local int     cached_len = 0;

        auto now = std::chrono::system_clock::now();
        // ① 毫秒 -> 微秒
        int64_t us_total = std::chrono::duration_cast<std::chrono::microseconds>(
                               now.time_since_epoch()).count();
        int64_t sec = us_total / 1000000;
        int     us  = static_cast<int>(us_total % 1000000);

        if (sec != cached_sec) {
            cached_sec = sec;
            time_t t = static_cast<time_t>(sec);   // ② 显式转换，别用 auto
            std::tm tm_buf{};
#ifdef _WIN32
            localtime_s(&tm_buf, &t);
#else
            localtime_r(&t, &tm_buf);
#endif
            cached_len = std::snprintf(cached_prefix, sizeof(cached_prefix),
                "%04d-%02d-%02dT%02d:%02d:%02d",
                tm_buf.tm_year + 1900, tm_buf.tm_mon + 1, tm_buf.tm_mday,
                tm_buf.tm_hour, tm_buf.tm_min, tm_buf.tm_sec);
        }

        std::string result;
        result.reserve(40);                        // ③ 30 字符，留余量
        result += "[ ";
        result.append(cached_prefix, cached_len);
        result += '.';

        // ④ 微秒 6 位，从高位到低位展开拼接
        char us_buf[6];
        us_buf[0] = static_cast<char>('0' + (us / 100000) % 10);
        us_buf[1] = static_cast<char>('0' + (us / 10000)  % 10);
        us_buf[2] = static_cast<char>('0' + (us / 1000)   % 10);
        us_buf[3] = static_cast<char>('0' + (us / 100)    % 10);
        us_buf[4] = static_cast<char>('0' + (us / 10)     % 10);
        us_buf[5] = static_cast<char>('0' +  us            % 10);
        result.append(us_buf, 6);

        result += " ]";
        return result;
    }

    static void message(
            std::string_view time_str,
            std::string_view color,
            std::string_view level,
            std::string_view body) {

        std::print("{} [ {}{}\033[0m ] {}{}\033[0m\n",
             time_str,        // 已自带 "[ ... ]"
             color, level,    // [ INFO ]，括号默认色，INFO 染色
             color, body
             );    // 消息染色

        std::fflush(stdout);

    }
}
#endif //RAVEL_LOGGER_UTILS_H
