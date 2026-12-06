/* Minimal replacement for the libretro fork's custom/mupen64plus-next_common.h.
 *
 * GLideN64 touches a handful of globals that the fork defines in its libretro
 * frontend (libretro/libretro.c) and reads through this header. The browser
 * build defines them in shim/platform_mupenplus.cpp instead.
 */
#ifndef __M64P_NEXT_COMMON_H__
#define __M64P_NEXT_COMMON_H__

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include <libretro.h>

/* GLideN64's threaded renderer queries these. */
uint32_t get_retro_screen_width();
uint32_t get_retro_screen_height();

#ifdef __cplusplus
}

/* Core options / frontend state, as in the fork's header. */
extern uint32_t MaxTxCacheSize;
extern uint32_t EnableThreadedRenderer;
extern bool retro_savestate_complete;
extern bool libretro_swap_buffer;
#endif

#endif /* __M64P_NEXT_COMMON_H__ */
