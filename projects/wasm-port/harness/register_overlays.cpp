// Registers the recompiled game's code sections with librecomp's overlay system.
// The generated table lives in RecompiledFuncs/recomp_overlays.inl (N64Recomp
// output), which defines `section_table`, `num_sections` and
// `overlay_sections_by_index` as file-static objects, so it has to be included
// from exactly one translation unit.

#include "recomp.h"

#include "librecomp/overlays.hpp"

// Pull in the generated tables.
#include "recomp_overlays.inl"

void register_bt_overlays() {
    recomp::overlays::overlay_section_table_data_t sections{
        .code_sections = section_table,
        .num_code_sections = ARRLEN(section_table),
        .total_num_sections = num_sections,
    };

    recomp::overlays::overlays_by_index_t overlays{
        .table = overlay_sections_by_index,
        .len = ARRLEN(overlay_sections_by_index),
    };

    recomp::overlays::register_overlays(sections, overlays);
}
