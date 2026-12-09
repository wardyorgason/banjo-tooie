cmake_minimum_required(VERSION 3.20)

project(bt-wasm LANGUAGES C CXX)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The parts that stay outside this repository (third-party code, generated
# code, build output).  scripts/build.sh passes these paths; the defaults are
# today's paths on the owner's machine.
set(BT_WASM_DIR "/home/ward/source/bt-bench/wasm" CACHE PATH "The wasm workspace outside the repository")
set(BT_RUNTIME_DIR "${BT_WASM_DIR}/runtime" CACHE PATH "N64ModernRuntime and N64Recomp (third-party)")
set(BT_RUNTIME_BUILD "${BT_WASM_DIR}/runtime-build" CACHE PATH "The build of the runtime libraries")
# Which decomp build the game code comes from: variants/<BT_VARIANT> holds
# the N64Recomp output (RecompiledFuncs/) and bt_config.h, both generated from
# that build's ELF by wasm/tools/gen_variant.sh.  matching = the original code,
# nm = the NONMATCHING (decompiled C) build.
set(BT_VARIANT "matching" CACHE STRING "Game code variant: matching or nm")
set(BT_VARIANT_DIR "${BT_WASM_DIR}/variants/${BT_VARIANT}" CACHE PATH "The generated code of one variant")
set(BT_GFX_DIR "${BT_WASM_DIR}/gfx" CACHE PATH "The GLideN64 tree, libretro-common and libgliden64.a")
set(BT_RSP_DIR "${BT_WASM_DIR}/rsp" CACHE PATH "The generated RSP audio microcode C")
set(BT_RENDERER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../renderer" CACHE PATH "The bt renderer sources")

set(WASM_DIR "${BT_WASM_DIR}")
set(RUNTIME_DIR "${BT_RUNTIME_DIR}")
set(RUNTIME_BUILD "${BT_RUNTIME_BUILD}")
set(VARIANT_DIR "${BT_VARIANT_DIR}")
set(GFX_DIR "${BT_GFX_DIR}")
set(RSP_DIR "${BT_RSP_DIR}")
# The hand-written graphics adapter files live with this CMakeLists.txt.
set(PORT_GFX_DIR "${CMAKE_CURRENT_SOURCE_DIR}/gfx")
set(GAME_SRC "${VARIANT_DIR}/RecompiledFuncs")
if(NOT EXISTS "${VARIANT_DIR}/bt_config.h")
    message(FATAL_ERROR "${VARIANT_DIR}/bt_config.h missing: run wasm/tools/gen_variant.sh ${BT_VARIANT}")
endif()

# The recompiled game code, built as objects so every function is linked in
# (the overlay system looks functions up by N64 address at runtime).
file(GLOB RECOMP_SOURCES "${GAME_SRC}/*.c")

add_library(RecompiledFuncs OBJECT ${RECOMP_SOURCES})

# Build switches (cmake -D...=ON):
#   BT_TRACE    -finstrument-functions on the game code + the call tracer in
#               stubs.cpp (bt_trace_dump stacks, call counts).  Slow.
#   BT_DMA_LOG  the logging copies of func_80013224/func_800132BC.
#   BT_DEBUG    -g and -sASSERTIONS=1 on the Node build (bt).
#   BT_RECOMP_OPT  optimisation level of the recompiled game code.
option(BT_TRACE "Instrument the game code and enable the call tracer" OFF)
option(BT_DMA_LOG "Log the streamed-DMA helpers" OFF)
option(BT_DEBUG "Debug info and assertions in the Node build" OFF)
set(BT_RECOMP_OPT "-O2" CACHE STRING "Optimisation flag for the recompiled game code")

set(BT_HARNESS_DEFS "")
if(BT_TRACE)
    list(APPEND BT_HARNESS_DEFS BT_TRACE=1)
    target_compile_options(RecompiledFuncs PRIVATE -finstrument-functions)
endif()
if(BT_DMA_LOG)
    list(APPEND BT_HARNESS_DEFS BT_DMA_LOG=1)
endif()

target_compile_options(RecompiledFuncs PRIVATE
    ${BT_RECOMP_OPT}
    -fno-strict-aliasing
    -Wno-unused-variable
    -Wno-unused-but-set-variable
    -Wno-implicit-function-declaration
)

target_include_directories(RecompiledFuncs PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${WASM_DIR}"
    "${GAME_SRC}"
    "${RUNTIME_DIR}/N64Recomp/include"
    "${RUNTIME_DIR}/librecomp/include"
    "${RUNTIME_DIR}/ultramodern/include"
)

# The bt renderer is an opt-in WebGL2 implementation. Build its C99 sources
# into the browser port even when GLideN64 remains selected at runtime.
set(BT_RENDERER_GEN "${CMAKE_CURRENT_BINARY_DIR}/bt-renderer-gen")
set(BT_RENDERER_SHDC "${BT_RENDERER_DIR}/tools/bin/sokol-shdc")
if(NOT EXISTS "${BT_RENDERER_SHDC}")
    message(FATAL_ERROR "sokol-shdc not found at ${BT_RENDERER_SHDC}. Run projects/renderer/scripts/fetch_shdc.sh first.")
endif()
add_custom_command(
    OUTPUT "${BT_RENDERER_GEN}/uber_shader.h"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${BT_RENDERER_GEN}"
    COMMAND "${BT_RENDERER_SHDC}" -i "${BT_RENDERER_DIR}/shaders/uber.glsl"
            -o "${BT_RENDERER_GEN}/uber_shader.h"
            -l "glsl410:glsl300es:wgsl" -f sokol_impl
    DEPENDS "${BT_RENDERER_DIR}/shaders/uber.glsl" "${BT_RENDERER_SHDC}"
    COMMENT "sokol-shdc: renderer uber.glsl"
    VERBATIM)
add_custom_target(bt_renderer_shader DEPENDS "${BT_RENDERER_GEN}/uber_shader.h")

# DEC-115: material.c looks replacements up through texpack (DEC-107), so
# texpack.c and its key hash (texkey.c) go into the library too; texpack.c
# compiles stb_image itself, so no separate stb source is needed.  The port
# loads the pack: BT_TEXPACK on Node, ?texpack= on the page.
# bt_record.c: the phase B record ring (DEC-110) - frame.c needs its symbols.
# btmesh.c/btmesh_cache.c: phase C (C5) - load_meshpack reads <assetId>.btm
# files into the mesh cache the frame path looks at. btmesh_resident.c: the
# frame path (C3b) makes a cached mesh drawable at a mesh marker.
add_library(bt_renderer STATIC
    "${BT_RENDERER_DIR}/src/gbi_decode.c"
    "${BT_RENDERER_DIR}/src/texdec.c"
    "${BT_RENDERER_DIR}/src/material.c"
    "${BT_RENDERER_DIR}/src/texkey.c"
    "${BT_RENDERER_DIR}/src/texpack.c"
    "${BT_RENDERER_DIR}/src/bt_record.c"
    "${BT_RENDERER_DIR}/src/btmesh.c"
    "${BT_RENDERER_DIR}/src/btmesh_cache.c"
    "${BT_RENDERER_DIR}/src/btmesh_resident.c"
    "${BT_RENDERER_DIR}/src/modelbin.c"
    "${BT_RENDERER_DIR}/src/frame.c"
    "${BT_RENDERER_DIR}/src/frame_geom.c"
    "${BT_RENDERER_DIR}/src/frame_rdp.c"
    "${BT_RENDERER_DIR}/src/frame_material.c"
    "${BT_RENDERER_DIR}/src/gfx_sokol.c"
    "${BT_RENDERER_DIR}/src/sokol_impl.c"
    "${BT_RENDERER_DIR}/src/gl_readback_web.c"
    "${BT_RENDERER_GEN}/uber_shader.h")
# DEC-110/DEC-111: bt_record.c reads and writes its ring with compiler atomics,
# which Emscripten lowers to wasm atomics; those need the feature at compile
# time because the harness links with -sSHARED_MEMORY=1.
set_source_files_properties("${BT_RENDERER_DIR}/src/bt_record.c"
    PROPERTIES COMPILE_OPTIONS "-matomics;-mbulk-memory")
add_dependencies(bt_renderer bt_renderer_shader)
set_target_properties(bt_renderer PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON)
# DEC-115: both executables link with -pthread -sSHARED_MEMORY=1, so every
# object in the link needs atomics/bulk-memory; -pthread enables them.
target_compile_options(bt_renderer PRIVATE -pthread)
target_include_directories(bt_renderer PUBLIC "${BT_RENDERER_DIR}/include")
target_include_directories(bt_renderer PRIVATE
    "${BT_RENDERER_DIR}/src"
    "${BT_RENDERER_DIR}/third_party"
    "${BT_RENDERER_DIR}/third_party/stb"
    "${BT_RENDERER_GEN}")

add_executable(bt
    main.cpp
    btlog.cpp
    btweb_render.cpp
    phaseb.cpp
    stubs.cpp
    register_overlays.cpp
    ${RSP_DIR}/n_aspMain.cpp
)

target_include_directories(bt PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${VARIANT_DIR}"
    "${WASM_DIR}"
    "${RSP_DIR}"
    "${GAME_SRC}"
    "${RUNTIME_DIR}/librecomp/include"
    "${RUNTIME_DIR}/librecomp/src"
    "${RUNTIME_DIR}/ultramodern/include"
    "${RUNTIME_DIR}/N64Recomp/include"
    "${RUNTIME_DIR}/thirdparty"
    "${RUNTIME_DIR}/thirdparty/concurrentqueue"
    "${RUNTIME_DIR}/thirdparty/o1heap"
    "${RUNTIME_DIR}/thirdparty/xxHash"
)

target_link_libraries(bt PRIVATE
    bt_renderer
    $<TARGET_OBJECTS:RecompiledFuncs>
    "${RUNTIME_BUILD}/librecomp/liblibrecomp.a"
    "${RUNTIME_BUILD}/ultramodern/libultramodern.a"
    "${RUNTIME_BUILD}/librecomp/miniz/libminiz.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/libN64Recomp.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/libSymbolLists.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/librabbitizer.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/lib/fmt/libfmt.a"
    "${RUNTIME_BUILD}/librecomp/liblibrecomp.a"
    "${RUNTIME_BUILD}/ultramodern/libultramodern.a"
)

target_compile_options(bt PRIVATE -pthread)
target_compile_definitions(bt PRIVATE ${BT_HARNESS_DEFS})
if(BT_DEBUG)
    target_link_options(bt PRIVATE -sASSERTIONS=1 -g)
endif()

target_link_options(bt PRIVATE
    -pthread
    -sSHARED_MEMORY=1
    -sPROXY_TO_PTHREAD
    -sPTHREAD_POOL_SIZE=8
    -sALLOW_MEMORY_GROWTH=1
    -sEXIT_RUNTIME=1
    -sSTACK_SIZE=2MB
    -sINITIAL_MEMORY=1280MB
    -sDISABLE_EXCEPTION_CATCHING=0
    -sMIN_WEBGL_VERSION=2
    -sMAX_WEBGL_VERSION=2
    -sFULL_ES3=1
    -sGL_ENABLE_GET_PROC_ADDRESS=1
    # stubs.cpp: osGetCount busy-waits let other game threads run.
    -Wl,--wrap=osGetCount_recomp
    -lnodefs.js
    --pre-js "${CMAKE_CURRENT_SOURCE_DIR}/pre.js"
)

# ------------------------------------------------------------------ bt_web --
# Browser build: the same recompiled objects and harness, drawn by GLideN64
# (WebGL2, ${GFX_DIR}/build/libgliden64.a) into the page's #canvas.  The ROM comes from
# the page (web_pre.js), never from the build.  Output: bt_web.js / bt_web.wasm,
# served by ../web/serve.py with COOP/COEP headers.

add_executable(bt_web
    main.cpp
    btlog.cpp
    btweb_render.cpp
    phaseb.cpp
    stubs.cpp
    register_overlays.cpp
    gliden64_glue.cpp
    web_io.cpp
    ${PORT_GFX_DIR}/src/gliden64_context.cpp
    ${RSP_DIR}/n_aspMain.cpp
)

target_compile_definitions(bt_web PRIVATE BT_WEB=1 ${BT_HARNESS_DEFS})

get_target_property(BT_INCLUDES bt INCLUDE_DIRECTORIES)
target_include_directories(bt_web PRIVATE ${BT_INCLUDES}
    "${CMAKE_CURRENT_SOURCE_DIR}" "${PORT_GFX_DIR}/src")

# The GLideN64 headers (Config.h, m64p_plugin.h, libco.h) need the plugin's own
# defines and include paths; only the two files that include them get these.
set(GLIDEN64_INCLUDES
    "-I${PORT_GFX_DIR}/custom" "-I${PORT_GFX_DIR}/custom/GLideN64"
    "-I${GFX_DIR}/GLideN64/src" "-I${GFX_DIR}/GLideN64/src/inc" "-I${GFX_DIR}/GLideN64/src/osal"
    "-I${GFX_DIR}/libretro-common/include" "-I${PORT_GFX_DIR}/shim")
set(GLIDEN64_DEFS
    -D__LIBRETRO__ -DGLES3 -DGLESX -DEGL -DHAVE_OPENGLES -DHAVE_OPENGLES3 -DNO_ASM
    -DTXFILTER_LIB -DMUPENPLUSAPI -DM64P_PLUGIN_API -DM64P_CORE_PROTOTYPES
    -DOS_LINUX -DUSE_FILE32API -D_ENDUSER_RELEASE)
set_source_files_properties(gliden64_glue.cpp ${PORT_GFX_DIR}/src/gliden64_context.cpp
    PROPERTIES COMPILE_OPTIONS "${GLIDEN64_INCLUDES};${GLIDEN64_DEFS}")

target_link_libraries(bt_web PRIVATE
    bt_renderer
    $<TARGET_OBJECTS:RecompiledFuncs>
    "${GFX_DIR}/build/libgliden64.a"
    "${RUNTIME_BUILD}/librecomp/liblibrecomp.a"
    "${RUNTIME_BUILD}/ultramodern/libultramodern.a"
    "${RUNTIME_BUILD}/librecomp/miniz/libminiz.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/libN64Recomp.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/libSymbolLists.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/librabbitizer.a"
    "${RUNTIME_BUILD}/librecomp/N64Recomp/lib/fmt/libfmt.a"
    "${RUNTIME_BUILD}/librecomp/liblibrecomp.a"
    "${RUNTIME_BUILD}/ultramodern/libultramodern.a"
)

target_compile_options(bt_web PRIVATE -pthread)

target_link_options(bt_web PRIVATE
    -pthread
    -sSHARED_MEMORY=1
    -sPROXY_TO_PTHREAD
    -sPTHREAD_POOL_SIZE=24
    # Fixed-size memory: with pthreads, growth makes every JS heap access
    # (all GL calls) check for a new buffer.  Node peaks at a heap top of
    # ~1.1 GB (run 'heap', 2026-12-05); GLideN64 adds its caches on top.  If
    # the page shows "Cannot enlarge memory" / out of memory, raise this.
    -sALLOW_MEMORY_GROWTH=0
    -sEXIT_RUNTIME=1
    -sSTACK_SIZE=2MB
    -sINITIAL_MEMORY=1536MB
    -sDISABLE_EXCEPTION_CATCHING=0
    -sASSERTIONS=1
    -sENVIRONMENT=web,worker
    # stubs.cpp: osGetCount busy-waits let other game threads run.
    -Wl,--wrap=osGetCount_recomp
    -sMIN_WEBGL_VERSION=2
    -sMAX_WEBGL_VERSION=2
    -sFULL_ES3=1
    -sGL_ENABLE_GET_PROC_ADDRESS=1
    # Needed only by the proxied-GL fallback (?render=proxy).  No
    # OFFSCREENCANVAS_SUPPORT: with PROXY_TO_PTHREAD it transfers #canvas to the
    # main() pthread at startup, and then neither the main thread nor a proxied
    # context can create a WebGL context on it.
    -sOFFSCREEN_FRAMEBUFFER=1
    -sEXPORTED_RUNTIME_METHODS=FS
    --pre-js "${CMAKE_CURRENT_SOURCE_DIR}/web_pre.js"
)
