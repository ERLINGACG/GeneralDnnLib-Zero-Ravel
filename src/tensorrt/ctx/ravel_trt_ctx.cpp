//
// Created by HP on 2026/12/22.
//
#include "ravel/tensorrt/ctx/ravel_trt_ctx.h"
#include "ravel/cuda/buffer/private/ravel_cuda_buffer_impi.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/ravel_trt.h"

using ravel::tensorrt::RavelTensorRTCtxImpl;
using ravel::tensorrt::RavelTensorRTCtx;
using ravel::cuda::RavelCudaBufferImpl;
RavelTensorRTCtx::RavelTensorRTCtx(){
    this->logger = &ravel_trt_logger();
    this->impl = std::make_unique<RavelTensorRTCtxImpl>();

}
RavelTensorRTCtx::~RavelTensorRTCtx() = default;
RavelTensorRTCtx::RavelTensorRTCtx(RavelTensorRTCtx&&) noexcept = default;

bool RavelTensorRTCtx::checkCtx() const {
    return this->impl->context != nullptr;
}

bool RavelTensorRTCtx::forward() const {

    if (!this->checkCtx()){
        return false;
    }
    if (!impl->context->enqueueV3(impl->stream)) {
        this->impl->setLastError("enqueueV3 failed");
        this->logger->error("enqueueV3 failed");
        return false;
    }
    // ③ 等 GPU 干完（在 stream 里）
    if (cudaStreamSynchronize(impl->stream) != cudaSuccess) {
        this->impl->setLastError("cudaStreamSynchronize failed");
        this->logger->error("cudaStreamSynchronize failed");
        return false;
    }
    return true;
}
