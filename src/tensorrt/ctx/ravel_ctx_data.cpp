//
// Created by HP on 2026/12/23.
//
#include <ranges>

#include "ravel/tensorrt/ctx/ravel_trt_ctx.h"
#include "ravel/cuda/buffer/private/ravel_cuda_buffer_impi.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/private/ravel_trt_typ_to_dtyp.h"
using ravel::tensorrt::RavelTensorRTCtxImpl;
using ravel::tensorrt::RavelTensorRTCtx;

bool RavelTensorRTCtx::uploadInput(const std::string& name, const std::vector<std::byte>& data) const
{

    if (!checkShapes(name)){
        logger->error("unknown tensor: {}", name);
        return false;
    }

    const auto it = this->impl->buffers.find(name);
    if (it == this->impl->buffers.end()){

        auto [it2, unused] = this->impl->buffers.try_emplace(name);
        it2->second.impl->setStream(impl->stream);

        if (!this->impl->context-> setInputTensorAddress(name.c_str(), it2->second.upload(data))){
            this->logger -> error("setInputTensorAddress failed");
            return false;
        }
        return true; // 切勿注释 ，否则会导致0xC0000005 错误，提示未初始化的内存
    }
    // ③ 上传数据到 GPU 内存
    if (!this->impl->context->setInputTensorAddress(name.c_str(),  it->second.upload(data))){
        this->logger -> error("setInputTensorAddress failed");
        return false;
    }

    return true;

}

bool RavelTensorRTCtx::downloadOutput(const std::string& name, std::vector<std::byte>& data) const
{
    if (!downloadOutput(name)){
        return false;
    }
    const auto& buf = *getTensorBuffer(name);
    if (buf.size() == 0 || buf.host() == nullptr) {
        logger->error("output {} has no data", name);
        return false;
    }
    auto* begin = static_cast<const std::byte*>(buf.host());
    data.assign(begin, begin + buf.size());
    return true;
}

bool RavelTensorRTCtx::downloadOutput(const std::string& name) const
{
    const auto it = this->impl->buffers.find(name);
    if (it == this->impl->buffers.end()){
        logger->error("unknown tensor: {}", name);
        return false;
    }
    const auto& buf = it->second;
    if (!buf.download()){
        return false;
    }
    if (buf.size() == 0 || buf.host() == nullptr) {
        logger->error("output {} has no data", name);
        return false;
    }
    return true;

}

bool RavelTensorRTCtx::downloadAllOutputs() const
{
    for (const auto& name : this->impl->buffers | std::views::keys){

        const auto ret = std::visit([this, &name]<typename T0>(const T0&) {

                    using T = std::decay_t<T0>;
                    if constexpr (std::is_same_v<T, data::RavelOutput>) {
                         if (!this->downloadOutput(name)) {
                             this->logger->error("autoOutputShape failed: {}", name);
                            return false;
                         }
                    }
                    return true;

            }, this->getTensorIOType(name)
        );
        if (!ret) return false;
    }
    return true;
}

ravel::cuda::RavelCudaBuffer* RavelTensorRTCtx::getTensorBuffer(const std::string& name) const
{
    if (!this->checkCtx()){
        this->logger -> error("context is nullptr");
        return nullptr;
    }
    const auto it = this->impl->buffers.find(name);
    if (it == this->impl->buffers.end()){
        logger->error("unknown tensor: {}", name);
        return nullptr;
    }
    return &it->second;
}

const std::string& RavelTensorRTCtx::getLastError() const noexcept{
    return impl->last_error;
}

int32_t RavelTensorRTCtx::getNbProfiles() const noexcept{
    if (!this->checkCtx()) {
        return -1;
    }
    return impl->context->getEngine().getNbOptimizationProfiles();
}
