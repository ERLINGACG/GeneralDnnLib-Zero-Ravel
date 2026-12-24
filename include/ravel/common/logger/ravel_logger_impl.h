//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_LOGGER_IMPL_H
#define RAVEL_LOGGER_IMPL_H
#include <format>

#include "ravel_logger.h"
#include "ravel_logger_utils.h"

namespace  ravel::logger {

    inline RavelLogger::RavelLogger()  {
        log_thread = std::thread([this] {
            while (true) {   // 队列没空就继续干
                RavelLogStruct log;
                {
                    std::unique_lock lock(log_mutex);
                    log_cv.wait(lock, [this] {
                        return !running || !log_queue.empty();   // 停或来活才继续
                    });
                    if (!running && log_queue.empty()) break;     // 收工条件
                    log = std::move(log_queue.front());
                    log_queue.pop();
                }   // 锁在这里释放
                auto [color, level] = std::visit([](const auto& l) {
                    return std::pair<std::string, std::string>{l.color, l.level};
                }, log.level);

                message(log.time_str, color, level, log.body);
            }
        });
    }

    inline RavelLogger::~RavelLogger() {
        {
            std::lock_guard lock(log_mutex);
            running = false;        // 锁内改，和 wait 谓词同步
        }
        log_cv.notify_all();        // 唤醒可能挂起在 wait 的线程
        if (log_thread.joinable()) log_thread.join();
        std::fflush(stdout);
    }


    template <typename... Args>
    void RavelLogger::info(std::string_view fmt, const Args&... args) {
        if (!is_enabled(log_level::l_info)) return;

        auto log_struct = RavelLogStruct{

            .level = krLInfo(),
            .time_str = get_time_str(),
            .body = std::vformat(fmt, std::make_format_args(args...))
        };
        std::lock_guard lock(log_mutex);
        log_queue.push(std::move(log_struct));
        log_cv.notify_one();
    }

    template <typename... Args>
    void RavelLogger::warn(std::string_view fmt, const Args&... args) {
        if (!is_enabled(log_level::l_warn)) return;

        auto log_struct = RavelLogStruct{

            .level = krLWarn(),
            .time_str = get_time_str(),
            .body = std::vformat(fmt, std::make_format_args(args...))
        };
        std::lock_guard lock(log_mutex);
        log_queue.push(std::move(log_struct));
        log_cv.notify_one();
    }

    template <typename... Args>
    void RavelLogger::error(std::string_view fmt, const Args&... args) {
        if (!is_enabled(log_level::l_error)) return;

        auto log_struct = RavelLogStruct{

            .level = krLError(),
            .time_str = get_time_str(),
            .body = std::vformat(fmt, std::make_format_args(args...))
        };
        std::lock_guard lock(log_mutex);
        log_queue.push(std::move(log_struct));
        log_cv.notify_one();
    }

    template <typename... Args>
    void RavelLogger::debug(std::string_view fmt, const Args&... args) {
        if (!is_enabled(log_level::l_debug)) return;

        auto log_struct = RavelLogStruct{

            .level = krLDebug(),
            .time_str = get_time_str(),
            .body = std::vformat(fmt, std::make_format_args(args...))
        };
        std::lock_guard lock(log_mutex);
        log_queue.push(std::move(log_struct));
        log_cv.notify_one();
    }

    inline RavelLogger& log() {
        static RavelLogger instance;      // 首次调用时构造，线程安全
        return instance;
    }


}
#endif //RAVEL_LOGGER_IMPL_H
