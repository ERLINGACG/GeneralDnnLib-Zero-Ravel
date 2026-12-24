//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_H
#define RAVEL_TRT_H
#include "ravel/common/ravel_export.h"
#include "ravel/common/logger/ravel_logger.h"
#include "runtime/ravel_trt_runtime.h"
#include "engine/ravel_trt_engine.h"
#include "ctx/ravel_trt_ctx.h"
namespace ravel::tensorrt {

  RAVEL_API logger::RavelLogger&  ravel_trt_logger();
}

namespace ravel::tensorrt {

    using tensorrt::setMaxThreads;
    using tensorrt::setTemporaryDirectory;
    using tensorrt::setEngineHostCodeAllowed;
    using tensorrt::setDLACore;

    using tensorrt::RavelTensorRTEngine;
    using tensorrt::RavelTensorRTCtx;

}
#endif //RAVEL_TRT_H