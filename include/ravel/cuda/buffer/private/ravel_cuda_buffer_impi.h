//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_CUDA_BUFFER_IMPI_H
#define RAVEL_CUDA_BUFFER_IMPI_H
#include <vector>
#include <cuda_runtime.h>
namespace ravel::cuda {

    struct RavelCudaBufferImpl {

        void* gpu_address = nullptr;
        size_t gpu_capacity = 0;    // 字节数，增长式复用
        cudaStream_t stream = nullptr;
        std::vector<std::byte> cpu_host;

        auto setStream(cudaStream_t s) {this->stream = s;}
    };

}
#endif //RAVEL_CUDA_BUFFER_IMPI_H
