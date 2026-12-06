/* GLideN64 behind N64ModernRuntime's RendererContext interface (WebGL2).
 *
 * The runtime owns RDRAM, the VI state and the display-list submission
 * points.  GLideN64 owns everything else and is driven through the mupen64plus
 * plugin entry points that libgliden64.a exports.
 *
 * Assumption (byte order): RDRAM and DMEM hold native 32-bit words, exactly
 * like the recomp runtime's MEM_W; bytes are reached with ^3.  GLideN64 reads
 * `*(u32*)&DMEM[0xFF0]`, so task fields are written as native uint32 values
 * and the runtime's rdram pointer is passed straight through, unswapped.
 */
#include "gliden64_context.hpp"

#include <cstdio>
#include <cstring>

#include <emscripten/html5.h>
#include <GLES3/gl3.h>
#include <vector>

#include "ultramodern/ultra64.h"
#include "m64p_plugin.h"

/* Exported by libgliden64.a (GLideN64/src/CommonPluginAPI.cpp and
 * MupenPlusPluginAPI.cpp). */
extern "C" {
unsigned int gln64InitiateGFX(GFX_INFO gfx_info);
int gln64RomOpen(void);
void gln64RomClosed(void);
void gln64ProcessDList(void);
void gln64UpdateScreen(void);

/* Resolves every GL entry point GLideN64 uses against the current context. */
void initGLFunctions(void);
}

/* MupenPlusPluginAPI.cpp declares it as `extern size_t rdram_size` (C++
 * linkage is the same: the mangled name is absent because the variable has
 * external C-compatible linkage in both cases; see emnm: plain `rdram_size`).
 * It is defined by the platform shim, so only set it here. */
extern size_t rdram_size;

namespace {

constexpr unsigned int kDmemOffsetType = 0x0FC0;
constexpr unsigned int kDmemOffsetFlags = 0x0FC4;
constexpr unsigned int kDmemOffsetUcodeBoot = 0x0FC8;
constexpr unsigned int kDmemOffsetUcodeBootSize = 0x0FCC;
constexpr unsigned int kDmemOffsetUcode = 0x0FD0;
constexpr unsigned int kDmemOffsetUcodeSize = 0x0FD4;
constexpr unsigned int kDmemOffsetUcodeData = 0x0FD8;
constexpr unsigned int kDmemOffsetUcodeDataSize = 0x0FDC;
constexpr unsigned int kDmemOffsetDramStack = 0x0FE0;
constexpr unsigned int kDmemOffsetDramStackSize = 0x0FE4;
constexpr unsigned int kDmemOffsetOutputBuff = 0x0FE8;
constexpr unsigned int kDmemOffsetOutputBuffSize = 0x0FEC;
constexpr unsigned int kDmemOffsetData = 0x0FF0;
constexpr unsigned int kDmemOffsetDataSize = 0x0FF4;
constexpr unsigned int kDmemOffsetYieldData = 0x0FF8;
constexpr unsigned int kDmemOffsetYieldDataSize = 0x0FFC;

/* Physical address of an N64 pointer, as mupen64plus's _VirtualToPhysicalTask
 * leaves it in DMEM (GLideN64 indexes RDRAM without masking data_ptr). */
inline uint32_t physical(int32_t address) {
    return static_cast<uint32_t>(address) & 0x1FFFFFFFu;
}

inline void store_word(unsigned char* base, unsigned int offset, uint32_t value) {
    std::memcpy(base + offset, &value, sizeof(value));
}

void no_interrupts() {
}

bool g_proxy_context = true;

/* Diagnostics for the page (gliden64_get_frame_stats). */
enum FrameStat { kCommits, kGlErrors, kLastGlError, kHash, kHashChanges, kNonBlack, kProbes, kFrameStatCount };
uint32_t g_frame_stats[kFrameStatCount] = {};
uint32_t g_screen_updates = 0;

/* Every 30th screen update: drain GL errors, read the default framebuffer
 * (what the canvas will show) and hash it, so the page can tell "nothing is
 * drawn" from "drawn but not shown". */
void probe_frame() {
    for (int i = 0; i < 16; ++i) {
        const GLenum err = glGetError();
        if (err == GL_NO_ERROR)
            break;
        g_frame_stats[kGlErrors]++;
        g_frame_stats[kLastGlError] = err;
    }
    GLint read_fb = 0;
    GLint pack_buffer = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read_fb);
    glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pack_buffer);
    if (pack_buffer != 0)
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    constexpr int kW = 640, kH = 480;
    static std::vector<uint8_t> pixels(kW * kH * 4);
    glReadPixels(0, 0, kW, kH, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glBindFramebuffer(GL_READ_FRAMEBUFFER, read_fb);
    if (pack_buffer != 0)
        glBindBuffer(GL_PIXEL_PACK_BUFFER, pack_buffer);
    uint32_t hash = 2166136261u;
    uint32_t non_black = 0, samples = 0;
    for (size_t p = 0; p < pixels.size(); p += 4 * 7) {
        const uint32_t rgb = pixels[p] | (pixels[p + 1] << 8) | (pixels[p + 2] << 16);
        hash = (hash ^ rgb) * 16777619u;
        non_black += rgb != 0;
        samples++;
    }
    if (hash != g_frame_stats[kHash])
        g_frame_stats[kHashChanges]++;
    g_frame_stats[kHash] = hash;
    g_frame_stats[kNonBlack] = samples ? (non_black * 1000u) / samples : 0;
    g_frame_stats[kProbes]++;
}

} // namespace

