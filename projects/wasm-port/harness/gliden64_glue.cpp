// Definitions the GLideN64 libretro fork expects from the frontend, for the
// browser build (bt_web).  Same as gfx/test/main.cpp, which proved the link.

#include "Config.h"

// The fork defines this in mupenplus/Config_mupenplus.cpp, which drags in the
// m64p config API and is not part of libgliden64.a.  Config::resetToDefaults()
// and validate() live in Config.cpp.
Config config;

// GLideN64 settings from the page (?gl-fbemu=, ?gl-copy=, ?gl-swap=, ?gl-depth=;
// parsed by btweb::parse_args into these; -1 keeps GLideN64's default).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifndef BT_GL_DEFAULTS
#define BT_GL_DEFAULTS ""
#endif
extern "C" {
int bt_gl_fbemu = -1;  // frameBufferEmulation.enable (default 1)
int bt_gl_copy = -1;   // frameBufferEmulation.copyToRDRAM: 0 off, 1 sync, 2 double buffer (default), 3 triple
int bt_gl_swap = -1;   // frameBufferEmulation.bufferSwapMode: 0 every VI, 1 VI origin change (default), 2 color image change
int bt_gl_depth = -1;  // frameBufferEmulation.copyDepthToRDRAM: 0 off, 1 from VRAM, 2 software render (default)

// Generic settings, "section.name=value,section.name=value" (?gl-set= on the page,
// --gl-set= for the native replay).  Only u32 settings listed here.
const char* bt_gl_settings = nullptr;

static u32* bt_gl_setting_field(const char* name) {
    struct Entry { const char* name; u32* field; };
    static const Entry table[] = {
        { "frameBufferEmulation.enable", &config.frameBufferEmulation.enable },
        { "frameBufferEmulation.copyToRDRAM", &config.frameBufferEmulation.copyToRDRAM },
        { "frameBufferEmulation.copyDepthToRDRAM", &config.frameBufferEmulation.copyDepthToRDRAM },
        { "frameBufferEmulation.copyFromRDRAM", &config.frameBufferEmulation.copyFromRDRAM },
        { "frameBufferEmulation.copyAuxToRDRAM", &config.frameBufferEmulation.copyAuxToRDRAM },
        { "frameBufferEmulation.N64DepthCompare", &config.frameBufferEmulation.N64DepthCompare },
        { "frameBufferEmulation.forceDepthBufferClear", &config.frameBufferEmulation.forceDepthBufferClear },
        { "frameBufferEmulation.aspect", &config.frameBufferEmulation.aspect },
        { "frameBufferEmulation.bufferSwapMode", &config.frameBufferEmulation.bufferSwapMode },
        { "frameBufferEmulation.nativeResFactor", &config.frameBufferEmulation.nativeResFactor },
        { "frameBufferEmulation.copyDepthToMainDepthBuffer", &config.frameBufferEmulation.copyDepthToMainDepthBuffer },
        { "frameBufferEmulation.enableOverscan", &config.frameBufferEmulation.enableOverscan },
        { "frameBufferEmulation.fbInfoDisabled", &config.frameBufferEmulation.fbInfoDisabled },
        { "generalEmulation.enableLOD", &config.generalEmulation.enableLOD },
        { "generalEmulation.enableHWLighting", &config.generalEmulation.enableHWLighting },
        { "generalEmulation.enableCoverage", &config.generalEmulation.enableCoverage },
        { "generalEmulation.enableClipping", &config.generalEmulation.enableClipping },
        { "generalEmulation.enableLegacyBlending", &config.generalEmulation.enableLegacyBlending },
        { "generalEmulation.enableHybridFilter", &config.generalEmulation.enableHybridFilter },
        { "generalEmulation.enableFragmentDepthWrite", &config.generalEmulation.enableFragmentDepthWrite },
        { "generalEmulation.enableDitheringPattern", &config.generalEmulation.enableDitheringPattern },
        { "generalEmulation.enableDitheringQuantization", &config.generalEmulation.enableDitheringQuantization },
        { "generalEmulation.enableShadersStorage", &config.generalEmulation.enableShadersStorage },
        { "generalEmulation.enableInaccurateTextureCoordinates", &config.generalEmulation.enableInaccurateTextureCoordinates },
        { "generalEmulation.hacks", &config.generalEmulation.hacks },
        { "graphics2D.correctTexrectCoords", &config.graphics2D.correctTexrectCoords },
        { "graphics2D.enableNativeResTexrects", &config.graphics2D.enableNativeResTexrects },
        { "graphics2D.bgMode", &config.graphics2D.bgMode },
        { "graphics2D.enableTexCoordBounds", &config.graphics2D.enableTexCoordBounds },
        { "texture.bilinearMode", &config.texture.bilinearMode },
        { "texture.enableHalosRemoval", &config.texture.enableHalosRemoval },
        { "texture.anisotropy", &config.texture.anisotropy },
        { "video.multisampling", &config.video.multisampling },
        { "video.fxaa", &config.video.fxaa },
    };
    for (const Entry& e : table)
        if (std::strcmp(e.name, name) == 0) return e.field;
    return nullptr;
}

static void bt_apply_gl_settings(const char* s) {
    char buf[1024];
    std::snprintf(buf, sizeof(buf), "%s", s);
    for (char* item = std::strtok(buf, ","); item != nullptr; item = std::strtok(nullptr, ",")) {
        char* eq = std::strchr(item, '=');
        if (eq == nullptr) continue;
        *eq = 0;
        u32* f = bt_gl_setting_field(item);
        if (f != nullptr) {
            *f = (u32)std::strtoul(eq + 1, nullptr, 0);
            std::printf("[renderer] GLideN64 %s = %u\n", item, (unsigned)*f);
        } else {
            std::printf("[renderer] unknown GLideN64 setting %s\n", item);
        }
    }
}

void bt_gliden64_config_overrides(void) {
    // Banjo-Tooie defaults for the port (see notes/wasm-handover-9.md), before the URL overrides.
    bt_apply_gl_settings(BT_GL_DEFAULTS);
    if (bt_gl_settings != nullptr) bt_apply_gl_settings(bt_gl_settings);
    // DEC-97: default to swapping when the VI origin changes; ?gl-swap overrides this below.
    config.frameBufferEmulation.bufferSwapMode = 1;
    if (bt_gl_fbemu >= 0) config.frameBufferEmulation.enable = (u32)bt_gl_fbemu;
    if (bt_gl_copy >= 0) config.frameBufferEmulation.copyToRDRAM = (u32)bt_gl_copy;
    if (bt_gl_swap >= 0) config.frameBufferEmulation.bufferSwapMode = (u32)bt_gl_swap;
    if (bt_gl_depth >= 0) config.frameBufferEmulation.copyDepthToRDRAM = (u32)bt_gl_depth;
    printf("[renderer] GLideN64 settings: fb emulation %u, copy to RDRAM %u, swap mode %u, depth to RDRAM %u\n",
        (unsigned)config.frameBufferEmulation.enable, (unsigned)config.frameBufferEmulation.copyToRDRAM,
        (unsigned)config.frameBufferEmulation.bufferSwapMode, (unsigned)config.frameBufferEmulation.copyDepthToRDRAM);
}
}

// libco is the fork's cooperative-thread library; only the threaded renderer
// switches coroutines, and EnableThreadedRenderer is 0, so these are inert.
#include <libco.h>
extern "C" {
cothread_t retro_thread = nullptr;
void co_switch(cothread_t) {
}
}
