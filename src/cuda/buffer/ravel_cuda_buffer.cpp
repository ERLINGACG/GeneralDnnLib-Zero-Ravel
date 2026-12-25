//
// Created by HP on 2026/12/22.
//
#include "ravel/cuda/buffer/ravel_cuda_buffer.h"
#include "ravel/cuda/buffer/private/ravel_cuda_buffer_impi.h"
using ravel::cuda::RavelCudaBufferImpl;
using ravel::cuda::RavelCudaBuffer;

RavelCudaBuffer::RavelCudaBuffer() {
    logger = &logger::log();
    this -> impl = std::make_unique<RavelCudaBufferImpl>();
}

RavelCudaBuffer::~RavelCudaBuffer() {
    release();
}
RavelCudaBuffer::RavelCudaBuffer(RavelCudaBuffer&&) noexcept = default;

RavelCudaBuffer& RavelCudaBuffer::operator=(RavelCudaBuffer&& other) noexcept {

    if (this != &other) {
        release();                        // 先释放自己的 GPU,堵住泄漏
        impl = std::move(other.impl);     // 再接管对方
    }
    return *this;
}

void* RavelCudaBuffer::host() const {
    return impl->cpu_host.data();
}

size_t RavelCudaBuffer::size() const {
    return impl->cpu_host.size();
}

size_t RavelCudaBuffer::total() const {
    return impl->gpu_capacity;
}

std::vector<std::byte> RavelCudaBuffer::bytes() const{
    return impl->cpu_host;
}

void* RavelCudaBuffer::upload(const std::vector<std::byte>& cpu_host) const {

    auto& impl = *this->impl;
    if (cpu_host.empty()) {
        logger -> error("cpu_host is empty");
        return nullptr;
    }
    auto need = cpu_host.size();

    if (resize(need) == nullptr) {
        return nullptr;
    }

    cudaError_t err = cudaMemcpyAsync(impl.gpu_address, cpu_host.data(), need,
                                         cudaMemcpyHostToDevice, impl.stream);
    if (err != cudaSuccess) {
        logger -> error("cudaMemcpyAsync failed");
        return nullptr;
    }
    impl.gpu_capacity = need;

    err = cudaStreamSynchronize(impl.stream);
    if (err != cudaSuccess) {
        logger -> error("cudaStreamSynchronize failed");
        cudaFree(impl.gpu_address);
        impl.gpu_address  = nullptr;
        impl.gpu_capacity = 0;
        return nullptr;
    }

    return impl.gpu_address;
}

void* RavelCudaBuffer::resize(const size_t size) const
{
    auto& impl = *this->impl;
    if (impl.gpu_capacity < size || impl.gpu_address == nullptr) {

        if (impl.gpu_address) {
            cudaFree(impl.gpu_address);       // 先释放旧的
            impl.gpu_address  = nullptr;
            impl.gpu_capacity = 0;
        }
        if (cudaMalloc(&impl.gpu_address, size) != cudaSuccess) {
            logger -> error("cudaMalloc failed {}", size);
            return nullptr;
        }
        impl.gpu_capacity = size;
    }

    return impl.gpu_address;
}

void RavelCudaBuffer::release() {

    if (impl == nullptr) {
        return;
    }
    if (impl->gpu_address) {
        cudaFree(impl->gpu_address);   // 同步/异步不关键，进程级规则保证有效
        impl->gpu_address  = nullptr;
        impl->gpu_capacity = 0;
    }
    impl->cpu_host.clear();
    impl->stream = nullptr;
}

bool RavelCudaBuffer::reset(RavelCudaBuffer& buf) const
{
    if (buf.impl->gpu_address == nullptr) {
        logger -> error("address is nullptr");
        return false;
    }
    if (buf.impl->gpu_capacity == 0) {
        logger -> error("size is 0");
        return false;
    }

    if (this == &buf) return true;                       // self-reset 防护

    if (this->impl->gpu_address != nullptr) {            // 释放自己的旧块
        const auto err = cudaFree(this->impl->gpu_address);
        if (err != cudaSuccess) {
            logger->error("cudaFree failed {}", static_cast<int>(err));
            return false;                                // 保留旧块,不接管
        }
    }
    // 转移所有权:this 接管,源被掏空
    this->impl->gpu_address  = buf.impl->gpu_address;
    this->impl->gpu_capacity = buf.impl->gpu_capacity;
    buf.impl->gpu_address    = nullptr;
    buf.impl->gpu_capacity   = 0;
    buf.impl->cpu_host.clear();
    return true;
}


bool RavelCudaBuffer::download() const
{
    auto& impl = *this->impl;
    if (impl.gpu_address == nullptr) {
        logger -> error("gpu_address is nullptr");
        return false;
    }
    impl.cpu_host.resize(impl.gpu_capacity);
    cudaError_t err = cudaMemcpyAsync(impl.cpu_host.data(), impl.gpu_address,
                                      impl.gpu_capacity,
                                      cudaMemcpyDeviceToHost, impl.stream);
    if (err != cudaSuccess) {

        logger -> error("cudaMemcpyAsync D2H failed {}",static_cast<int>(err));
        impl.cpu_host.clear();
        return false;
    }

    // 3. 同步
    err = cudaStreamSynchronize(impl.stream);
    if (err != cudaSuccess) {

        logger -> error("cudaStreamSynchronize failed {}",static_cast<int>(err));
        impl.cpu_host.clear();
        return false;
    }
    return true;
}

const void* RavelCudaBuffer::gpu_address() const {
    return impl->gpu_address;
}


void RAVEL_API ravel::cuda::getGpuMinfo()
{
    size_t after = 0, total = 0;
    cudaMemGetInfo(&after, &total);
    logger::log().info("after: {}, total: {}", after, total);
}