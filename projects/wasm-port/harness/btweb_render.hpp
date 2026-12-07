// Port-side factory for the opt-in bt renderer.
#pragma once

#include <cstdint>
#include <memory>

#include "ultramodern/ultramodern.hpp"

namespace btweb {

std::unique_ptr<ultramodern::renderer::RendererContext> create_bt_renderer_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle);
bool bt_renderer_backend_ready();
void bt_renderer_frame_stats(uint64_t& tasks, uint64_t& tris, uint64_t& errors);

} // namespace btweb
