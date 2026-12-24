//
// Created by HP on 2026/12/24.
//

#ifndef RAVEL_TRT_RUNTIME_H
#define RAVEL_TRT_RUNTIME_H
#include <cstdint>
#include "ravel/common/ravel_export.h"
namespace ravel::tensorrt {

  RAVEL_C_API void setMaxThreads(int32_t max_threads);   // 最大线程数
  RAVEL_C_API void setTemporaryDirectory(const char*);   // IRuntime::setTemporaryDirectory
  RAVEL_C_API void setEngineHostCodeAllowed(bool);      // 安全开关
  RAVEL_C_API void setDLACore(int32_t);                // DLA（全局）核心数

}
#endif //RAVEL_TRT_RUNTIME_H