extern "C" unsigned int bt_gln64_counters[8];

void gliden64_get_frame_stats(uint32_t out[16]) {
    for (int i = 0; i < 8; ++i)
        out[i] = i < kFrameStatCount ? g_frame_stats[i] : 0;
    for (int i = 0; i < 8; ++i)
        out[8 + i] = bt_gln64_counters[i];
}

namespace gliden64 {

GLideN64Context::GLideN64Context(uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
    m_rdram = rdram;

    chosen_api = ultramodern::renderer::GraphicsApi::OpenGLES;
    setup_result = ultramodern::renderer::SetupResult::Success;

    std::memset(m_dmem, 0, sizeof(m_dmem));
    std::memset(m_imem, 0, sizeof(m_imem));
    std::memset(m_header, 0, sizeof(m_header));

    /* GLideN64 reads the ROM name as HEADER[(32 + i) ^ 3], which is a
     * big-endian 32-bit word read of the little-endian buffer, so store each
     * group of four name characters reversed. */
    static const char kName[] = "BANJO TOOIE";
    for (unsigned int i = 0; i < 20; ++i) {
        const char c = (i < sizeof(kName) - 1) ? kName[i] : ' ';
        m_header[0x20 + ((i & ~3u) + (3u - (i & 3u)))] = static_cast<unsigned char>(c);
    }

    /* WebGL2 context on the runtime's canvas, then make it current. */
    EmscriptenWebGLContextAttributes attributes;
    emscripten_webgl_init_context_attributes(&attributes);
    attributes.majorVersion = 2;
    attributes.minorVersion = 0;
    attributes.alpha = 0; /* The game's framebuffer is opaque. */
    attributes.depth = 1;
    attributes.stencil = 0;
    attributes.antialias = 0;
    attributes.enableExtensionsByDefault = 1;
    /* The runtime creates the renderer on its own gfx pthread, which does not
     * own the page's canvas.  Proxy the context to the main browser thread
     * (needs -sOFFSCREEN_FRAMEBUFFER=1): every GL call is forwarded there and
     * the result is drawn through an offscreen back buffer. */
    if (g_proxy_context) {
        attributes.proxyContextToMainThread = EMSCRIPTEN_WEBGL_CONTEXT_PROXY_ALWAYS;
        attributes.renderViaOffscreenBackBuffer = 1;
    }
    else {
        /* Created and used on the browser main thread (see
         * gliden64_set_proxy_context): a plain WebGL2 context on the canvas,
         * presented when the main thread returns to its event loop. */
        attributes.proxyContextToMainThread = EMSCRIPTEN_WEBGL_CONTEXT_PROXY_DISALLOW;
        attributes.renderViaOffscreenBackBuffer = 0;
    }

    const char* target = window_handle.canvas_selector != nullptr ? window_handle.canvas_selector : "#canvas";
    const EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context = emscripten_webgl_create_context(target, &attributes);
    if (context <= 0) {
        printf("[renderer] emscripten_webgl_create_context(%s, %s) failed: %d\n", target,
            g_proxy_context ? "proxied" : "main thread", (int)context);
        setup_result = ultramodern::renderer::SetupResult::GraphicsDeviceNotFound;
        return;
    }
    if (emscripten_webgl_make_context_current(context) != EMSCRIPTEN_RESULT_SUCCESS) {
        printf("[renderer] emscripten_webgl_make_context_current failed\n");
        setup_result = ultramodern::renderer::SetupResult::GraphicsDeviceNotFound;
        return;
    }

    initGLFunctions();

    /* The runtime reports 8 MB of RDRAM; GLideN64 wants the last valid
     * address, which gln64RomOpen computes as rdram_size - 1. */
    rdram_size = 0x00800000;

    ultramodern::renderer::ViRegs* const vi_regs = ultramodern::renderer::get_vi_regs();
    m_vi = *vi_regs;

    GFX_INFO gfx_info;
    std::memset(&gfx_info, 0, sizeof(gfx_info));
    gfx_info.HEADER = m_header;
    gfx_info.RDRAM = m_rdram;
    gfx_info.DMEM = m_dmem;
    gfx_info.IMEM = m_imem;

    gfx_info.MI_INTR_REG = &m_mi_intr;
    gfx_info.DPC_START_REG = &m_dpc[0];
    gfx_info.DPC_END_REG = &m_dpc[1];
    gfx_info.DPC_CURRENT_REG = &m_dpc[2];
    gfx_info.DPC_STATUS_REG = &m_dpc[3];
    gfx_info.DPC_CLOCK_REG = &m_dpc[4];
    gfx_info.DPC_BUFBUSY_REG = &m_dpc[5];
    gfx_info.DPC_PIPEBUSY_REG = &m_dpc[6];
    gfx_info.DPC_TMEM_REG = &m_dpc[7];

    gfx_info.VI_STATUS_REG = &m_vi.VI_STATUS_REG;
    gfx_info.VI_ORIGIN_REG = &m_vi.VI_ORIGIN_REG;
    gfx_info.VI_WIDTH_REG = &m_vi.VI_WIDTH_REG;
    gfx_info.VI_INTR_REG = &m_vi.VI_INTR_REG;
    gfx_info.VI_V_CURRENT_LINE_REG = &m_vi.VI_V_CURRENT_LINE_REG;
    gfx_info.VI_TIMING_REG = &m_vi.VI_TIMING_REG;
    gfx_info.VI_V_SYNC_REG = &m_vi.VI_V_SYNC_REG;
    gfx_info.VI_H_SYNC_REG = &m_vi.VI_H_SYNC_REG;
    gfx_info.VI_LEAP_REG = &m_vi.VI_LEAP_REG;
    gfx_info.VI_H_START_REG = &m_vi.VI_H_START_REG;
    gfx_info.VI_V_START_REG = &m_vi.VI_V_START_REG;
    gfx_info.VI_V_BURST_REG = &m_vi.VI_V_BURST_REG;
    gfx_info.VI_X_SCALE_REG = &m_vi.VI_X_SCALE_REG;
    gfx_info.VI_Y_SCALE_REG = &m_vi.VI_Y_SCALE_REG;

    gfx_info.CheckInterrupts = &no_interrupts;
    gfx_info.version = 2;
    gfx_info.SP_STATUS_REG = &m_sp_status;
    gfx_info.RDRAM_SIZE = &m_rdram_size;

    (void)developer_mode;

    gln64InitiateGFX(gfx_info);
    m_rom_open = gln64RomOpen() != 0;
    printf("[renderer] GLideN64 RomOpen %s (%s context)\n", m_rom_open ? "ok" : "FAILED",
        g_proxy_context ? "proxied" : "main-thread");
    m_valid = m_rom_open;
    if (!m_valid)
        setup_result = ultramodern::renderer::SetupResult::GraphicsDeviceNotFound;
}

GLideN64Context::~GLideN64Context() {
    shutdown();
}

void GLideN64Context::_write_task_header(const OSTask* task) {
    /* GLideN64's HLE reads the ucode and its data straight from RDRAM
     * (GBIInfo::loadMicrocode CRCs `RDRAM[uc_start & 0x1FFFFFFF]` and
     * UnswapCopyWrap()s the data from `uc_dstart`), so only the addresses go
     * into DMEM; the microcode is not copied to IMEM/DMEM. */
    store_word(m_dmem, kDmemOffsetType, task->t.type);
    store_word(m_dmem, kDmemOffsetFlags, task->t.flags);
    store_word(m_dmem, kDmemOffsetUcodeBoot, physical(task->t.ucode_boot));
    store_word(m_dmem, kDmemOffsetUcodeBootSize, task->t.ucode_boot_size);
    store_word(m_dmem, kDmemOffsetUcode, physical(task->t.ucode));
    store_word(m_dmem, kDmemOffsetUcodeSize, task->t.ucode_size);
    store_word(m_dmem, kDmemOffsetUcodeData, physical(task->t.ucode_data));
    store_word(m_dmem, kDmemOffsetUcodeDataSize, task->t.ucode_data_size);
    store_word(m_dmem, kDmemOffsetDramStack, physical(task->t.dram_stack));
    store_word(m_dmem, kDmemOffsetDramStackSize, task->t.dram_stack_size);
    store_word(m_dmem, kDmemOffsetOutputBuff, physical(task->t.output_buff));
    store_word(m_dmem, kDmemOffsetOutputBuffSize, physical(task->t.output_buff_size));
    store_word(m_dmem, kDmemOffsetData, physical(task->t.data_ptr));
    store_word(m_dmem, kDmemOffsetDataSize, task->t.data_size);
    store_word(m_dmem, kDmemOffsetYieldData, physical(task->t.yield_data_ptr));
    store_word(m_dmem, kDmemOffsetYieldDataSize, task->t.yield_data_size);
}

bool GLideN64Context::valid() {
    return m_valid;
}

bool GLideN64Context::update_config(const ultramodern::renderer::GraphicsConfig& old_config,
                                    const ultramodern::renderer::GraphicsConfig& new_config) {
    /* WebGL2 has no renderer-side reconfiguration: the resolution is the
     * canvas's and GLideN64 scales internally. */
    (void)old_config;
    (void)new_config;
    return true;
}

void GLideN64Context::enable_instant_present() {
    /* Every display list is processed and presented synchronously, so there
     * is no buffering mode to switch. */
}

void GLideN64Context::send_dl(const OSTask* task) {
    if (!m_valid)
        return;

    /* The runtime republishes the VI registers only at screen updates, so
     * refresh the plugin's view before RSP_ProcessDList reads them. */
    m_vi = *ultramodern::renderer::get_vi_regs();

    _write_task_header(task);
    gln64ProcessDList();
}

void GLideN64Context::send_dummy_workload(uint32_t fb_address) {
    (void)fb_address;
    /* Nothing to do: the next send_dl carries the real work. */
}

void GLideN64Context::update_screen() {
    if (!m_valid)
        return;

    m_vi = *ultramodern::renderer::get_vi_regs();
    gln64UpdateScreen();

    /* A proxied context renders into an offscreen back buffer
     * (renderViaOffscreenBackBuffer).  Emscripten copies it to the canvas only
     * in emscripten_webgl_commit_frame() or after an emscripten_set_main_loop
     * iteration, and this build has no main loop: without this call the
     * canvas stays black.  A main-thread context draws to the canvas directly
     * and is shown when the browser main thread returns to its event loop. */
    if (g_proxy_context && emscripten_webgl_commit_frame() == EMSCRIPTEN_RESULT_SUCCESS)
        g_frame_stats[kCommits]++;

    if ((++g_screen_updates % 30) == 0)
        probe_frame();
}

void GLideN64Context::shutdown() {
    if (!m_rom_open)
        return;
    m_rom_open = false;
    m_valid = false;
    gln64RomClosed();
}

uint32_t GLideN64Context::get_display_framerate() const {
    return 60;
}

float GLideN64Context::get_resolution_scale() const {
    return 1.0f;
}

} // namespace gliden64

namespace {

std::unique_ptr<ultramodern::renderer::RendererContext> create_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
    return std::make_unique<gliden64::GLideN64Context>(rdram, window_handle, developer_mode);
}

} // namespace

void gliden64_set_proxy_context(bool proxy) {
    g_proxy_context = proxy;
}

std::unique_ptr<ultramodern::renderer::RendererContext> gliden64_create_render_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
    return create_context(rdram, window_handle, developer_mode);
}

void set_renderer_callbacks() {
    ultramodern::renderer::callbacks_t callbacks;
    callbacks.create_render_context = &create_context;
    callbacks.get_graphics_api_name = nullptr;
    ultramodern::renderer::set_callbacks(callbacks);
}
