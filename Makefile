SHELL := /bin/bash
PYTHON ?= python3
CLANG ?= clang
LLD := ld.lld
OBJCOPY := llvm-objcopy
BASEROM ?= baserom.jp.exe
BUILD := build/jp
EXPECTED_SHA := 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401
ASM_SRCS := $(shell find asm/jp -type f -name '*.s' | sort)
ASM_OBJS := $(patsubst asm/jp/%.s,$(BUILD)/%.o,$(ASM_SRCS))
MATCH_C_SRCS := $(shell find src/matching -type f -name '*.c' 2>/dev/null | sort)
MATCH_C_OBJS := $(patsubst src/matching/%.c,$(BUILD)/matching/%.o,$(MATCH_C_SRCS))
MATCH_CFLAGS := --target=mipsel-none-elf -std=c99 -O2 -mips1 -mabi=32 -G0 -ffreestanding -fno-builtin -fomit-frame-pointer -ffunction-sections -fdata-sections -Iinclude

.PHONY: all setup verify progress catalog clean candidate-check compiler-sweep
all: verify

setup:
	@test -f "$(BASEROM)" || (echo "Missing $(BASEROM). Run: make setup BASEROM=/path/to/P69.EXE"; exit 1)
	@if [ "$(BASEROM)" != "baserom.jp.exe" ]; then cp "$(BASEROM)" baserom.jp.exe; fi
	@$(PYTHON) tools/psxexe.py extract baserom.jp.exe $(BUILD)
	@$(PYTHON) tools/gen_layout.py config/jp_layout.csv $(BUILD)/payload.bin $(BUILD)

$(BUILD)/header.bin $(BUILD)/payload.bin: baserom.jp.exe
	@$(PYTHON) tools/psxexe.py extract $< $(BUILD)

$(BUILD)/generated.ld $(BUILD)/generated_blobs.s: config/jp_layout.csv $(BUILD)/payload.bin tools/gen_layout.py
	@$(PYTHON) tools/gen_layout.py config/jp_layout.csv $(BUILD)/payload.bin $(BUILD)

$(BUILD)/generated_blobs.o: $(BUILD)/generated_blobs.s
	$(CLANG) --target=mipsel-none-elf -c $< -o $@

$(BUILD)/%.o: asm/jp/%.s
	@mkdir -p $(@D)
	$(CLANG) --target=mipsel-none-elf -c $< -o $@

# This one retail routine needs its store kept before jr rather than moved into
# the return delay slot.  Scope the backend switch to SetInitPadFlag only.
$(BUILD)/matching/psyq/SetInitPadFlag.o: MATCH_CFLAGS += -mllvm -disable-mips-delay-filler
$(BUILD)/matching/psyq/auto_leaf_80069ff8.o: MATCH_CFLAGS += -mllvm -disable-mips-delay-filler
$(BUILD)/matching/psyq/auto_leaf_8007d770.o: MATCH_CFLAGS += -mllvm -disable-mips-delay-filler
$(BUILD)/matching/psyq/SsSetStereo.o: MATCH_CFLAGS += -mllvm -disable-mips-delay-filler

GP_MATCH_C_OBJS := \
	$(BUILD)/matching/gp_leaf_c/player_starts_reset.o \
	$(BUILD)/matching/gp_leaf_c/func_80032F84.o \
	$(BUILD)/matching/gp_leaf_c/auto_leaf_80045064.o \
	$(BUILD)/matching/gp_leaf_c/auto_leaf_800472fc.o \
	$(BUILD)/matching/gp_leaf_c/auto_leaf_80047398.o \
	$(BUILD)/matching/gp_leaf_c/auto_leaf_80059070.o \
	$(BUILD)/matching/gp_leaf_c/evt_handler_067.o \
	$(BUILD)/matching/gp_leaf_c/evt_handler_068.o
$(GP_MATCH_C_OBJS): MATCH_CFLAGS += -G8 -mno-abicalls -mllvm -disable-mips-delay-filler

