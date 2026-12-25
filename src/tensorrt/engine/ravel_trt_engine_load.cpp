//
// Created by HP on 2026/12/22.
//
#include "ravel/tensorrt/engine/ravel_trt_engine.h"
#include "ravel/tensorrt/private/ravel_trt_engine_impl.h"
using ravel::tensorrt::RavelTensorRTEngineImpl;
using ravel::tensorrt::RavelTensorRTEngine;

bool RavelTensorRTEngine::load(const std::string& model_path) {

    const auto ret = impl->load(model_path);
    if (ret){
        auto& engine = this->impl->engine;
        if (ret && config.budget) {                       // 只有用户明确要流式才碰它
            if (!impl->engine->setWeightStreamingBudgetV2(config.budget)) {
                logger->warn(
                    "weight streaming failed: budget={} (需要构建期开启 "
                    "BuilderFlag::kWEIGHT_STREAMING，且无活跃 context)",
                    config.budget);
            }
            logger->info("weight streaming budget={}B streamable={}B",
                         config.budget,
                         impl->engine->getStreamableWeightsSize()
            );
        }
    }
    return ret;
}

bool RavelTensorRTEngine::is_loaded() const noexcept{
    return impl->is_loaded();
}

const std::string& RavelTensorRTEngine::getLastError() const noexcept{
    return impl->last_error;
}

