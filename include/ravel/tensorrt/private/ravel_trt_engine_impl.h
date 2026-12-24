//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_ENGINE_IMPL_H
#define RAVEL_TRT_ENGINE_IMPL_H
#include <memory>
#include <NvInfer.h>
#include <NvInferRuntime.h>
#include <string>
#include "ravel/common/logger/ravel_logger.h"

namespace ravel::tensorrt {


    std::shared_ptr<nvinfer1::IRuntime>& get_runtime();


    struct RavelTensorRTEngineImpl {

        std::shared_ptr<nvinfer1::IRuntime>    runtime;
        std::unique_ptr<nvinfer1::ICudaEngine> engine;
        logger::RavelLogger* logger;

        std::string last_error;

        RavelTensorRTEngineImpl();
        ~RavelTensorRTEngineImpl();

        bool load(const std::string& model_path);
        bool is_loaded() const noexcept;


    };
}
#endif //RAVEL_TRT_ENGINE_IMPL_H
