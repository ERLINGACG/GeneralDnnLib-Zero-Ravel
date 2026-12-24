//
// Created by HP on 2026/12/22.
//
#include "ravel/common/logger/ravel_logger.h"
#include "ravel/tensorrt/ravel_trt.h"

#include "ravel/common/unit/ravel_unit_memory_utils.h"
#include "ravel/cuda/buffer/ravel_cuda_buffer.h"

using  ravel::logger::log;
using ravel::tensorrt::RavelTensorRTEngine;
RavelTensorRTEngine engine;
std::unique_ptr<ravel::tensorrt::RavelTensorRTCtx> ctx;
auto load() {
    engine.setBudget(100);
    bool ret = engine.load("E:\\ZeroPlan\\C++\\Fast\\Fast-AI-Assistant\\env_work_path\\resources\\yolo\\best_Ark_Ui_fp32_4.engine");
    if (!ret){
        log().error("load model failed");
    }
}

auto cctx() {
    ctx = std::move(engine.createContext());
    if (!ctx){
        log().error("create context failed");
        return;
    }
}
auto getls(){
    auto names = ctx->getTensorShapeNames();
    for (auto& name : names) {
        auto shape = ctx->getTensorShape(name);
        auto dty    = ctx->getTensorDataType(name);
        auto ioType = ctx->getTensorIOType(name);
        std::string sstr = " [";
        for (auto& s : shape){
            sstr += std::to_string(s) + ", ";
        }
        sstr.pop_back();
        sstr.pop_back();
        sstr += "]";
        log().info("tensor name: {}, shape: {}, dtype: {}, ioType: {}", name, sstr, ravel::data::to_string(dty), ravel::data::to_string(ioType));
    }
}
auto run() {
    std::vector<std::byte> buf(1 * 3 * 640 * 640 * sizeof(float));

    if (!ctx->setInputShape("images", {1, 3, 640, 640})){
        log().error("setInputShape failed");
        return;
    }

    if (!ctx->autoOutputShape()){
        log().error("autoOutputShape failed");
        return;
    }

    if (!ctx->uploadInput("images", buf)){
        log().error("uploadInput failed");
        return;
    }
    if (!ctx->forward()) {
            log().error("forward failed");
            return;
    }
    log().info("forward success");
    std::vector<std::byte> output;
    if (!ctx->downloadAllOutputs()){
        log().error("downloadOutput failed");
        return;
    }
    log().info("downloadOutput success");
    auto* buffer = ctx->getTensorBuffer("output0");
    if (!buffer) {
        log().error("getTensorBuffer failed");
        return;
    }
    // ① 用 reinterpret_cast 把首地址当 float* 看
    const auto* floats = static_cast<const float*>(buffer->host());

    // ② 有多少个 float = 总字节数 / sizeof(float)
    size_t count = buffer->total() / sizeof(float);
    // ③ 真正使用：读出来
    std::vector result(floats, floats + count);

    for (size_t i = 0; i < 5; ++i){
        log().info("result: {}", result[i]);
    }
}
auto host_run() {

    load();
    cctx();
    getls();
    run();
    ctx.reset();
}
auto info_run() {
   load();
   log().info("device memory: {} mib", ravel::unit::memory::convert(
       engine.getDeviceMemory(),
       ravel::unit::memory::MemoryUnit::byte,
       ravel::unit::memory::MemoryUnit::mib
       )
    );
}

int main(int argc, char** argv) {
    // info_run();
    host_run();
    return 0;
}