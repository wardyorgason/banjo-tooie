/* GL proc address shim for the Emscripten build.
 *
 * GLideN64's GLFunctions.cpp fetches every entry point it uses through
 * shim_get_proc_address() instead of going via dlsym or the libretro frontend
 * (see the __EMSCRIPTEN__ branch there). Emscripten's WebGL2 table covers the
 * core entry points; anything else (e.g. the EXT-suffixed lookups that
 * opengl_GLInfo.cpp does for optional features) goes through EGL's sloppy
 * name lookup, which is what GLideN64 would use on a desktop EGL build.
 */
#include <emscripten/html5_webgl.h>
#include <EGL/egl.h>

extern "C" void* shim_get_proc_address(const char* name) {
	void* p = emscripten_webgl_get_proc_address(name);
	if (p == nullptr)
		p = reinterpret_cast<void*>(eglGetProcAddress(name));
	return p;
}
