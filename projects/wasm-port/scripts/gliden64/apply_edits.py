#!/usr/bin/env python3
"""Apply the minimal __EMSCRIPTEN__-guarded changes to the copied GLideN64 tree."""
import io
import os
import sys

ROOT = "/home/ward/source/bt-bench/wasm/gfx/GLideN64/src"

def edit(relpath, old, new, count=1):
    path = os.path.join(ROOT, relpath)
    with io.open(path, "r", encoding="utf-8", errors="surrogateescape", newline="") as f:
        text = f.read()
    n = text.count(old)
    if n != count:
        print("FAIL %s: expected %d occurrence(s), found %d" % (relpath, count, n))
        sys.exit(1)
    text = text.replace(old, new, count)
    with io.open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(text)
    print("ok   %s" % relpath)

# ---------------------------------------------------------------- GLFunctions.cpp
edit("Graphics/OpenGLContext/GLFunctions.cpp",
"""#ifdef __LIBRETRO__
#include <glsm/glsmsym.h>
#define NO_GL_WRAP 1
#endif

#include "GLFunctions.h"

#define ASSIGN_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) rgl##proc_name
#define ASSIGN_GL_PROC_ADR(proc_type, proc_name) ptr##proc_name = gl##proc_name

#if defined(GL_USE_DLSYM)
""",
"""#ifdef __LIBRETRO__
#define NO_GL_WRAP 1
#endif
#ifdef __EMSCRIPTEN__
#define NO_GL_WRAP 1
#endif

#include "GLFunctions.h"

#if defined(__EMSCRIPTEN__)
// WebGL2 build: every entry point is fetched from the current context.
extern "C" void * shim_get_proc_address(const char * name);
#define ASSIGN_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) shim_get_proc_address("gl"#proc_name)
#define GL_GET_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) shim_get_proc_address("gl"#proc_name)
#define GL_GET_PROC_ADR_EGL(proc_type, proc_name) ptr##proc_name = (proc_type) shim_get_proc_address("egl"#proc_name)
#else
#define ASSIGN_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) rgl##proc_name
#define GL_GET_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) glGetProcAddress("gl"#proc_name)
#define GL_GET_PROC_ADR_EGL(proc_type, proc_name) ptr##proc_name = (proc_type) glGetProcAddress("egl"#proc_name)
#endif
#define ASSIGN_GL_PROC_ADR(proc_type, proc_name) ptr##proc_name = gl##proc_name

#if 0
#if defined(GL_USE_DLSYM)
""")

# The now-dead duplicate define block has to stop before its #else branch, which
# otherwise redefines the macros.  Close it right after the first #endif.
edit("Graphics/OpenGLContext/GLFunctions.cpp",
"""#if 0
#if defined(GL_USE_DLSYM)
// Use dlsym() to load GL symbols from the default shared object search order
#define GL_GET_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) dlsym(RTLD_DEFAULT, "gl"#proc_name)
#else
// Use libretro API to load GL/EGL symbols
#define glGetProcAddress glsm_get_proc_address
#define GL_GET_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) glGetProcAddress("gl"#proc_name)
#define GL_GET_PROC_ADR_EGL(proc_type, proc_name) ptr##proc_name = (proc_type) glGetProcAddress("egl"#proc_name)
#endif
""",
"""#if 0
#if defined(GL_USE_DLSYM)
// Use dlsym() to load GL symbols from the default shared object search order
#define GL_GET_PROC_ADR(proc_type, proc_name) ptr##proc_name = (proc_type) dlsym(RTLD_DEFAULT, "gl"#proc_name)
#else
// Use libretro API to load GL/EGL symbols
#define glGetProcAddress glsm_get_proc_address
#endif
#endif
""")

# ---------------------------------------------------------------- GLFunctions.h
edit("Graphics/OpenGLContext/GLFunctions.h",
"""extern "C" void initGLFunctions();

#ifndef NO_GL_WRAP
#ifdef __LIBRETRO__
#include <glsm/glsm_caps.h>
#endif // __LIBRETRO__
""",
"""extern "C" void initGLFunctions();
#ifdef __EMSCRIPTEN__
// Resolves a GL entry point against the current WebGL2 context
// (see shim/shim_gl_procs.cpp).
extern "C" void * shim_get_proc_address(const char * name);
#endif

#ifndef NO_GL_WRAP
#ifdef __LIBRETRO__
#ifndef __EMSCRIPTEN__
#include <glsm/glsm_caps.h>
#endif
#endif // __LIBRETRO__
""")

# ------------------------------------------------- opengl_WrappedFunctions.h (glsm)
edit("Graphics/OpenGLContext/ThreadedOpenGl/opengl_WrappedFunctions.h",
"""#if defined(__LIBRETRO__) && !defined(NO_GL_WRAP)
#include <glsm/glsm_state_ctl.h>
#endif
""",
"""#if defined(__LIBRETRO__) && !defined(NO_GL_WRAP) && !defined(__EMSCRIPTEN__)
#include <glsm/glsm_state_ctl.h>
#endif
""")

