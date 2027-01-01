#include <aurora/gfx.hpp>

#include "../webgpu/gpu.hpp"

#if defined(_WIN32) && defined(WEBGPU_DAWN)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <dawn/native/D3D12Backend.h>
#endif

namespace aurora::gfx {

NativeDevice native_device() noexcept {
#if defined(_WIN32) && defined(WEBGPU_DAWN)
  if (webgpu::g_backendType == wgpu::BackendType::D3D12 && webgpu::g_device) {
    // Dawn holds references to both for as long as the device lives.
    return {
        .d3d12Device = dawn::native::d3d12::GetD3D12Device(webgpu::g_device.Get()).Get(),
        .d3d12Queue = dawn::native::d3d12::GetD3D12CommandQueue(webgpu::g_device.Get()).Get(),
    };
  }
#endif
  return {};
}

} // namespace aurora::gfx
