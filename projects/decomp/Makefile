# NONMATCHING=1 builds a ROM from the C fallbacks of unmatched functions instead
# of the original assembly, and skips the `check` (byte-compare) step.
NONMATCHING ?= 0

ifeq ($(NONMATCHING),1)
  BUILD_ROOT := build/us-nm
  LD_SCRIPT  := banjotooie_nm.ld
  NM_CPPFLAGS := -DNONMATCHING
else
  BUILD_ROOT := build/us
  LD_SCRIPT  := banjotooie.ld
  NM_CPPFLAGS :=
endif

# The web port boots the decompressed ROM, so a NONMATCHING build must patch the
# CRC values in it as well as in the compressed ROM.  The matching build does not
# pass the flag, so it writes the CRC values to the compressed ROM only, as before.
ifeq ($(NONMATCHING),1)
  ROM_CRC_FLAGS := --patch-decompressed-crc
else
  ROM_CRC_FLAGS :=
endif

# Sources that must be built without -DNONMATCHING even in a NONMATCHING build
# (their C does not compile yet, or its fallback is known to break the boot).
# One path per line, relative to the repo root, e.g. src/core2/1EE4270.c
NM_EXCLUDE_FILE := config/nonmatching_exclude.txt
NM_EXCLUDE      := $(shell grep -v '^[[:space:]]*\(#\|$$\)' $(NM_EXCLUDE_FILE) 2>/dev/null)

LD_SCRIPT_SRC        := banjotooie.ld
SPLAT_YAML           := config/baserom.us.yaml
LD_CONFIG_ARGS       := config/overlays.us.toml
NM_LD_TOOL           := tools/nm_ld_script.py
ELF                  := $(BUILD_ROOT)/banjotooie_decompressed.elf
UNCOMPRESSED_ROM     := $(ELF:.elf=.z64)
DECOMPRESSED_BASEROM := decompressed.us.z64
ROM                  := $(BUILD_ROOT)/banjotooie.z64
BASEROM              := baserom.us.z64
ULTRALIB_VERSION     := J
ULTRALIB_TARGET      := libultra_rom
PYTHON3_BIN          ?= python3

SRC_ROOT     := src
ASM_ROOT     := asm
ASSETS_ROOT  := assets
NONMATCHINGS := nonmatchings

C_SRCS     := $(shell find $(SRC_ROOT) -type f -iname '*.c' 2> /dev/null)
S_SRCS     := $(shell find $(ASM_ROOT) -type f -iname "*.s" -not -path "asm/$(NONMATCHINGS)/*" 2> /dev/null)
HASM_SRCS  := $(shell find $(SRC_ROOT) -type f -iname '*.s' 2> /dev/null)
BIN_SRCS   := $(shell find $(ASSETS_ROOT) -type f -iname '*.bin' -not -iname "relocs.bin" 2> /dev/null)
OVERLAYS   := $(shell $(PYTHON3_BIN) tools/list_overlays.py config/overlays.us.toml)

C_OBJS         := $(addprefix $(BUILD_ROOT)/,$(C_SRCS:.c=.c.o))
C_EXEMPT_OBJS  := $(filter $(C_OBJS),$(addprefix $(BUILD_ROOT)/,$(NM_EXCLUDE:.c=.c.o)))
C_BUILD_DIRS   := $(sort $(dir $(C_OBJS)))
S_OBJS         := $(addprefix $(BUILD_ROOT)/,$(S_SRCS:.s=.s.o))
# NONMATCHING: data files that need rewriting before assembly are assembled from a
# filtered copy, see tools/nm_abs_filter.py.  It zeroes jump-table entries whose
# `.L` label is no longer defined (labels live in function .s files) and spells raw
# core1/core2 addresses as `symbol + offset` using the MATCHING build's map, so the
# words follow core2 when it moves.  Function pointers splat typed as `.float`
# (raw value exactly a core function symbol) become `.word <symbol>`.  Empty in the
# matching build.
NM_FILTER     := tools/nm_abs_filter.py
NM_MATCH_MAP  := build/us/banjotooie_decompressed.map
# The map is an output of the matching build; use it when it is there.
NM_MATCH_DEPS := $(wildcard $(NM_MATCH_MAP) $(NM_MATCH_MAP:.map=.elf))
ifeq ($(NONMATCHING),1)
NM_FILTER_SRCS := $(shell grep -rlE '\.word (0x80[0-9A-Fa-f]{6}|\.L[0-9A-Fa-f]{8})\b|80[0-9A-F]{6} \*/ +\.float' asm/data 2> /dev/null)
else
NM_FILTER_SRCS :=
endif
NM_FILT       := $(addprefix $(BUILD_ROOT)/,$(NM_FILTER_SRCS))
NM_FILT_OBJS  := $(addsuffix .o,$(NM_FILT))
S_BUILD_DIRS   := $(sort $(dir $(S_OBJS)))
HS_OBJS        := $(addprefix $(BUILD_ROOT)/,$(HASM_SRCS:.s=.s.o))
HS_BUILD_DIRS  := $(sort $(dir $(HS_OBJS)))
BIN_OBJS       := $(addprefix $(BUILD_ROOT)/,$(BIN_SRCS:.bin=.bin.o))
BIN_BUILD_DIRS := $(sort $(dir $(BIN_OBJS)))

