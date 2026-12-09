cmake_minimum_required(VERSION 3.20)
project(bt_render LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

set(BT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(BT_GEN "${CMAKE_CURRENT_BINARY_DIR}/gen")

# DEC-130: -DBT_NATIVE_GLES3=ON builds the native tools on the web page's
# backend (sokol GLES3, the glsl300es shader, an EGL OpenGL ES 3.0 context), so
# bt_replay can show what the WebGL2 path draws. Build it in its own directory
# (cmake -S . -B build/gles -DBT_NATIVE_GLES3=ON); its programs land there.
option(BT_NATIVE_GLES3 "Native build on the GLES3 backend (web shader path)" OFF)
if(BT_NATIVE_GLES3 AND NOT EMSCRIPTEN)
    add_compile_definitions(BT_NATIVE_GLES3)
    set(BT_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}")
else()
    set(BT_OUT_DIR "${BT_ROOT}/build/native")
endif()

# --- sokol-shdc shader generation -------------------------------------------
set(BT_SHDC "${BT_ROOT}/tools/bin/sokol-shdc")
if(NOT EXISTS "${BT_SHDC}")
    message(FATAL_ERROR
        "sokol-shdc not found at ${BT_SHDC}. Run scripts/fetch_shdc.sh first.")
endif()

if(EMSCRIPTEN)
    set(BT_SHADER_LANGS "glsl300es")
else()
    set(BT_SHADER_LANGS "glsl410")
endif()

add_custom_command(
    OUTPUT "${BT_GEN}/smoke_shader.h"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${BT_GEN}"
    COMMAND "${BT_SHDC}" -i "${BT_ROOT}/shaders/smoke.glsl"
            -o "${BT_GEN}/smoke_shader.h"
            -l "${BT_SHADER_LANGS}"
            -f sokol_impl
    DEPENDS "${BT_ROOT}/shaders/smoke.glsl" "${BT_SHDC}"
    COMMENT "sokol-shdc: smoke.glsl"
    VERBATIM)
add_custom_target(bt_shaders DEPENDS "${BT_GEN}/smoke_shader.h")

# --- uber-shader (T6): one source for glsl410 (native) and glsl300es+wgsl ---
# Generated once with every target language: the generated header dispatches
# on sg_query_backend() at runtime, so one file serves both builds.
add_custom_command(
    OUTPUT "${BT_GEN}/uber_shader.h"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${BT_GEN}"
    COMMAND "${BT_SHDC}" -i "${BT_ROOT}/shaders/uber.glsl"
            -o "${BT_GEN}/uber_shader.h"
            -l "glsl410:glsl300es:wgsl"
            -f sokol_impl
    DEPENDS "${BT_ROOT}/shaders/uber.glsl" "${BT_SHDC}"
    COMMENT "sokol-shdc: uber.glsl"
    VERBATIM)
add_custom_target(bt_uber_shader DEPENDS "${BT_GEN}/uber_shader.h")

# --- btgfx (T6): the bt_gfx static library ---------------------------------
# sokol_impl.c is the only SOKOL_IMPL in the library; executables that use
# sokol directly must not link it twice (bt_smoke compiles its own).
# gl_readback.c: offscreen targets read back with glReadPixels (GL core,
# GLES3 and WebGL2 alike).
set(BTGFX_SOURCES
    "${BT_ROOT}/src/gfx_sokol.c"
    "${BT_ROOT}/src/sokol_impl.c")
if(EMSCRIPTEN)
    # DEC-130: the web reads back too; gl_readback_web.c is a shim over
    # gl_readback.c that the wasm-port harness compiles by name.
    list(APPEND BTGFX_SOURCES "${BT_ROOT}/src/gl_readback_web.c")
else()
    list(APPEND BTGFX_SOURCES "${BT_ROOT}/src/gl_readback.c")
endif()
add_library(btgfx STATIC
    ${BTGFX_SOURCES}
    "${BT_GEN}/uber_shader.h")
add_dependencies(btgfx bt_uber_shader)
target_include_directories(btgfx PUBLIC "${BT_ROOT}/include")
target_include_directories(btgfx PRIVATE
    "${BT_ROOT}/src"
    "${BT_ROOT}/third_party"
    "${BT_ROOT}/third_party/stb"
    "${BT_GEN}")
if(NOT EMSCRIPTEN)
    target_include_directories(btgfx PRIVATE
        "${BT_ROOT}/third_party")
    target_link_libraries(btgfx PUBLIC
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
endif()


# --- texdec (T2) -------------------------------------------------------------
# Portable C99: the native build and the web viewer both use it.
add_library(texdec STATIC "${BT_ROOT}/src/texdec.c")
target_include_directories(texdec PUBLIC "${BT_ROOT}/include")

if(NOT EMSCRIPTEN)
    enable_testing()
    add_executable(test_texdec "${BT_ROOT}/tests/test_texdec.c")
    target_link_libraries(test_texdec PRIVATE texdec)
    target_include_directories(test_texdec PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_texdec PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME texdec COMMAND test_texdec)

    # --- test_gfx_render (T6): draws the synthetic scene, checks pixels -----
    add_executable(test_gfx_render "${BT_ROOT}/tests/test_gfx_render.c"
        "${BT_ROOT}/third_party/stb/stb_image_write.h")
    target_link_libraries(test_gfx_render PRIVATE btgfx texdec)
    target_include_directories(test_gfx_render PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb"
        "${BT_ROOT}/src")
    # The test opens its own EGL context (same recipe as tools/bt_smoke.c).
    target_link_libraries(test_gfx_render PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_gfx_render PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME gfx_render COMMAND test_gfx_render)
endif()

# --- btasset (T3) ------------------------------------------------------------
# zlib: the system library natively, Emscripten's zlib port on the web. Only
# inflateInit2 with -15 (raw deflate) is used, which both provide.
add_library(btasset STATIC "${BT_ROOT}/src/btasset.c")
target_include_directories(btasset PUBLIC "${BT_ROOT}/include")

if(EMSCRIPTEN)
    # -sUSE_ZLIB=1 provides <zlib.h> at compile time and the port at link time,
    # so it has to be on both the library itself and everything that links it.
    target_compile_options(btasset PUBLIC "-sUSE_ZLIB=1")
    target_link_options(btasset PUBLIC "-sUSE_ZLIB=1")
else()
    find_package(ZLIB REQUIRED)
    target_link_libraries(btasset PUBLIC ZLIB::ZLIB)
endif()

if(NOT EMSCRIPTEN)
    enable_testing()

    add_executable(bt_asset "${BT_ROOT}/tools/bt_asset.c")
    target_link_libraries(bt_asset PRIVATE btasset)
    set_target_properties(bt_asset PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")

    add_executable(test_btasset "${BT_ROOT}/tests/test_btasset.c")
    target_link_libraries(test_btasset PRIVATE btasset)
    set_target_properties(test_btasset PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME btasset COMMAND test_btasset)
endif()

# --- gbi decoder ------------------------------------------------------------
add_library(gbidecode STATIC "${BT_ROOT}/src/gbi_decode.c")
target_include_directories(gbidecode PUBLIC "${BT_ROOT}/include")
# DEC-96: gbi_texgen_st uses sqrtf/acosf/lrintf.
target_link_libraries(gbidecode PUBLIC m)

if(NOT EMSCRIPTEN)
    enable_testing()
    add_executable(test_gbi "${BT_ROOT}/tests/test_gbi.c")
    target_link_libraries(test_gbi PRIVATE gbidecode)
    target_include_directories(test_gbi PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_gbi PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME gbi COMMAND test_gbi)

    # A2: the same list in a big-endian image and in the recomp word-swapped
    # layout decodes identically; out-of-range reads and errors.
    add_executable(test_gbi_swap "${BT_ROOT}/tests/test_gbi_swap.c")
    target_link_libraries(test_gbi_swap PRIVATE gbidecode)
    target_include_directories(test_gbi_swap PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_gbi_swap PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME gbi_swap COMMAND test_gbi_swap)

    # DEC-96: G_TEXTURE_GEN matches GLideN64's gSPProcessVertex formula.
    add_executable(test_texgen "${BT_ROOT}/tests/test_texgen.c")
    target_link_libraries(test_texgen PRIVATE gbidecode)
    target_include_directories(test_texgen PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_texgen PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME texgen COMMAND test_texgen)

    add_executable(bt_census "${BT_ROOT}/tools/bt_census.c")
    target_link_libraries(bt_census PRIVATE gbidecode btasset)
    target_include_directories(bt_census PRIVATE "${BT_ROOT}/include")
    set_target_properties(bt_census PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
endif()

# --- modelbin (T7): ModelBin parser and geo-layout walker -------------------
add_library(modelbin STATIC "${BT_ROOT}/src/modelbin.c")
target_include_directories(modelbin PUBLIC "${BT_ROOT}/include")

# --- btmesh (DEC-94): versioned offline mesh container ----------------------
add_library(btmesh STATIC "${BT_ROOT}/src/btmesh.c" "${BT_ROOT}/src/btmesh_cache.c")
target_include_directories(btmesh PUBLIC "${BT_ROOT}/include")

# --- btmeshbuild (DEC-94): decoded triangles to BTMESH, viewer grouping -----
add_library(btmeshbuild STATIC "${BT_ROOT}/src/btmesh_build.c")
target_link_libraries(btmeshbuild PUBLIC btmesh material gbidecode)
target_include_directories(btmeshbuild PUBLIC "${BT_ROOT}/include")

if(NOT EMSCRIPTEN)
    enable_testing()

    add_executable(test_modelbin "${BT_ROOT}/tests/test_modelbin.c")
    target_link_libraries(test_modelbin PRIVATE modelbin)
    target_include_directories(test_modelbin PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_modelbin PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME modelbin COMMAND test_modelbin)
endif()

# --- texkey + texdump (DEC-88): the texture export --------------------------
# The key the renderer will look replacements up by (src/texkey.c) and the
# export's shared helpers (src/texdump.c) are portable C99 libraries; the tool
# itself is native-only (it writes PNGs and walks the ROM), so neither the tool
# nor its test enters the web build.
add_library(texkey STATIC "${BT_ROOT}/src/texkey.c")
target_include_directories(texkey PUBLIC "${BT_ROOT}/include")

# --- texpack (DEC-107): replacement textures from a pack folder ---------------
# manifest.json + tex/*.png keyed by bt_texkey. Portable C99 (stb_image reads
# the PNGs), so it enters the web build too; loading a pack from the Emscripten
# FS is later work. bt_texpack_load/free are the API.
add_library(texpack STATIC "${BT_ROOT}/src/texpack.c")
target_link_libraries(texpack PUBLIC texkey)
target_include_directories(texpack PUBLIC "${BT_ROOT}/include")
target_include_directories(texpack PRIVATE "${BT_ROOT}/third_party/stb")
if(NOT EMSCRIPTEN)
    target_link_libraries(texpack PUBLIC m)
endif()

add_library(texdump STATIC "${BT_ROOT}/src/texdump.c")
target_link_libraries(texdump PUBLIC texdec)
target_include_directories(texdump PUBLIC "${BT_ROOT}/include")

# DEC-103: the UI export's parsers (sprite ImageStruct, font glyph sheets) -
# portable C99, so the test runs without the tool's PNG/ROM machinery.
add_library(uidump STATIC "${BT_ROOT}/src/uidump.c")
target_link_libraries(uidump PUBLIC texdec)
target_include_directories(uidump PUBLIC "${BT_ROOT}/include")

if(NOT EMSCRIPTEN)
    enable_testing()

    add_executable(test_texdump
        "${BT_ROOT}/tests/test_texdump.c"
        "${BT_ROOT}/third_party/stb/stb_image_write.h")
    target_link_libraries(test_texdump PRIVATE texdump texkey)
    target_include_directories(test_texdump PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    set_target_properties(test_texdump PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME texdump COMMAND test_texdump)

    # DEC-107: the pack loader (pure) and the material path's pack hit.
    add_executable(test_texpack "${BT_ROOT}/tests/test_texpack.c"
        "${BT_ROOT}/third_party/stb/stb_image_write.h")
    target_link_libraries(test_texpack PRIVATE texpack)
    target_include_directories(test_texpack PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    set_target_properties(test_texpack PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME texpack COMMAND test_texpack)

    # The same, through material_get_texture_reason: key match, CI bypass,
    # miss-with-pack and no-pack fallback. Needs a GL backend (bt_tex_create),
    # so it uses the test_gfx_render EGL recipe.
    add_executable(test_texpack_material "${BT_ROOT}/tests/test_texpack_material.c"
        "${BT_ROOT}/third_party/stb/stb_image_write.h")
    target_link_libraries(test_texpack_material PRIVATE material)
    target_include_directories(test_texpack_material PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_texpack_material PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_texpack_material PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME texpack_material COMMAND test_texpack_material)

    # bt_texdump: walks the ROM's model display lists and writes one PNG per
    # unique (texels, palette) key plus manifest.json. No GPU, no EGL.
    add_executable(bt_texdump "${BT_ROOT}/tools/bt_texdump.c")
    target_link_libraries(bt_texdump PRIVATE
        texkey texdump modelbin gbidecode btasset material texdec)
    target_include_directories(bt_texdump PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    # material.c pulls in btgfx (BtTex), which is built against EGL and GL; the
    # tool itself never opens a display.
    target_link_libraries(bt_texdump PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(bt_texdump PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")

    # DEC-103: uidump is bt_texdump's UI sibling - the pure parsers of the
    # type-7 sprite ImageStruct and the type-8 font glyph sheets, plus their
    # census's reason names. No ROM, no GPU, no PNGs.
    add_executable(test_uidump "${BT_ROOT}/tests/test_uidump.c")
    target_link_libraries(test_uidump PRIVATE uidump texdec)
    target_include_directories(test_uidump PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_uidump PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME uidump COMMAND test_uidump)

    # bt_uidump: walks every type-7 sprite frame and every type-8 font glyph
    # sheet and writes one PNG per unique key plus manifest.json ("class":"ui").
    # Same recipe as bt_texdump: no GPU, no EGL of its own.
    add_executable(bt_uidump "${BT_ROOT}/tools/bt_uidump.c")
    target_link_libraries(bt_uidump PRIVATE
        uidump texkey texdump gbidecode btasset material texdec)
    target_include_directories(bt_uidump PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    target_link_libraries(bt_uidump PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(bt_uidump PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
endif()

# --- material (A2): shared material model for the viewer and bt_frame -------
add_library(material STATIC "${BT_ROOT}/src/material.c" "${BT_ROOT}/src/btmesh_resident.c")
target_link_libraries(material PUBLIC btgfx texdec gbidecode texpack modelbin)
target_include_directories(material PUBLIC "${BT_ROOT}/include")

if(NOT EMSCRIPTEN)
    add_executable(test_btmesh "${BT_ROOT}/tests/test_btmesh.c")
    target_link_libraries(test_btmesh PRIVATE btmesh)
    set_target_properties(test_btmesh PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME btmesh COMMAND test_btmesh)
    # Phase C: the asset-id cache loads <assetId>.btm files from a folder.
    add_executable(test_btmesh_cache "${BT_ROOT}/tests/test_btmesh_cache.c")
    target_link_libraries(test_btmesh_cache PRIVATE btmesh)
    set_target_properties(test_btmesh_cache PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME btmesh_cache COMMAND test_btmesh_cache)
    add_executable(bt_convert "${BT_ROOT}/tools/bt_convert.c")
    target_link_libraries(bt_convert PRIVATE btmesh btmeshbuild btasset modelbin gbidecode material)
    target_include_directories(bt_convert PRIVATE "${BT_ROOT}/include")
    set_target_properties(bt_convert PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    # DEC-94: a hand-built display list through the decoder and the builder,
    # then back through btmesh_load.
    add_executable(test_btmesh_convert "${BT_ROOT}/tests/test_btmesh_convert.c")
    target_link_libraries(test_btmesh_convert PRIVATE btmesh btmeshbuild gbidecode material)
    target_include_directories(test_btmesh_convert PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_btmesh_convert PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME btmesh_convert COMMAND test_btmesh_convert)

    add_executable(test_btmesh_resident "${BT_ROOT}/tests/test_btmesh_resident.c")
    target_link_libraries(test_btmesh_resident PRIVATE material modelbin)
    target_include_directories(test_btmesh_resident PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_btmesh_resident PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_btmesh_resident PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME btmesh_resident COMMAND test_btmesh_resident)
endif()

# --- bt_frame (A2): the frame path between gbi_decode and bt_gfx -----------
# frame.c routes the decoder callbacks; the three stub files are owned by
# A3 (geom), A4 (rdp) and A5 (material) and change without touching frame.c.
add_library(btframe STATIC
    "${BT_ROOT}/src/bt_record.c"
    "${BT_ROOT}/src/frame.c"
    "${BT_ROOT}/src/frame_geom.c"
    "${BT_ROOT}/src/frame_rdp.c"
    "${BT_ROOT}/src/frame_material.c")
target_link_libraries(btframe PUBLIC gbidecode material btgfx texdec btmesh)
target_include_directories(btframe PUBLIC "${BT_ROOT}/include")
target_include_directories(btframe PRIVATE "${BT_ROOT}/src")

if(NOT EMSCRIPTEN)
    enable_testing()
    # Runs bt_frame_draw_task on a synthetic list: triangle, FILLRECT, TEXRECT,
    # SETCIMG and a SETZIMG, and checks the stats.
    add_executable(test_frame "${BT_ROOT}/tests/test_frame.c")
    target_link_libraries(test_frame PRIVATE btframe)
    target_include_directories(test_frame PRIVATE "${BT_ROOT}/include" "${BT_ROOT}/src")
    set_target_properties(test_frame PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame COMMAND test_frame)

    add_executable(test_marker "${BT_ROOT}/tests/test_marker.c")
    target_link_libraries(test_marker PRIVATE btframe)
    target_include_directories(test_marker PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_marker PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME marker COMMAND test_marker)
    # DEC-100: the internal resolution scale. Same synthetic list at scale 2 and
    # scale 1: a FILLRECT (10,10)-(20,20) covers physical (20,20)-(40,40) at
    # scale 2, the target is physically 640x480, the frame-buffer readback still
    # writes N64-size pixels (box filter), and scale 1 is unchanged. Needs EGL
    # (bt_gfx) like test_frame_geom.
    add_executable(test_frame_scale "${BT_ROOT}/tests/test_frame_scale.c")
    target_link_libraries(test_frame_scale PRIVATE btframe gbidecode)
    target_include_directories(test_frame_scale PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_scale PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_scale PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_scale COMMAND test_frame_scale)

    # DEC-112: a BT_REC_FILL marker queues the same fill as the GBI
    # SETFILLCOLOR + FILLRECT pair: same stats (fillrects 0 + hostFills 1 vs
    # fillrects 1 + hostFills 0) and a byte-identical readback of the target.
    # Needs EGL (bt_gfx) like test_frame_scale.
    add_executable(test_frame_fill "${BT_ROOT}/tests/test_frame_fill.c")
    target_link_libraries(test_frame_fill PRIVATE btframe gbidecode)
    target_include_directories(test_frame_fill PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_fill PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_fill PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_fill COMMAND test_frame_fill)

    # Phase C (C3b): a BT_REC_MESH marker draws the cached mesh's submeshes for
    # the display list that follows it and skips that G_DL; without a mesh (or
    # without an entry for the DL index) the G_DL decodes as before. Needs EGL
    # (bt_gfx) like test_frame_fill; btmesh_cache_put is the test hook.
    add_executable(test_frame_mesh "${BT_ROOT}/tests/test_frame_mesh.c")
    target_link_libraries(test_frame_mesh PRIVATE btframe gbidecode btmesh)
    target_include_directories(test_frame_mesh PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_mesh PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_mesh PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_mesh COMMAND test_frame_mesh)

    # A5: the GbiState -> BtMaterial cache. Opens its own EGL context (same
    # recipe as test_gfx_render) because bt_material_create needs the backend.
    add_executable(test_frame_material "${BT_ROOT}/tests/test_frame_material.c")
    target_link_libraries(test_frame_material PRIVATE btframe)
    target_include_directories(test_frame_material PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_material PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_material PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_material COMMAND test_frame_material)

    # DEC-130: the frame texture cache in a long session (the live page).
    add_executable(test_frame_texcache "${BT_ROOT}/tests/test_frame_texcache.c")
    target_link_libraries(test_frame_texcache PRIVATE btframe)
    target_include_directories(test_frame_texcache PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_texcache PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_texcache PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_texcache COMMAND test_frame_texcache)

    # DEC-87: the material trace's two pure helpers. material_combiner_uses_texel
    # must agree with the eight named model combiners; material_get_texture_reason
    # must report the right BT_TEXREASON_* for every early return. No GL needed
    # (a missing backend only turns the last check's "ok" into "gpu").
    add_executable(test_material_reason "${BT_ROOT}/tests/test_material_reason.c")
    target_link_libraries(test_material_reason PRIVATE material)
    target_include_directories(test_material_reason PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_material_reason PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME material_reason COMMAND test_material_reason)

    # DEC-87: the tile rules. material_resolve_tile must refuse a load tile
    # whose fmt or siz disagrees with the render tile's (the fmt-only variant
    # made four models empty), and the decoder must turn G_LOADBLOCK's dxt into
    # the tile's line field (the inverse of gbi.h's CALC_DXT).
    add_executable(test_material_tile "${BT_ROOT}/tests/test_material_tile.c")
    target_link_libraries(test_material_tile PRIVATE material gbidecode)
    target_include_directories(test_material_tile PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_material_tile PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME material_tile COMMAND test_material_tile)

    # DEC-132: the TEXEL1 tile. tile + 1 must resolve through the decoder's
    # TMEM load map (the intro text loads a gradient and a glyph through the
    # same load tile), and the mip template must chain tiles 3 and 4 for the
    # LOD combiner.
    add_executable(test_tex1 "${BT_ROOT}/tests/test_tex1.c")
    target_link_libraries(test_tex1 PRIVATE material gbidecode)
    target_include_directories(test_tex1 PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_tex1 PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME tex1 COMMAND test_tex1)

    # DEC-124: per-axis tile wrap (clamp / mask-wrap / mirror). Checks the CPU
    # twin of the shader's clampWrapMirror and the per-axis state material_build
    # carries, for a cms=0/cmt=2 key (S repeat, T clamp) - the case bt used to
    # render with one sampler on both axes.
    add_executable(test_wrap "${BT_ROOT}/tests/test_wrap.c")
    target_link_libraries(test_wrap PRIVATE material)
    target_include_directories(test_wrap PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_wrap PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME wrap COMMAND test_wrap)

    # A3: triangles through bt_frame, drawn and read back. DEC-85 extends it
    # with the matrix-in-time lists (A/B swapped, none) and the out-of-range
    # vertex matrix driven directly through frame_geom_tri.
    add_executable(test_frame_geom "${BT_ROOT}/tests/test_frame_geom.c")
    target_link_libraries(test_frame_geom PRIVATE btframe gbidecode)
    target_include_directories(test_frame_geom PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_geom PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_geom PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_geom COMMAND test_frame_geom)

    # DEC-85 edge case: a vertex whose load-time matrix index is out of range
    # (fabricated; the decoder clamps its own indices). The live matrix must be
    # used, an error counted, nothing crashing.
    add_executable(test_frame_geom_edge "${BT_ROOT}/tests/test_frame_geom_edge.c")
    target_link_libraries(test_frame_geom_edge PRIVATE btframe gbidecode)
    target_include_directories(test_frame_geom_edge PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_geom_edge PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_geom_edge PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_geom_edge COMMAND test_frame_geom_edge)

    # DEC-123: draw order and colour-image routing. A rectangle decoded after a
    # triangle in the same task must end up on top of it (triangles are batched
    # until flush time; frame.c flushes before every rectangle), and a batch
    # must be drawn into the colour image its triangles decoded under (frame_geom
    # records each batch's colorAddr, flush_task rebinds it through
    # frame_rdp_bind_color). Needs EGL (bt_gfx) like test_frame_geom.
    add_executable(test_frame_draworder "${BT_ROOT}/tests/test_frame_draworder.c")
    target_link_libraries(test_frame_draworder PRIVATE btframe gbidecode)
    target_include_directories(test_frame_draworder PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_draworder PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_draworder PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_draworder COMMAND test_frame_draworder)

    # DEC-123 Fix B: the scissor maps 1:1 to the colour image's dimensions, so
    # content reaches column 303 and the image's last row (the backend used to
    # scale gDP.scissor against the 320-wide frame and clip everything past
    # column 288). Needs EGL (bt_gfx) like test_frame_geom.
    add_executable(test_frame_imgwidth "${BT_ROOT}/tests/test_frame_imgwidth.c")
    target_link_libraries(test_frame_imgwidth PRIVATE btframe gbidecode)
    target_include_directories(test_frame_imgwidth PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    target_link_libraries(test_frame_imgwidth PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(test_frame_imgwidth PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME frame_imgwidth COMMAND test_frame_imgwidth)
endif()

# --- cap_matrix (DEC-121): the model-oracle capture's matrix writer ---------
# The 64-byte N64 Mtx encoder and the capture camera, split out of bt_view so a
# ctest can round-trip them without a ROM. Pure math, no GPU.
add_library(cap_matrix STATIC "${BT_ROOT}/src/cap_matrix.c")
target_include_directories(cap_matrix PUBLIC "${BT_ROOT}/include")
target_link_libraries(cap_matrix PUBLIC m)

if(NOT EMSCRIPTEN)
    # DEC-121: a capture-style matrix (eye 111518 away) must fit 16.16 and
    # round-trip through both readers; the old writer wrapped to -32768.
    add_executable(test_cap_matrix "${BT_ROOT}/tests/test_cap_matrix.c")
    target_link_libraries(test_cap_matrix PRIVATE cap_matrix)
    target_include_directories(test_cap_matrix PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_cap_matrix PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME cap_matrix COMMAND test_cap_matrix)
endif()

# --- view_state (DEC-129): the RDP state the game sets before a model ------
# The viewer's preamble (texture filter, cycle type, colours, render mode),
# split out of bt_view so a ctest can decode it without a ROM or a GPU.
add_library(viewstate STATIC "${BT_ROOT}/src/view_state.c")
target_include_directories(viewstate PUBLIC "${BT_ROOT}/include")
# DEC-129: vs_texgen_view calls gbi_texgen_st.
target_link_libraries(viewstate PUBLIC gbidecode)

if(NOT EMSCRIPTEN)
    add_executable(test_view_state "${BT_ROOT}/tests/test_view_state.c")
    target_link_libraries(test_view_state PRIVATE viewstate gbidecode)
    target_include_directories(test_view_state PRIVATE "${BT_ROOT}/include")
    set_target_properties(test_view_state PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    add_test(NAME view_state COMMAND test_view_state)
endif()

# --- bt_view (T7): the model viewer -----------------------------------------
if(NOT EMSCRIPTEN)
    add_executable(bt_view "${BT_ROOT}/tools/bt_view.c")
    target_link_libraries(bt_view PRIVATE btgfx material modelbin gbidecode btasset texdec btmesh cap_matrix viewstate)
    target_include_directories(bt_view PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    target_link_libraries(bt_view PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(bt_view PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")

    # DEC-130: which capture tasks bt_replay draws (tools/replay_events.h).
    add_executable(test_replay_events "${BT_ROOT}/tests/test_replay_events.c")
    target_include_directories(test_replay_events PRIVATE "${BT_ROOT}/tools")
    set_target_properties(test_replay_events PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_ROOT}/build/native")
    add_test(NAME replay_events COMMAND test_replay_events)

    # A3: replay a web-port RDRAM capture through bt_frame, to PNG and stats.
    add_executable(bt_replay "${BT_ROOT}/tools/bt_replay.c")
    target_link_libraries(bt_replay PRIVATE btframe)
    target_include_directories(bt_replay PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL"
        "${BT_ROOT}/third_party/stb")
    target_link_libraries(bt_replay PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
    set_target_properties(bt_replay PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
else()
    # The same source, built for the page: bt_viewer_start/load/render are the
    # entry points web/viewer.html calls.
    add_executable(bt_viewer "${BT_ROOT}/tools/bt_view.c")
    target_link_libraries(bt_viewer PRIVATE btgfx material modelbin gbidecode btasset texdec viewstate)
    target_include_directories(bt_viewer PRIVATE
        "${BT_ROOT}/include"
        "${BT_ROOT}/src"
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/stb")
    target_link_options(bt_viewer PRIVATE
        "-sMIN_WEBGL_VERSION=2"
        "-sMAX_WEBGL_VERSION=2"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sSTACK_SIZE=1048576"
        "-sEXPORTED_FUNCTIONS=['_bt_viewer_start','_bt_viewer_load','_bt_viewer_render','_bt_viewer_status','_bt_viewer_asset_count','_bt_viewer_asset_info','_malloc','_free']"
        "-sEXPORTED_RUNTIME_METHODS=['ccall','cwrap','UTF8ToString','HEAPU8']")
    set_target_properties(bt_viewer PROPERTIES
        SUFFIX ".js"
        RUNTIME_OUTPUT_DIRECTORY "${BT_ROOT}/build/web")
endif()

# --- bt_smoke ---------------------------------------------------------------
if(EMSCRIPTEN)
    set(BT_SMOKE_SOURCES "${BT_ROOT}/tools/bt_smoke.c"
        "${BT_ROOT}/src/sokol_impl.c")
else()
    set(BT_SMOKE_SOURCES
        "${BT_ROOT}/tools/bt_smoke.c"
        "${BT_ROOT}/src/sokol_impl.c"
        "${BT_ROOT}/src/gl_readback.c")
endif()

add_executable(bt_smoke ${BT_SMOKE_SOURCES} "${BT_GEN}/smoke_shader.h")
add_dependencies(bt_smoke bt_shaders)
target_include_directories(bt_smoke PRIVATE
    "${BT_ROOT}/src"
    "${BT_ROOT}/include"
    "${BT_ROOT}/third_party"
    "${BT_ROOT}/third_party/stb"
    "${BT_GEN}")

if(EMSCRIPTEN)
    target_link_options(bt_smoke PRIVATE
        "-sMIN_WEBGL_VERSION=2"
        "-sMAX_WEBGL_VERSION=2"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXPORTED_FUNCTIONS=['_bt_smoke_init']"
        "-sEXPORTED_RUNTIME_METHODS=['ccall']")
    set_target_properties(bt_smoke PROPERTIES
        SUFFIX ".js"
        RUNTIME_OUTPUT_DIRECTORY "${BT_ROOT}/build/web")
else()
    target_include_directories(bt_smoke PRIVATE
        "${BT_ROOT}/third_party"
        "${BT_ROOT}/third_party/GL")
    set_target_properties(bt_smoke PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${BT_OUT_DIR}")
    # Link the runtime libraries by full soname (no -dev packages / .so symlinks).
    target_link_libraries(bt_smoke PRIVATE
        "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
        "/usr/lib/x86_64-linux-gnu/libGL.so.1"
        m)
endif()
