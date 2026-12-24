//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_CTX_H
#define RAVEL_TRT_CTX_H
#include <memory>
#include <string>
#include <vector>
#include "ravel/common/ravel_export.h"
#include "ravel/common/logger/ravel_logger.h"
#include "ravel/cuda/buffer/ravel_cuda_buffer.h"
// #include "ravel/cuda/data/ravel_cuda_type.h"
#include "ravel/common/data/ravel_data_type.h"
namespace ravel::tensorrt {
    struct RavelTensorRTCtxImpl;
}

namespace ravel::tensorrt {

    struct RAVEL_API RavelTensorRTCtx {

        std::unique_ptr<RavelTensorRTCtxImpl> impl;
        logger::RavelLogger* logger;

        RavelTensorRTCtx ();
        ~RavelTensorRTCtx();
        RavelTensorRTCtx (RavelTensorRTCtx &&) noexcept;
        RavelTensorRTCtx &operator=(RavelTensorRTCtx &&) noexcept = delete;
        RavelTensorRTCtx& operator=(const RavelTensorRTCtx &) = delete;

        bool checkCtx   () const;
        bool checkShapes(const std::string& name) const;

        bool setInputShape             (const std::string& name, const std::vector<int64_t>& shape) const;
        bool autoOutputShape           () const;
        bool setOutputShape            (const std::string& name) const;
        bool setOutputShapeForAllocator(const std::string& name) const;

        bool setProfile                 (int32_t idx) const;

        std::vector<int64_t>     getTensorShape     (const std::string& name) const;
        std::vector<std::string> getTensorShapeNames() const;
        data::RavelDataType      getTensorDataType  (const std::string& name) const;
        data::RavelIO            getTensorIOType    (const std::string& name) const;
        cuda::RavelCudaBuffer*   getTensorBuffer    (const std::string& name) const;
        std::string&             getLastError       () const noexcept;
        int32_t                  getNbProfiles      () const noexcept;

        bool uploadInput             (const std::string& name, const std::vector<std::byte>& data) const;
        bool downloadOutput          (const std::string& name, std::vector<std::byte>& data) const;
        bool downloadOutput          (const std::string& name) const;
        bool downloadAllOutputs      () const;
        bool forward                 () const;

    };
}
#endif //RAVEL_TRT_CTX_H