OVERLAY_TABLE_SRC    := $(BUILD_ROOT)/assets/overlay_table.s
OVERLAY_SYSCALLS_SRC := $(BUILD_ROOT)/assets/overlay_syscalls.s
OVERLAY_TABLE_OBJ    := $(OVERLAY_TABLE_SRC:.s=.bin.o)
OVERLAY_SYSCALLS_OBJ := $(BUILD_ROOT)/asm/core2/overlay_syscalls.s.o
OVERLAY_HEADER_SRCS  := $(foreach ovl,$(OVERLAYS),$(BUILD_ROOT)/assets/overlays/$(ovl)/$(ovl)_header.s)
OVERLAY_HEADER_OBJS  := $(OVERLAY_HEADER_SRCS:.s=.bin.o)
PRELIM_ELF           := $(ELF:.elf=_prelim.elf)
PRELIM_LD_SCRIPT     := $(BUILD_ROOT)/$(LD_SCRIPT:.ld=_prelim.ld)

ASM_PROC_C_SRCS := $(shell grep -rl GLOBAL_ASM $(SRC_ROOT) </dev/null)
ASM_PROC_C_OBJS := $(addprefix $(BUILD_ROOT)/,$(ASM_PROC_C_SRCS:.c=.c.o))
ASM_PROC_C_DEPS := $(addprefix $(BUILD_ROOT)/,$(ASM_PROC_C_SRCS:.c=.asmproc.d))
PURE_C_OBJS     := $(filter-out $(ASM_PROC_C_OBJS),$(C_OBJS))

ULTRALIB_DIR  := lib/ultralib
ULTRALIB_LIB  := $(ULTRALIB_DIR)/build/J/libultra_rom/libultra_rom.a
ULTRALIB_CORE := $(BUILD_ROOT)/libultra_rom.a 
ULTRALIB_BOOT := $(BUILD_ROOT)/libultra_rom_boot.a 

ALL_OBJS     := $(C_OBJS) $(S_OBJS) $(HS_OBJS) $(BIN_OBJS)
BUILD_DIRS   := $(sort $(C_BUILD_DIRS) $(S_BUILD_DIRS) $(HS_BUILD_DIRS) $(BIN_BUILD_DIRS))

CC       := tools/ido/cc
AS       := mips-linux-gnu-gcc
OBJCOPY  := mips-linux-gnu-objcopy
LD       := mips-linux-gnu-ld
ASM_PROC := $(PYTHON3_BIN) tools/asm-processor/asm_processor.py

