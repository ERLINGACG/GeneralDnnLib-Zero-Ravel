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


RavelTensorRTEngine& RavelTensorRTEngine::setBudget(const int64_t budget)
{
    config.budget = budget;
    return *this;
}
