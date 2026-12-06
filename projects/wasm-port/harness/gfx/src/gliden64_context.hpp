/* GLideN64 behind N64ModernRuntime's RendererContext interface (WebGL2).
 *
 * The runtime hands display lists and screen updates to a RendererContext.
 * This adapter forwards them to the GLideN64 plugin API that libgliden64.a
 * exports (gln64InitiateGFX / gln64RomOpen / gln64ProcessDList /
 * gln64UpdateScreen / gln64RomClosed).
 */
#ifndef GLIDEN64_CONTEXT_HPP
#define GLIDEN64_CONTEXT_HPP

#include <cstdint>
#include <memory>

#include "ultramodern/renderer_context.hpp"

namespace gliden64 {

class GLideN64Context final : public ultramodern::renderer::RendererContext {
public:
    GLideN64Context(uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode);
    ~GLideN64Context() override;

    bool valid() override;
    bool update_config(const ultramodern::renderer::GraphicsConfig& old_config,
                       const ultramodern::renderer::GraphicsConfig& new_config) override;

    void enable_instant_present() override;
    void send_dl(const OSTask* task) override;
    void send_dummy_workload(uint32_t fb_address) override;
    void update_screen() override;
    void shutdown() override;
    uint32_t get_display_framerate() const override;
    float get_resolution_scale() const override;

private:
    void _write_task_header(const OSTask* task);

    uint8_t* m_rdram = nullptr;
    bool m_valid = false;
    bool m_rom_open = false;

    /* Sizes handed to GLideN64 through GFX_INFO. */
    unsigned int m_rdram_size = 0x00800000u;

    /* Memory and registers GLideN64 owns; the runtime has no equivalents. */
    unsigned char m_dmem[0x1000];
    unsigned char m_imem[0x1000];
    unsigned char m_header[0x40];

    /* The plugin registers point at these, so they must outlive the plugin. */
    ultramodern::renderer::ViRegs m_vi = {};
    unsigned int m_mi_intr = 0;
    unsigned int m_dpc[8] = {};
    unsigned int m_sp_status = 0;
};

} // namespace gliden64

/* Registers the adapter with the runtime. */
void set_renderer_callbacks();

/* true (the default): the context is created with
 * EMSCRIPTEN_WEBGL_CONTEXT_PROXY_ALWAYS from whatever thread constructs it, so
 * every GL call is proxied to the browser main thread.  false: the context is
 * created directly on the calling thread's canvas; the caller must then make
 * every RendererContext call on that thread (the browser main thread). */
void gliden64_set_proxy_context(bool proxy);

/* Diagnostics, read after update_screen() returned (on any thread):
 * [0] proxied frames committed to the canvas, [1] GL errors seen, [2] last GL
 * error, [3] hash of the default framebuffer at the last probe (every 30th
 * screen update), [4] hash changes, [5] non-black share of the probed frame in
 * 1/1000, [6] probes; [8..15] GLideN64 renderBuffer counters: calls, cleared
 * black, no buffer at the VI origin, buffer removed (bad source size), drawn
 * and swapped, last VI origin drawn, its buffer width, height. */
void gliden64_get_frame_stats(uint32_t out[16]);

/* The runtime's create_render_context callback, for a host that fills in
 * ultramodern::renderer::callbacks_t itself. */
std::unique_ptr<ultramodern::renderer::RendererContext> gliden64_create_render_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode);

#endif // GLIDEN64_CONTEXT_HPP
