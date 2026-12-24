//
// Created by HP on 2026/12/22.
//
#include "ravel/tensorrt/private/ravel_trt_engine_impl.h"

#include <fstream>
#include <stdexcept>

#include "ravel/tensorrt/private/ravel_trt_logger.h"
using nvinfer1::createInferRuntime;
using ravel::tensorrt::RavelTensorRTEngineImpl;
std::shared_ptr<nvinfer1::IRuntime>& ravel::tensorrt::get_runtime(){

    static Logger trt_logger;                              // ① 先活
    static std::shared_ptr<nvinfer1::IRuntime> runtime = [] {

        auto* p = createInferRuntime(trt_logger);
        if (!p) throw std::runtime_error("createInferRuntime failed");

        return std::shared_ptr<nvinfer1::IRuntime>(
            p, [](nvinfer1::IRuntime* r) {  delete r; });
    }();                                                   // ② 后建
    return runtime;
}

RavelTensorRTEngineImpl::RavelTensorRTEngineImpl()
{
    this -> runtime = get_runtime();
    this -> logger  = &ravel_trt_logger();
}
RavelTensorRTEngineImpl::~RavelTensorRTEngineImpl() = default;

bool RavelTensorRTEngineImpl::load(const std::string& model_path) {

    std::ifstream f(model_path, std::ios::binary);
    if (!f.is_open()){
        last_error = "open model failed, model path: " + model_path;
        logger -> error("open model failed, model path: {}", model_path);
        return false;
    }
    const std::vector data((std::istreambuf_iterator(f)),std::istreambuf_iterator<char>());
    engine.reset(runtime->deserializeCudaEngine(data.data(), data.size()));
    if (engine==nullptr){
        last_error = "load model failed, model path: " + model_path;
        logger -> error("load model failed, model path: {}", model_path);
        return false;
    }


    return true;
}

bool RavelTensorRTEngineImpl::is_loaded() const noexcept
{
    return this -> engine != nullptr;
}
