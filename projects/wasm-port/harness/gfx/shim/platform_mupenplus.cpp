/* Platform glue for the Emscripten build.
 *
 * Replaces the fork's custom/mupen64plus-core API pieces that GLideN64 expects:
 * the m64p config API (only Config_LoadConfig and ConfigGetSharedDataFilepath
 * are reachable), the RetroArch log callback, netplay_lag(), the deterministic
 * RDRAM size and the handful of libretro core-option globals that GLideN64
 * reads straight from the frontend.  PluginAPI methods that the fork implements
 * in mupenplus/CommonAPIImpl_mupenplus.cpp (InitiateGFX and the user-path
 * queries) live here instead, because that file pulls in the whole m64p config
 * API.
 */
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>
#include <cwchar>

#include "PluginAPI.h"
#include "Config.h"
#include "GLideN64.h"
#include "RSP.h"
#include <libretro.h>
#include <mupenplus/GLideN64_mupenplus.h>

extern "C" {

/* mupen64plus-core/src/main/main.c in the original tree. GLideN64 reads it in
 * MupenPlusPluginAPI.cpp to set RDRAMSize. */
size_t rdram_size = 0;

/* Log.cpp (mupenplus branch) logs through this. */
retro_log_printf_t log_cb = nullptr;

/* The fork's netplay hook; the browser build has no netplay. */
bool netplay_lag() {
	return false;
}

/* Screen size the plugin renders at. The game's VI resolution decides the
 * actual viewport; this is the window the buffer is sized for. */
uint32_t get_retro_screen_width() {
	return 640;
}

uint32_t get_retro_screen_height() {
	return 480;
}

/* Called from TextureFilterHandler / TextDrawer for shared data. There is no
 * data directory in the browser, so hand back an empty path. */
const char * ConfigGetSharedDataFilepath(const char *filename) {
	(void)filename;
	return "";
}

/* m64p config API entry point used by PluginAPI::RomOpen(). The settings come
 * from Config::resetToDefaults() and Config::validate() rather than an ini. */
__attribute__((weak)) void bt_gliden64_config_overrides(void) {}

void Config_LoadConfig() {
	config.resetToDefaults();
	/* The host may change settings (bt_web: ?gl-... URL flags, see game/gliden64_glue.cpp). */
	bt_gliden64_config_overrides();
	config.validate();
}

} // extern "C"

/* ------------------------------------------------- libretro core-option state */

/* The fork keeps these in libretro/libretro.c and fills them from core options.
 * The browser build has no option UI, so they keep the fork's defaults. */

uint32_t MaxTxCacheSize = 8000;
uint32_t EnableThreadedRenderer = 0;
bool retro_savestate_complete = true;
bool libretro_swap_buffer = false;

/* ---------------------------------------------------------------- PluginAPI */

int PluginAPI::InitiateGFX(const GFX_INFO & _gfxInfo) {
	_initiateGFX(_gfxInfo);

	// This build always presents a version 2 (or later) GFX_INFO.
	REG.SP_STATUS = _gfxInfo.SP_STATUS_REG;
	rdram_size = *_gfxInfo.RDRAM_SIZE;

	return TRUE;
}

static void _toWidePath(const char * _path, wchar_t * _strPath) {
	if (_strPath == nullptr)
		return;
	if (_path == nullptr)
		_path = "";
	// Emscripten declares mbstowcs in <stdlib.h> only.
	std::mbstowcs(_strPath, _path, PLUGIN_PATH_SIZE);
	_strPath[PLUGIN_PATH_SIZE - 1] = 0;
}

void PluginAPI::GetUserDataPath(wchar_t * _strPath) {
	_toWidePath("/userdata", _strPath);
}

void PluginAPI::GetUserCachePath(wchar_t * _strPath) {
	_toWidePath("/usercache", _strPath);
}

void PluginAPI::FindPluginPath(wchar_t * _strPath) {
	_toWidePath(".", _strPath);
}