edit("Graphics/OpenGLContext/ThreadedOpenGl/opengl_WrappedFunctions.h",
"""		*m_returnValue = m64p_error::M64ERR_SUCCESS;
		glsm_ctl(GLSM_CTL_STATE_CONTEXT_RESET, NULL);
#else
		*m_returnValue = ::CoreVideo_SetVideoMode(m_screenWidth, m_screenHeight, m_bitsPerPixel, m_mode, m_flags);
#endif""",
"""		*m_returnValue = m64p_error::M64ERR_SUCCESS;
#ifndef __EMSCRIPTEN__
		glsm_ctl(GLSM_CTL_STATE_CONTEXT_RESET, NULL);
#endif
#else
		*m_returnValue = ::CoreVideo_SetVideoMode(m_screenWidth, m_screenHeight, m_bitsPerPixel, m_mode, m_flags);
#endif""")

edit("Graphics/OpenGLContext/ThreadedOpenGl/opengl_WrappedFunctions.h",
"""		*m_returnValue = m64p_error::M64ERR_SUCCESS;
		glsm_ctl(GLSM_CTL_STATE_CONTEXT_RESET, NULL);
#else
		*m_returnValue = ::CoreVideo_SetVideoModeWithRate(m_screenWidth, m_screenHeight, m_refreshRate, m_bitsPerPixel, m_mode, m_flags);
#endif""",
"""		*m_returnValue = m64p_error::M64ERR_SUCCESS;
#ifndef __EMSCRIPTEN__
		glsm_ctl(GLSM_CTL_STATE_CONTEXT_RESET, NULL);
#endif
#else
		*m_returnValue = ::CoreVideo_SetVideoModeWithRate(m_screenWidth, m_screenHeight, m_refreshRate, m_bitsPerPixel, m_mode, m_flags);
#endif""")

# --------------------------------------- opengl_Wrapper.cpp: libco / netplay bits
edit("Graphics/OpenGLContext/ThreadedOpenGl/opengl_Wrapper.cpp",
"""extern "C" {
	extern void context_reset();
	bool threaded_gl_safe_shutdown = false;
""",
"""extern "C" {
	bool threaded_gl_safe_shutdown = false;
""")

edit("Graphics/OpenGLContext/ThreadedOpenGl/opengl_Wrapper.cpp",
"""			if(!retro_savestate_complete)
			{				
				// Yield to frontend
				co_switch(retro_thread);
			}
		}
		
		// Return
		threaded_gl_safe_shutdown = true;
		co_switch(retro_thread);
	}
""",
"""#ifndef __EMSCRIPTEN__
			if(!retro_savestate_complete)
			{				
				// Yield to frontend
				co_switch(retro_thread);
			}
#endif
		}
		
		// Return
		threaded_gl_safe_shutdown = true;
#ifndef __EMSCRIPTEN__
		co_switch(retro_thread);
#endif
	}
""")

# --------------------------------- mupen64plus_DisplayWindow.cpp: libretro includes
edit("Graphics/OpenGLContext/mupen64plus/mupen64plus_DisplayWindow.cpp",
"""#include <libretro_private.h>
#include <mupen64plus-next_common.h>
using namespace opengl;

#ifdef __cplusplus
extern "C" {
#endif
uint32_t get_retro_screen_width();
uint32_t get_retro_screen_height();
#include <main/netplay.h>
#ifdef __cplusplus
}
#endif
""",
"""#include <mupen64plus-next_common.h>
using namespace opengl;

#ifdef __cplusplus
extern "C" {
#endif
uint32_t get_retro_screen_width();
uint32_t get_retro_screen_height();
bool netplay_lag();
#ifdef __cplusplus
}
#endif
""")

# ------------------------------------- opengl_GLInfo.cpp: version query for WebGL2
edit("Graphics/OpenGLContext/opengl_GLInfo.cpp",
"""#include <Log.h>
#include <Config.h>
""",
"""#include <Log.h>
#include <cstdio>
#include <Config.h>
""")

edit("Graphics/OpenGLContext/opengl_GLInfo.cpp",
"""	if (isGLES2) {
		majorVersion = 2;
		minorVersion = 0;
	} else {
		glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
		glGetIntegerv(GL_MINOR_VERSION, &minorVersion);
	}
""",
"""	if (isGLES2) {
		majorVersion = 2;
		minorVersion = 0;
	}
#if defined(__EMSCRIPTEN__)
	else {
		// WebGL2 answers GL_MAJOR_VERSION / GL_MINOR_VERSION with
		// GL_INVALID_ENUM, so read the numbers off
		// "OpenGL ES 3.0 (WebGL 2.0 ...)" instead.
		majorVersion = 0;
		minorVersion = 0;
		const char * es = strDriverVersion != nullptr ? strstr(strDriverVersion, "OpenGL ES ") : nullptr;
		if (es != nullptr) {
			int major = 0;
			int minor = 0;
			if (std::sscanf(es + 10, "%d.%d", &major, &minor) == 2) {
				majorVersion = major;
				minorVersion = minor;
			}
		}
		if (majorVersion == 0) {
			majorVersion = 2;
			minorVersion = 0;
		}
	}
#else
	else {
		glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
		glGetIntegerv(GL_MINOR_VERSION, &minorVersion);
	}
#endif
""")

print("all patches applied")
