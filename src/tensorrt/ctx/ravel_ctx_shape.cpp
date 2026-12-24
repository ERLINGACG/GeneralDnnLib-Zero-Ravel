//
// Created by HP on 2026/12/23.
//

#include "ravel/tensorrt/ctx/ravel_trt_ctx.h"
#include "ravel/cuda/buffer/private/ravel_cuda_buffer_impi.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/private/ravel_trt_typ_to_dtyp.h"
#include "ravel/tensorrt/private/ravel_trt_allocator.h"

using ravel::tensorrt::RavelTensorRTCtxImpl;
using ravel::tensorrt::RavelTensorRTCtx;



bool RavelTensorRTCtx::checkShapes(const std::string& name) const
{
    if (!this->checkCtx()){
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return false;
    }
    const auto& ctx = *this->impl->context;
    const auto dims = ctx.getTensorShape(name.c_str());
    const bool exists = dims.nbDims >= 0;
    if (!exists) this->logger->error("tensor not found: {}", name);
    return exists;

}

bool RavelTensorRTCtx::setInputShape(const std::string& name, const std::vector<int64_t>& shape) const
{
    if (!this->impl->context) {
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return false;
    }
    auto dims=nvinfer1::Dims();
    dims.nbDims=static_cast<int>(shape.size());
    for (int i=0;i<shape.size();i++){ dims.d[i]=static_cast<int>(shape[i]);}

    if (!this->impl->context->setInputShape(name.c_str(), dims)){
        this->impl->setLastError("setInputShape failed to set shape for input " + name);
        this->logger -> error("setInputShape failed to set shape for input {}", name);
        return false;
    }
    return  true;
}

bool RavelTensorRTCtx::autoOutputShape() const
{
    auto names = this->getTensorShapeNames();
    for (auto name : names) {

        const auto io = getTensorIOType(name);          // std::variant<RavelInput, RavelOutput, RavelIONone>
        auto ret = std::visit([this, &name]<typename T0>(const T0&) {
            using T = std::decay_t<T0>;
            if constexpr (std::is_same_v<T, data::RavelOutput>) {
                 if (!this->setOutputShapeForAllocator(name)) {
                     this->logger->error("autoOutputShape failed: {}", name);
                    return false;
                 }
            }
            return true;
        }, io);
        if (!ret) return false;
    }
    return true;
}

bool RavelTensorRTCtx::setOutputShape(const std::string& name) const {

    if (!this->checkCtx()){
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return false;
    }
    if (!this->checkShapes(name)){
        this->impl->setLastError("output not found in engine"+name);
        this->logger -> error("output {} not found in engine", name);
        return false;
    }
    auto shape = this->getTensorShape(name);
    auto dtype  = this->getTensorDataType(name);

    size_t total = data::length(dtype);
    for (auto s : shape) {
        if (s > 0) {
            total *= s;
        }
    }

    auto& ctx = *this->impl->context;
    const auto buffer_it = this->impl->buffers.find(name);
    void* addrs = nullptr;
    if (buffer_it == this->impl->buffers.end()){

        auto [it2, unused] = this->impl->buffers.try_emplace(name);
        it2->second.impl->setStream(this->impl->stream);
        addrs = it2->second.resize(total);
        if (!addrs){
            this->impl->setLastError("resize failed");
            this->logger -> error("resize failed");
            return false;
        }
        ctx.setTensorAddress(name.c_str(), addrs);
        return true;
    }

    addrs = buffer_it->second.resize(total);
    if (!addrs){
        this->impl->setLastError("resize failed");
        this->logger -> error("resize failed");
        return false;
    }

    ctx.setTensorAddress(name.c_str(), addrs);

    return  true;
}

bool RavelTensorRTCtx::setOutputShapeForAllocator(const std::string& name) const {

    if (!this->checkCtx() || !this->checkShapes(name)){
        this->impl->setLastError("output not found in engine"+name);
        this->logger -> error  ( "output {} not found in engine", name);
        return false;
  }
  const auto buffer_it = this->impl->buffers.find(name);
  if (buffer_it == this->impl->buffers.end()){
        this->impl->buffers.try_emplace(name);
  }
  return this->impl->context->setOutputAllocator(
      name.c_str(),
                 &this->impl->allocator
  );  ;
}

std::vector<int64_t> RavelTensorRTCtx::getTensorShape(const std::string& name) const
{
    if (!this->checkCtx()){
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return {};
    }
    const auto& ctx = *this->impl->context;
    const auto dims = ctx.getTensorShape(name.c_str());
    if (dims.nbDims < 0) {
        this->logger -> error("tensor {} not found in engine", name);
        return {};
    }
    std::vector shape(dims.d, dims.d + dims.nbDims);
    return shape;
}

std::vector<std::string> RavelTensorRTCtx::getTensorShapeNames() const
{
    if (!this->checkCtx()){
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return {};
    }
    const auto& engine = this->impl->context->getEngine();
    std::vector<std::string> names;
    auto nb = engine.getNbIOTensors();
    for (int i = 0; i < nb; ++i) {
        names.push_back(engine.getIOTensorName(i));
    }
    return names;
}

ravel::data::RavelDataType RavelTensorRTCtx::getTensorDataType(const std::string& name) const
{
    if (!this->checkCtx()){
        this->impl->setLastError("context is nullptr");
        this->logger -> error("context is nullptr");
        return data::RavelNone();
    }
    const auto& engine = this->impl->context->getEngine();
    const auto dtype = engine.getTensorDataType(name.c_str());
    return fromTrt(dtype);
}

ravel::data::RavelIO RavelTensorRTCtx::getTensorIOType(const std::string& name) const
{
    const auto& engine = this->impl->context->getEngine();
    const auto mode = engine.getTensorIOMode(name.c_str());
    return ioFromTrt(mode);
}

