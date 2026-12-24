//
// Created by HP on 2026/12/24.
//
#include "ravel/tensorrt/runtime/ravel_trt_runtime.h"
#include "ravel/tensorrt/private/ravel_trt_engine_impl.h"
#include "ravel/tensorrt/private/ravel_trt_logger.h"

void ravel::tensorrt::setMaxThreads(const int32_t max_threads) {
    auto& runtime = get_runtime();
    const bool ok = runtime->setMaxThreads(max_threads);
    if (!ok) ravel_trt_logger().warn("setMaxThreads({}) failed", max_threads);
}

void ravel::tensorrt::setTemporaryDirectory(const char* temp_dir)
{
    auto& runtime = get_runtime();
    runtime->setTemporaryDirectory(temp_dir);
}

void ravel::tensorrt::setEngineHostCodeAllowed(bool is_allowed) {
    auto& runtime = get_runtime();
    runtime->setEngineHostCodeAllowed(is_allowed);
}

void ravel::tensorrt::setDLACore(int32_t core_id)
{
    auto& runtime = get_runtime();
    runtime->setDLACore(core_id);
}
