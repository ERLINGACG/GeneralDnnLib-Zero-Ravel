//
// Created by HP on 2026/12/24.
//

#ifndef GENERALDNNLIB_ZERO_REVAL_RAVEL_TRT_ALLOCATOR_H
#define GENERALDNNLIB_ZERO_REVAL_RAVEL_TRT_ALLOCATOR_H
#include <cstdint>
#include <NvInferRuntime.h>
#include "ravel/cuda/buffer/ravel_cuda_buffer.h"
namespace  ravel::tensorrt {

    struct RavelOutputAllocator final : nvinfer1::IOutputAllocator {
        
        std::unordered_map<std::string, cuda::RavelCudaBuffer>* buffers;
        cudaStream_t s;

        // ① TRT 需要某输出张量的显存时调用你，从这返回
        void* reallocateOutputAsync(const char* tensorName,
                                    void* currentMemory,   // 上次给你的那块（没变可复用）
                                    uint64_t size,         // 需要的字节数（TRT 明确告诉你）
                                    uint64_t alignment,    // 要求的对齐
                                    cudaStream_t stream) override {

            auto it = buffers->find(tensorName);
            if (it == buffers->end()) return nullptr;

            auto& buf = it->second;
            // 1) 现有容量够 → 直接复用 TRT 还给我们的指针
            if (buf.total() >= size && currentMemory != nullptr)
                return currentMemory;

            // 2) 不够 → 让 RavelCudaBuffer 扩容（内部先 free 再 cudaMalloc）
            auto* p = buf.resize(size);
            return p;
        }


        void notifyShape(const char* tensorName, nvinfer1::Dims const& dims) noexcept override {}
    };

}
#endif //GENERALDNNLIB_ZERO_REVAL_RAVEL_TRT_ALLOCATOR_H