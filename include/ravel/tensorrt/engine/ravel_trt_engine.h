//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_TRT_ENGINE_H
#define RAVEL_TRT_ENGINE_H
#include <memory>
#include "ravel/common/ravel_export.h"
#include "ravel/common/logger/ravel_logger.h"
#include "ravel/tensorrt/ctx/ravel_trt_ctx.h"
namespace ravel::tensorrt {
    struct RavelTensorRTEngineImpl;
}
namespace ravel::tensorrt {
    struct RavelTensorRTEngineConfig {

        int64_t budget           = 0;
    };
}
namespace ravel::tensorrt {

    class RAVEL_API RavelTensorRTEngine {

        std::unique_ptr<RavelTensorRTEngineImpl> impl;
        RavelTensorRTEngineConfig config{};
        logger::RavelLogger* logger;

    public:
        RavelTensorRTEngine();
        ~RavelTensorRTEngine();

        RavelTensorRTEngine(RavelTensorRTEngine &&) noexcept;
        RavelTensorRTEngine &operator=(RavelTensorRTEngine &&) noexcept = delete;
        RavelTensorRTEngine& operator=(const RavelTensorRTEngine &) = delete;

        RavelTensorRTEngine& setBudget      (int64_t budget);

        std::vector<int64_t>     getTensorShape     (const std::string& name) const;
        std::vector<std::string> getTensorShapeNames() const;
        data::RavelDataType      getTensorDataType  (const std::string& name) const;
        data::RavelIO            getTensorIOType    (const std::string& name) const;

        int64_t getDeviceMemory() const;

        bool load(const std::string& model_path);
        bool is_loaded() const noexcept;
        const std::string& getLastError() const noexcept;
        std::unique_ptr<RavelTensorRTCtx> createContext() const;
    };
}
#endif //RAVEL_TRT_ENGINE_H