OPT_LEVEL := -O2
CFLAGS    := -w -c -Wab,-r4300_mul -non_shared -G 0 -Xcpluscomm $(OPT_LEVEL) -mips2 -woff 807
# 1E43D60.c was built unoptimised with delayed branches in the original; build that file at -g.
$(BUILD_ROOT)/src/core1/1E43D60.c.o: OPT_LEVEL := -g
$(BUILD_ROOT)/src/core1/1E43D60.c.o: CFLAGS := $(filter-out -O2,$(CFLAGS)) -g
CPPFLAGS_BASE := -I include -I $(ULTRALIB_DIR)/include -I src -DBUILD_VERSION=VERSION_$(ULTRALIB_VERSION) -D_FINALROM -DF3DEX_GBI_2
CPPFLAGS  := $(CPPFLAGS_BASE) $(NM_CPPFLAGS)
# Excluded sources are compiled for the matching build even in a NONMATCHING one.
ifneq ($(C_EXEMPT_OBJS),)
$(C_EXEMPT_OBJS): CPPFLAGS := $(CPPFLAGS_BASE)
endif
ASFLAGS   := -w -march=vr4300 -mabi=32 -mgp32 -mfp32 -mips3 -mno-abicalls -G0 -fno-pic -gdwarf -c -x assembler-with-cpp -D_LANGUAGE_ASSEMBLY
LDFLAGS   := -nostdlib -T config/undefined_syms.us.txt --build-id=none --emit-relocs --whole-archive --no-warn-mismatch
BINOFLAGS := -I binary -O elf32-tradbigmips
Z64OFLAGS := -O binary --gap-fill=0x00

ifeq ($(NONMATCHING),1)
# NONMATCHING build: build the ROM, don't compare it to the original.
all: $(ROM)
check: $(ROM)
	@printf "NONMATCHING build: check skipped\n"
else
check: $(ROM)
	@diff $(DECOMPRESSED_BASEROM) $(UNCOMPRESSED_ROM) && printf "OK\n"
endif

$(UNCOMPRESSED_ROM): $(ELF)
	$(OBJCOPY) $(Z64OFLAGS) $< $@

$(ROM) : $(UNCOMPRESSED_ROM) $(ELF)
	tools/rom_compressor $(UNCOMPRESSED_ROM) $(ELF) $(ROM) $(BASEROM) $(DECOMPRESSED_BASEROM) $(LD_CONFIG_ARGS) $(ROM_CRC_FLAGS)
	tools/n64crc $@ > /dev/null

# splat's script is generated for the matching build (build/us).  The
# NONMATCHING copy is derived from it: paths rewritten and, in every segment,
# catch-all lines for objects whose C adds a section the matching build does
# not have (see tools/nm_ld_script.py).
ifeq ($(NONMATCHING),1)
$(LD_SCRIPT): $(LD_SCRIPT_SRC) $(NM_LD_TOOL)
	$(PYTHON3_BIN) $(NM_LD_TOOL) --build-root $(BUILD_ROOT) $< $@
endif

$(PRELIM_LD_SCRIPT): $(LD_SCRIPT)
	sed 's/$(subst /,\/,$(BUILD_ROOT))\/assets\/overlay.*$$//' $< > $@

$(PRELIM_ELF): $(ALL_OBJS) $(PRELIM_LD_SCRIPT) $(OVERLAY_SYSCALLS_OBJ) $(ULTRALIB_CORE) $(ULTRALIB_BOOT)
	$(LD) -T $(PRELIM_LD_SCRIPT) -Map $(@:.elf=.map) $(LDFLAGS) $(ULTRALIB_CORE) $(ULTRALIB_BOOT) -o $@

$(ELF): $(ALL_OBJS) $(LD_SCRIPT) $(OVERLAY_SYSCALLS_OBJ) $(OVERLAY_TABLE_OBJ) $(OVERLAY_HEADER_OBJS) $(ULTRALIB_CORE) $(ULTRALIB_BOOT)
	$(LD) -T $(LD_SCRIPT) -Map $(@:.elf=.map) $(LDFLAGS) $(ULTRALIB_CORE) $(ULTRALIB_BOOT) -o $@

# A NONMATCHING build compiles C objects differently depending on the exclude list, so
# they must be rebuilt when it changes (the matching build does not read it).
ifeq ($(NONMATCHING),1)
$(C_OBJS): $(NM_EXCLUDE_FILE)
endif

$(ASM_PROC_C_OBJS): $(BUILD_ROOT)/%.c.o: %.c | $(C_BUILD_DIRS)
	$(ASM_PROC) $(OPT_LEVEL) $< > $(BUILD_ROOT)/$<
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $(BUILD_ROOT)/$< -o $@
	$(ASM_PROC) $(OPT_LEVEL) $< --post-process $@ --assembler "$(AS) $(ASFLAGS) $(CPPFLAGS)" --asm-prelude include/prelude.inc

