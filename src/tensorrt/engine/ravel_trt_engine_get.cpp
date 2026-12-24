//
// Created by HP on 2026/12/24.
//
#include "ravel/tensorrt/engine/ravel_trt_engine.h"
#include <memory>

#include "ravel/tensorrt/private/ravel_trt_engine_impl.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/private/ravel_trt_typ_to_dtyp.h"
using ravel::tensorrt::RavelTensorRTEngine;
using ravel::tensorrt::RavelTensorRTEngineImpl;
std::vector<int64_t> RavelTensorRTEngine::getTensorShape(const std::string& name) const
{
    auto dims = impl->engine->getTensorShape(name.c_str());
    return std::vector(dims.d, dims.d + dims.nbDims);
}

std::vector<std::string> RavelTensorRTEngine::getTensorShapeNames() const
{
    std::vector<std::string> names;
    const auto count = impl->engine->getNbIOTensors();
    for (int i = 0; i < count; i++){
        names.push_back(impl->engine->getIOTensorName(i));
    }
    return names;
}

ravel::data::RavelDataType RavelTensorRTEngine::getTensorDataType(const std::string& name) const
{
    auto dtyp = impl->engine->getTensorDataType(name.c_str());
    return fromTrt(dtyp);
}

ravel::data::RavelIO RavelTensorRTEngine::getTensorIOType(const std::string& name) const
{
    const auto mode = impl->engine->getTensorIOMode(name.c_str());
    return ioFromTrt(mode);
}

int64_t RavelTensorRTEngine::getDeviceMemory() const {
    return impl->engine->getDeviceMemorySizeV2();;
}
