//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_H
#define RAVEL_TRT_H
#include "ravel/common/ravel_export.h"
#include "ctx/ravel_trt_ctx.h"
#include "engine/ravel_trt_engine.h"
#include "ravel/common/logger/ravel_logger.h"

namespace ravel::tensorrt {

  RAVEL_API logger::RavelLogger&  ravel_trt_logger();
}

namespace ravel::tensorrt {
    using tensorrt::RavelTensorRTEngine;
    using tensorrt::RavelTensorRTCtx;

}
#endif //RAVEL_TRT_H