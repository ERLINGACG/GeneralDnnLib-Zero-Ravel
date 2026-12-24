//
// Created by HP on 2026/12/22.
//
#include "ravel/tensorrt/engine/ravel_trt_engine.h"
#include <memory>

#include "ravel/tensorrt/private/ravel_trt_engine_impl.h"
#include "ravel/tensorrt/private/ravel_trt_ctx_impl.h"
#include "ravel/tensorrt/private/ravel_trt_typ_to_dtyp.h"
#include "ravel/tensorrt/ravel_trt.h"
using ravel::tensorrt::RavelTensorRTEngine;
using ravel::tensorrt::RavelTensorRTEngineImpl;

RavelTensorRTEngine::RavelTensorRTEngine() {
    impl   = std::make_unique<RavelTensorRTEngineImpl>();
    logger  = &ravel_trt_logger();
}
RavelTensorRTEngine::~RavelTensorRTEngine() = default;
RavelTensorRTEngine::RavelTensorRTEngine (RavelTensorRTEngine&&) noexcept = default;




std::unique_ptr<ravel::tensorrt::RavelTensorRTCtx> RavelTensorRTEngine::createContext() const
{
    auto ctx_prt = std::make_unique<RavelTensorRTCtx>();
    ctx_prt->impl->context.reset(impl->engine->createExecutionContext());
    if (ctx_prt->impl->context == nullptr){
        ctx_prt->impl->last_error = "createExecutionContext failed";
        logger -> error("createExecutionContext failed");
        return nullptr;
    }
    return std::move(ctx_prt);
}
