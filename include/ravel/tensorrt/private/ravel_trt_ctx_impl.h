//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_CTX_IMPL_H
#define RAVEL_TRT_CTX_IMPL_H
#include <driver_types.h>
#include <memory>
#include <NvInferRuntime.h>
#include <unordered_map>

#include "ravel_trt_allocator.h"
#include "ravel/common/logger/ravel_logger.h"
#include "ravel/cuda/buffer/ravel_cuda_buffer.h"

namespace ravel::tensorrt {

    struct RavelTensorRTCtxImpl {

        std::unique_ptr<nvinfer1::IExecutionContext> context;
        std::unordered_map<std::string, cuda::RavelCudaBuffer> buffers;
        RavelOutputAllocator allocator;
        cudaStream_t stream;
        logger::RavelLogger* logger;
        std::string last_error;

        RavelTensorRTCtxImpl();
        ~RavelTensorRTCtxImpl();

        void setLastError(const std::string& error) noexcept;
        std::string getLastError() const noexcept;

    };
}

#endif //RAVEL_TRT_CTX_IMPL_H
