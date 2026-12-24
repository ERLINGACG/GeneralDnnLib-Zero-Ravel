//
// Created by HP on 2026/12/22.
//
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/ravel_trt.h"
using ravel::tensorrt::RavelTensorRTCtxImpl;

RavelTensorRTCtxImpl::RavelTensorRTCtxImpl() {
    logger = &ravel_trt_logger();
    if (cudaStreamCreate(&stream) != cudaSuccess) {
        logger -> error("cudaStreamCreate failed");
    }
    allocator.buffers = &buffers;
    allocator.s       = stream;
}
RavelTensorRTCtxImpl::~RavelTensorRTCtxImpl() {
    if (stream) cudaStreamDestroy(stream);
}

void RavelTensorRTCtxImpl::setLastError(const std::string& error) noexcept{
    last_error = error;
}

std::string RavelTensorRTCtxImpl::getLastError() const noexcept
{
    return last_error;
}