$(BUILD)/matching/%.o: src/matching/%.c
	@mkdir -p $(@D)
	$(CLANG) $(MATCH_CFLAGS) -c $< -o $@

$(BUILD)/hybrid.elf: $(BUILD)/generated_blobs.o $(ASM_OBJS) $(MATCH_C_OBJS) $(BUILD)/generated.ld
	$(LLD) -m elf32ltsmip -T $(BUILD)/generated.ld -Map=$(BUILD)/hybrid.map $(BUILD)/generated_blobs.o $(ASM_OBJS) $(MATCH_C_OBJS) -o $@

$(BUILD)/image.bin: $(BUILD)/hybrid.elf
	$(OBJCOPY) -O binary --only-section=.image $< $@

$(BUILD)/P69.EXE: $(BUILD)/header.bin $(BUILD)/image.bin
	$(PYTHON) tools/psxexe.py pack $(BUILD)/header.bin $(BUILD)/image.bin $@

verify: $(BUILD)/P69.EXE
	$(PYTHON) tools/verify.py $< $(EXPECTED_SHA)

progress:
	@$(PYTHON) tools/progress.py

catalog: $(BUILD)/hybrid.elf
	@$(PYTHON) tools/gen_function_catalog.py

candidate-check:
	@mkdir -p $(BUILD)/candidates
	@set -e; for f in src/decomp_candidates/*.c; do \
	  n=$$(basename $$f .c); \
	  echo "CC(candidate) $$f"; \
	  $(CLANG) --target=mipsel-none-elf -std=c99 -O2 -mips1 -mabi=32 -G0 -ffreestanding -fno-builtin -fomit-frame-pointer -Iinclude -S $$f -o $(BUILD)/candidates/$$n.s; \
	done
	@echo "Candidate C compile-check complete; candidates are not part of the matching build."

compiler-sweep:
	@$(PYTHON) tools/compiler_sweep.py

clean:
	rm -rf build

# Pass 25 store-only leaves: keep retail's explicit nop return delay slot.
$(BUILD)/matching/pass25/store_leaves.o: MATCH_CFLAGS += -mllvm -disable-mips-delay-filler

# Pass 25: retail keeps the otherwise-empty 32-byte local frame at -O0.
$(BUILD)/matching/pass25/func_80049974.o: MATCH_CFLAGS += -O0

# Pass 31 historical Psy-Q/GCC 2.7.2 matching C.
# CC1PSX points to gcc-2.7.2-psx/cc1. QEMU_I386 is optional on hosts that
# can execute the 32-bit static compiler directly.
CC1PSX ?= cc1
QEMU_I386 ?=
GCC272_C_SRCS := $(shell find src/matching/gcc272 -type f -name '*.c' 2>/dev/null | sort)
GCC272_C_OBJS := $(patsubst src/matching/gcc272/%.c,$(BUILD)/matching/gcc272/%.o,$(GCC272_C_SRCS))
GCC272_RELOC_SECTIONS := evt_var_set evt_var_add weapon_unlock_slot evt_var_threshold evt_var_inc_threshold
GCC272_ASPSX_INDEXED_SECTIONS := evt_var_threshold
$(BUILD)/matching/gcc272/%.o: src/matching/gcc272/%.c tools/cc1psx_compile.py
	@mkdir -p $(@D)
	$(PYTHON) tools/cc1psx_compile.py --cc1 "$(CC1PSX)" $(if $(QEMU_I386),--qemu "$(QEMU_I386)",) --clang "$(CLANG)" --objcopy "$(OBJCOPY)" --include include --section "$*" --layout config/jp_layout.csv $(if $(filter $*,$(GCC272_RELOC_SECTIONS)),--preserve-relocs,) $(if $(filter $*,$(GCC272_ASPSX_INDEXED_SECTIONS)),--aspsx-indexed-symbols,) -o "$@" "$<"

$(BUILD)/hybrid.elf: $(GCC272_C_OBJS)