$(PURE_C_OBJS): $(BUILD_ROOT)/%.c.o: %.c | $(C_BUILD_DIRS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(filter-out $(NM_FILT_OBJS),$(S_OBJS)): $(BUILD_ROOT)/%.s.o: %.s | $(S_BUILD_DIRS)
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@

ifneq ($(NM_FILT_OBJS),)
# Filtered copies depend on every C source (which pragmas are active) and the exclude
# list, and the absolutes on the matching build's map and ELF (symbol names/addresses).
$(NM_FILT) &: $(NM_FILTER) tools/nm_jtbl_filter.py $(NM_EXCLUDE_FILE) $(C_SRCS) $(NM_MATCH_DEPS) | $(S_BUILD_DIRS)
	$(PYTHON3_BIN) $(NM_FILTER) --map $(NM_MATCH_MAP) --exclude $(NM_EXCLUDE_FILE) --src-root $(SRC_ROOT) --out-root $(BUILD_ROOT) $(NM_FILTER_SRCS)

$(NM_FILT_OBJS): %.s.o: %.s
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@
endif

$(HS_OBJS): $(BUILD_ROOT)/%.s.o: %.s | $(HS_BUILD_DIRS)
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@

$(OVERLAY_HEADER_OBJS): $(BUILD_ROOT)/%.bin.o: $(BUILD_ROOT)/%.s
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@

$(OVERLAY_TABLE_OBJ): $(OVERLAY_TABLE_SRC)
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@

$(OVERLAY_HEADER_SRCS) $(OVERLAY_TABLE_SRC) &: $(PRELIM_ELF) config/overlays.us.toml
	tools/overlay_processor $(PRELIM_ELF) $(BUILD_ROOT)/assets $(LD_CONFIG_ARGS) > /dev/null

$(OVERLAY_SYSCALLS_OBJ): $(OVERLAY_SYSCALLS_SRC)
	$(AS) $(ASFLAGS) $(CPPFLAGS) -c $< -o $@

$(OVERLAY_SYSCALLS_SRC): config/overlays.us.toml
	tools/syscall_builder $(BUILD_ROOT)/assets config/overlays.us.toml

$(BIN_OBJS): $(BUILD_ROOT)/%.bin.o: %.bin | $(BIN_BUILD_DIRS)
	$(OBJCOPY) $(BINOFLAGS) $< $@

$(ULTRALIB_LIB):
	$(MAKE) -C $(ULTRALIB_DIR) VERSION=$(ULTRALIB_VERSION) TARGET=$(ULTRALIB_TARGET) NON_MATCHING=1

$(ULTRALIB_CORE): $(ULTRALIB_LIB)
	cp $< $@

$(ULTRALIB_BOOT): $(ULTRALIB_CORE)
	$(OBJCOPY) --prefix-symbols boot_ $< $@

$(BUILD_DIRS):
	mkdir -p $@

clean:
	find $(BUILD_ROOT) -type f -not -name '*.asmproc.d' -not -name '*.eeprom' -delete

setup:
	$(MAKE) -C $(ULTRALIB_DIR) setup NON_MATCHING=1
	$(MAKE) -C tools
	tools/rom_decompressor baserom.us.z64 decompressed.us.z64
	$(PYTHON3_BIN) tools/splat/split.py $(SPLAT_YAML)

distclean:
	rm -rf $(BUILD_ROOT) asm assets $(DECOMPRESSED_BASEROM) undefined_*_auto.us.txt $(LD_SCRIPT)
	$(MAKE) -C tools distclean
	$(MAKE) -C $(ULTRALIB_DIR) distclean

-include $(ASM_PROC_C_DEPS)

# Disable implicit rules
MAKEFLAGS += -r

# Disable built-in rules
.SUFFIXES:

# Phony targets
.PHONY: all clean check setup distclean

# Debug variable print target
print-% : ; $(info $* is a $(flavor $*) variable set to [$($*)]) @true
