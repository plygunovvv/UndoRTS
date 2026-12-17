#pragma once
#include <webgpu/webgpu.h>

namespace undorts::viewer::menu_background {
inline WGPUDevice device{};
inline WGPUTextureView photo{}, frost{};
inline bool attempted{};
inline float aspect{1.f};
inline void clear() {
    if (photo) wgpuTextureViewRelease(photo);
    if (frost) wgpuTextureViewRelease(frost);
    photo = frost = nullptr;
    device = nullptr;
    attempted = false;
}
}
