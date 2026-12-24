//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_LOGGER_H
#define RAVEL_TRT_LOGGER_H
#include "NvInferRuntime.h"                       // ILogger / Severity
#include "ravel/common/logger/ravel_logger.h"     // 你的 ravel logger
#include "ravel/tensorrt/ravel_trt.h"
namespace ravel::tensorrt {

    class Logger final : public nvinfer1::ILogger {

        void log(Severity severity,
                 const char* msg) noexcept override {

            using tensorrt::ravel_trt_logger;              // 全局单例
            using Slv = Severity;

            switch (severity) {
            case Slv::kINTERNAL_ERROR:
            case Slv::kERROR:      ravel_trt_logger().error("TRT {}", msg); break;
            case Slv::kWARNING:    ravel_trt_logger().warn ("TRT {}", msg); break;
            case Slv::kINFO:       ravel_trt_logger().info ("TRT {}", msg); break;
            case Slv::kVERBOSE:    ravel_trt_logger().debug("TRT {}", msg); break;
            }
        }
    };
}
#endif //RAVEL_TRT_LOGGER_H

