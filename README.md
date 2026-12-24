# GeneralDnnLib-Zero-Ravel

[![License](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)

通用深度学习库 *Ravel* 版本。

`Zero` 是原作者年轻时从零起步的库；`Ravel`（拆线、重新编织）是在当下水平下，以现代 C++（C++23 / RAII / 分层配置）重织的成熟版本。当前聚焦 **TensorRT 推理** 后端，目标逐步扩展。

## 特性

- **三层配置面**，完全对齐 TensorRT 10.12 的 API 边界：
  - `runtime`（全局单例）：线程数、临时目录、engine host code、DLA core，提供 `extern "C"` 稳定 C API 入口
  - `engine`（引擎级）：加载序列化引擎、权重流式化预算、tensor 元信息查询，可创建 context
  - `ctx`（上下文级）：动态 shape 设置、显存 buffer 池、同步/异步执行、结果回收，可切换 optimization profile
- **RAII 生命周期**：`unique_ptr` 持有 TRT 对象、`cudaStream_t`、buffer 池，杜绝旧版裸指针泄漏
- **统一错误链**：每个接口返回 `bool` + `getLastError()`，配合异步日志 `RavelLogger`（info/warn/error/debug 分级）
- **类型安全**：TRT 类型与库内 `std::variant` 类型系统互转（`RavelDataType` / `RavelIO`）
- **可裁剪构建**：CUDA buffer 层与 TRT 层分离，支持 monolithic（object 库合一）与共享库两种链接方式
- **一键构建安装**：`bash/install_trt.ps1` + `ravel.config.json` 配置驱动

## 目录结构

```
include/ravel/
├── common/                 # 基础组件（无 CUDA 依赖）
│   ├── data/               #   RavelDataType / RavelIO 类型系统
│   ├── logger/             #   异步分级日志
│   ├── unit/               #   内存单位换算等工具
│   └── ravel_export.h      #   RAVEL_API / RAVEL_C_API 导出宏
├── cuda/
│   └── buffer/             # CUDA 显存 buffer 池
└── tensorrt/
    ├── runtime/            # 全局 runtime C API（RAVEL_C_API）
    ├── engine/             # RavelTensorRTEngine + EngineConfig
    ├── ctx/                # RavelTensorRTCtx（shape/buffer/执行）
    ├── private/            # pimpl 实现结构（对用户隐藏）
    └── ravel_trt.h         # 统一入口头文件

src/
├── cuda/                   # CUDA buffer 实现
└── tensorrt/               # engine/ctx/runtime/export/private/test
bash/
├── install_trt.ps1         # configure -> build -> install 一键脚本
└── ravel.config.json       # 依赖路径与构建选项配置
```

## 依赖与环境

| 依赖 | 版本 | 说明 |
|---|---|---|
| CMake | >= 4.0 | 顶层 `cmake_minimum_required(VERSION 4.0)` |
| 编译器 | MSVC (VS2022) | `/std:c++latest`、`/utf-8`、`/arch:AVX2`、`/fp:fast`、`/openmp`、LTCG |
| CUDA | 12.x | 默认架构 `sm_86`（Ampere，如 RTX 3050 Ti），可按机器改 |
| TensorRT | 10.12 | `NvInferRuntime.h` 中的 `IExecutionContext` 等接口 |

> 依赖路径不写死在 CMake，由 `-DTRT_INCLUDE_DIRS` / `-DTRT_LIB_DIRS` / `-DCUDA_INCLUDE_DIRS` / `-DCUDA_LIB_DIRS` 传入（脚本通过 `ravel.config.json` 提供）。

## 构建与安装

### 一键脚本（推荐，Windows）

编辑 `bash/ravel.config.json` 中的本机依赖路径，然后：

```powershell
powershell -File bash\install_trt.ps1
```

配置优先级：**CLI 参数 > JSON 配置 > 内置默认**。脚本会依次执行 configure（VS2022 generator）→ build（默认 Release）→ install（默认安装到仓库根 `install/`）。

常用参数：

```powershell
powershell -File bash\install_trt.ps1 -Config Debug -Prefix E:\MyInstall -DelayLoad
```

### 手动 CMake

```powershell
cmake -S . -B cmake-build -G "Visual Studio 17 2022" ^
      -DTRT_INCLUDE_DIRS=E:\Clib\TensorRT-10.12.0.36\include ^
      -DTRT_LIB_DIRS=E:\Clib\TensorRT-10.12.0.36\lib ^
      -DCUDA_INCLUDE_DIRS=E:\CUDA\include ^
      -DCUDA_LIB_DIRS=E:\CUDA\lib\x64 ^
      -DRAVEL_CUDA_MONOLITHIC=ON ^
      -DBUILD_TO_TRT=ON
cmake --build cmake-build --config Release
cmake --install cmake-build --config Release
```

### 构建选项

| 选项 | 默认 | 含义 |
|---|---|---|
| `BUILD_TO_TRT` | ON | 构建 TRT 核心 `gdlz_ravel_trt` |
| `ENABLE_CUDA` | ON | 启用 CUDA 子工程 |
| `RAVEL_CUDA_MONOLITHIC` | ON | CUDA 源作为 object 库链接进 TRT（关闭则编成独立 `gdlz_ravel_cuda` DLL） |
| `BUILD_TO_TEST` | OFF | 构建测试程序 `test_ravel_trt`（需要 `BUILD_TO_TRT`） |
| `DELAY_LOAD_LIB` | OFF (WIN32) | TRT/CUDA DLL 延迟加载（/DELAYLOAD） |

### 测试

```powershell
cmake -S . -B cmake-build ^ ... -DBUILD_TO_TEST=ON -DBUILD_TO_TRT=ON
cmake --build cmake-build --config Release --target test_ravel_trt
cmake-build\Release\test_ravel_trt.exe
```

## 快速开始

```cpp
#include "ravel/tensorrt/ravel_trt.h"
using ravel::logger::log;

int main() {
    ravel::tensorrt::RavelTensorRTEngine engine;

    // 1) 加载序列化引擎（可选：设置权重流式化预算）
    engine.setBudget(100);
    if (!engine.load("models/best.engine")) {
        log().error("load failed: {}", engine.getLastError());
        return -1;
    }

    // 2) 查询 tensor 元信息
    for (auto& name : engine.getTensorShapeNames()) {
        log().info("tensor {}: shape={}, dtype={}, io={}",
            name,
            ravel::data::to_string(engine.getTensorShape(name)),
            ravel::data::to_string(engine.getTensorDataType(name)),
            ravel::data::to_string(engine.getTensorIOType(name)));
    }

    // 3) 创建执行上下文
    auto ctx = engine.createContext();
    if (!ctx) return -1;

    // 4) 设置输入 shape 并自动推导输出
    if (!ctx->setInputShape("images", {1, 3, 640, 640})) return -1;
    if (!ctx->autoOutputShape()) return -1;

    // 5) 上传输入 -> 推理 -> 回收输出
    std::vector<std::byte> input(1 * 3 * 640 * 640 * sizeof(float));
    if (!ctx->uploadInput("images", input)) return -1;
    if (!ctx->forward()) return -1;
    if (!ctx->downloadAllOutputs()) return -1;

    // 6) 直接读取 GPU 结果 buffer
    auto* buffer = ctx->getTensorBuffer("output0");
    const auto* floats = static_cast<const float*>(buffer->host());
    // ... 处理 floats
}
```

## 三层 API 概览

### runtime（全局，需在 engine 反序列化之前调用）

```cpp
#include "ravel/tensorrt/runtime/ravel_trt_runtime.h"
ravel::tensorrt::setMaxThreads(8);              // IRuntime::setMaxThreads
ravel::tensorrt::setTemporaryDirectory(dir);    // 权重流式化临时目录
ravel::tensorrt::setEngineHostCodeAllowed(true);// 允许 host code
ravel::tensorrt::setDLACore(0);                 // DLA 核心（仅 Jetson/车载平台）
```

### engine（引擎级）

```cpp
engine.setBudget(200);                        // 权重流式化预算（需构建期 kWEIGHT_STREAMING）
engine.load("model.engine");                  // 反序列化
engine.getTensorShapeNames();                 // 枚举 IO tensor
engine.getTensorShape("images");
engine.getTensorDataType("images");
engine.getTensorIOType("images");
engine.getDeviceMemory();                     // 引擎占用显存
engine.createContext();                       // 派生执行上下文
```

### ctx（上下文级，执行配置的大头）

```cpp
ctx.setInputShape("images", {1, 3, 640, 640});// 设置动态 shape（静态引擎固定即可）
ctx.autoOutputShape();                        // 自动推导输出 shape
ctx.setOutputShape("output0");                // 或手动指定
ctx.setProfile(0);                            // 切换 optimization profile（0 起步）
ctx.getNbProfiles();                          // 引擎共有几档
ctx.uploadInput("images", data);              // H2D
ctx.forward();                                // enqueueV3 + stream 同步
ctx.downloadOutput("output0", dst);           // D2H
ctx.getTensorBuffer("output0");               // 直接访问 GPU buffer
```

## 设计约定

- **pimpl 模式**：所有 TRT 对象藏在 `private/` 下 `*_impl.h` 结构里，对外头文件不暴露 `NvInfer*` 类型（唯一例外：C API 兼容层）。
- **命名空间**：统一 `ravel::`。`common` 不依赖 CUDA/TRT，可独立复用。
- **错误处理**：方法返回 `bool` + `getLastError()`；日志用 `ravel::tensorrt::ravel_trt_logger()` 单例（或 `ravel::logger::log()` 便捷访问）。
- **导出宏**：C++ API 用 `RAVEL_API`，跨语言/运行时用 `extern "C"` 的 `RAVEL_C_API`，二者严格分层。
- **部署形态**：CUDA 与 TRT 层可合并为单 DLL（monolithic），减少消费方链接与 DLL 数量。

## Roadmap

- [x] M0: 项目骨架 + TRT 构建/安装管线
- [x] M1: 重构为 runtime/engine/ctx 三层 + C API 门面
- [ ] M2: LLM 会话层（KV cache、prefill/decode 双 profile、流式输出）
- [ ] M3: 多后端抽象（ONNX Runtime / llama.cpp 接入）

## License

本项目采用 **Apache License 2.0** 开源许可，详见 [LICENSE](LICENSE)。

第三方组件说明：本项目链接了 **NVIDIA TensorRT** 与 **NVIDIA CUDA**，
二者版权归 NVIDIA 所有，使用与分发需遵守 NVIDIA 各自的许可条款。

## 相关文档

- 设计背景与重构决策：`ai-chat/background.md`
- AI 协作约束：`ai-chat/project_rules.md`（修改源码前必须遵守）
- 实现想法记录：`ai-chat/impl_idea/`