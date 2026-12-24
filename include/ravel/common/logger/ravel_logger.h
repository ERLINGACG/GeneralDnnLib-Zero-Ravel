//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_LOGGER_H
#define RAVEL_LOGGER_H
#include <atomic>
#include <mutex>
#include <queue>
#include <condition_variable>

#include "ravel_logger_data.h"

namespace ravel::logger{



    class RavelLogger {

        std::atomic<bool> running = true;
        std::queue<RavelLogStruct> log_queue;

        std::mutex  log_mutex;
        std::condition_variable log_cv;
        std::thread log_thread;

        std::atomic<uint8_t> enabled_{0b1111};
    private:
    public:
        explicit RavelLogger();
        ~RavelLogger();

        void set_enabled(log_level lvl, bool on) noexcept {
            auto bit = static_cast<std::uint8_t>(1u << static_cast<std::uint8_t>(lvl));
            if (on) enabled_.fetch_or(bit);
            else    enabled_.fetch_and(static_cast<std::uint8_t>(~bit));
        }

        [[nodiscard]] bool is_enabled(log_level lvl) const noexcept {
            return (enabled_.load() & static_cast<std::uint8_t>(1u << static_cast<std::uint8_t>(lvl))) != 0;
        }

        template<typename ... Args> void info(
               std::string_view fmt,
               const Args&... args
           );

        template<typename ... Args> void warn(
                std::string_view fmt,
                const Args&... args
            );

        template<typename ... Args> void error(
                std::string_view fmt,
                const Args&... args
            );

        template<typename ... Args> void debug(
                std::string_view fmt,
                const Args&... args
            );
    };


}
#include "ravel_logger_impl.h"
#endif //RAVEL_LOGGER_H
