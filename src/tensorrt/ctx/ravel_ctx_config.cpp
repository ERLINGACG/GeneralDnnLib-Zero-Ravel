//
// Created by HP on 2026/12/24.
//

#include "ravel/tensorrt/ctx/ravel_trt_ctx.h"
#include "ravel/cuda/buffer/private/ravel_cuda_buffer_impi.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/private/ravel_trt_typ_to_dtyp.h"
using ravel::tensorrt::RavelTensorRTCtxImpl;
using ravel::tensorrt::RavelTensorRTCtx;


bool RavelTensorRTCtx::setProfile(int32_t idx) const
{
    if (!impl->context) {
        impl->setLastError("context is nullptr");
        logger->error("context is nullptr");
        return false;
    }

    // TRT 唯一切档 API：档位 + 复用你的执行流
    if (!impl->context->setOptimizationProfileAsync(idx, impl->stream)) {
        impl->setLastError("setOptimizationProfileAsync failed, profile=" + std::to_string(idx));
        logger->error("setOptimizationProfileAsync failed, profile={}", idx);
        return false;
    }
    return true;
}
