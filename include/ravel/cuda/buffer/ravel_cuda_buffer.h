//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_CUDA_BUFFER_IMPL_H
#define RAVEL_CUDA_BUFFER_IMPL_H
#include <memory>
#include <vector>

#include "ravel/common/ravel_export.h"
#include "ravel/common/logger/ravel_logger.h"

namespace ravel::cuda {

    struct RavelCudaBufferImpl;

}

namespace ravel::cuda {

    struct RAVEL_API RavelCudaBuffer {

        std::unique_ptr<RavelCudaBufferImpl> impl;
        logger::RavelLogger* logger;

        RavelCudaBuffer();
        ~RavelCudaBuffer();

        RavelCudaBuffer(RavelCudaBuffer&&) noexcept;
        RavelCudaBuffer& operator=(RavelCudaBuffer&&) noexcept;
        RavelCudaBuffer(const RavelCudaBuffer&) = delete;
        RavelCudaBuffer& operator=(const RavelCudaBuffer&) = delete;

        void*  host() const;
        size_t size() const;
        size_t total() const;

        std::vector<std::byte> bytes() const;

        void* upload  (const std::vector<std::byte>& cpu_host) const;
        void* resize  (size_t size) const;
        void  release ();
        bool  reset   (RavelCudaBuffer& buf) const;
        bool  download() const;

        const void* gpu_address() const;

    };

    void RAVEL_API getGpuMinfo();
}
#endif //RAVEL_CUDA_BUFFER_IMPL_H