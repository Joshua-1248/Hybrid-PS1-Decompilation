CC ?= gcc
PYTHON ?= python3
BASEROM ?= $(or $(firstword $(wildcard bin/game/STARTUP/P69.EXE game/STARTUP/P69.EXE bin/game/P69.EXE game/P69.EXE)),bin/game/STARTUP/P69.EXE)
BUILD ?= build/gcc
CPPFLAGS += -Isrc -Ireference -Inew
CFLAGS += -std=c11 -fwrapv -fno-strict-aliasing -Wall -Wextra
GEN := build/generated
LDLIBS ?= -lcrypto -ldl -pthread -lm
# Generated AOT code: -O1 keeps compile time moderate and runs ~real time.
GENOPT ?= -O1
SOURCES := $(wildcard $(GEN)/*.c)
OBJECTS := $(patsubst $(GEN)/%.c,$(BUILD)/%.o,$(SOURCES))
.PHONY: all generate binary clean
all: generate
	$(MAKE) binary BUILD=$(BUILD) CC=$(CC)
generate:
	$(PYTHON) tools/generate.py "$(BASEROM)"
binary: $(BUILD)/hybrid_pc
$(BUILD):
	mkdir -p $@
$(BUILD)/%.o: $(GEN)/%.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(GENOPT) -w -c $< -o $@
$(BUILD)/runtime.o: src/runtime.c src/runtime.h src/audio.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/native.o: src/native.c src/runtime.h new/native_geometry_blocks.c new/native_geometry_blocks.h $(wildcard reference/*.c) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/main.o: src/main.c src/runtime.h src/music.h src/controls.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/gpu.o: src/gpu.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 -pthread -c $< -o $@
$(BUILD)/platform.o: src/platform.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/music.o: src/music.c src/music.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
MICRO := $(addprefix $(BUILD)/,micro_0.o micro_1.o micro_2.o micro_3.o micro_dispatch.o)
DEVICES := $(BUILD)/mdec.o $(BUILD)/bootstrap.o $(BUILD)/boot_aot.o $(BUILD)/gl_primitives.o $(BUILD)/quicksave.o $(MICRO) $(BUILD)/cdrom.o $(BUILD)/disc.o $(BUILD)/audio.o $(BUILD)/bios.o $(BUILD)/bios_libc.o $(BUILD)/pad.o $(BUILD)/frontend.o $(BUILD)/machine.o $(BUILD)/krom_font.o $(BUILD)/controls.o $(BUILD)/pc_menu.o
$(BUILD)/%.o: src/%.c src/runtime.h src/disc.h src/audio.h src/pad.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/hybrid_pc: $(OBJECTS) $(BUILD)/music.o $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/main.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $^ $(LDLIBS) -o $@
clean:
	rm -rf build/gcc build/clang build/generated build/bootstrap
$(BUILD)/test_hybrid: tests/test_hybrid.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_platform: tests/test_platform.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_gpu: tests/test_gpu.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/gte.o: src/gte.c src/runtime.h src/pc_options.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/test_gte: tests/test_gte.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_raster: tests/test_raster.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_gte_cmds: tests/test_gte_cmds.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_devices: tests/test_devices.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/frontend.o: src/controls.h src/pc_menu.h src/sdl2_abi.h src/gpu_window.h new/quick_actions.h
$(BUILD)/gpu.o: src/gpu_window.h
$(BUILD)/controls.o: src/controls.h src/pc_options.h
$(BUILD)/pc_menu.o: src/controls.h src/pc_menu.h src/menu_glyphs.h
$(BUILD)/test_controls: tests/test_controls.c src/controls.c src/pc_menu.c src/controls.h src/pc_options.h src/pc_menu.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c,$^) -o $@
$(BUILD)/test_retail_input: tests/test_retail_input.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/frontend.o $(BUILD)/runtime.o $(BUILD)/gpu.o $(BUILD)/pc_menu.o: src/pc_options.h
$(BUILD)/test_options: tests/test_options.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_clock: tests/test_clock.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_clock_retail: tests/test_clock_retail.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/pc_menu.o $(BUILD)/frontend.o: src/controls.h src/pc_menu.h
$(BUILD)/test_joystick: tests/test_joystick.c src/frontend.c src/sdl2_abi.h src/controls.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/frontend.o,$(DEVICES)) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_joystick.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_menu_layout: tests/test_menu_layout.c src/pc_menu.c src/controls.c src/controls.h src/pc_menu.h src/menu_glyphs.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_menu_layout.c src/controls.c -o $@
$(BUILD)/test_r23: tests/test_r23.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r23_boot: tests/test_r23_boot.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_cdda: tests/test_cdda.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r24: tests/test_r24.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/disc.o $(BUILD)/music.o: src/wav_pcm.h
$(BUILD)/test_r25_music: tests/test_r25_music.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r25_render: tests/test_r25_render.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r25_retail_music: tests/test_r25_retail_music.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r26: tests/test_r26.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_reverb: tests/test_reverb.c src/audio.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter-out src/audio.c,$^) $(LDLIBS) -o $@

$(BUILD)/test_weapon_select: tests/test_weapon_select.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r28_parallel: tests/test_r28_parallel.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# Optional optimized AOT copies. Generated original AOT remains unchanged.
new/generated/stamp: new/generate_micro.py new/profile_hot.txt reference/jp_layout.csv $(wildcard $(GEN)/block_*.c)
	$(PYTHON) new/generate_micro.py
$(BUILD)/micro_%.o: new/generated/stamp new/micro_ops.h new/micro_dispatch.h src/runtime.h src/pc_options.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 -w -c new/generated/micro_$*.c -o $@
$(BUILD)/runtime.o: new/micro_dispatch.h new/vertical_attacks.h

$(BUILD)/test_r29: tests/test_r29.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r29_micro: tests/test_r29_micro.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/quicksave.o: new/quicksave.c new/quicksave.h src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/audio.o $(BUILD)/bios.o $(BUILD)/bios_libc.o $(BUILD)/cdrom.o $(BUILD)/gpu.o $(BUILD)/pad.o $(BUILD)/runtime.o: $(wildcard new/qs_*.h) new/quicksave.h
$(BUILD)/test_quicksave: tests/test_quicksave.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/gpu.o: new/geometry_cracks.h
$(BUILD)/test_r30_geometry: tests/test_r30_geometry.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/runtime.o $(MICRO): new/damage_indicators.h
$(BUILD)/test_r31: tests/test_r31.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R32 host-only presentation backend
$(BUILD)/frontend.o: new/renderer_sdl.h new/renderer_policy.h
$(BUILD)/controls.o $(BUILD)/pc_menu.o: new/renderer_policy.h
$(BUILD)/test_renderer: tests/test_renderer.c src/controls.c src/pc_menu.c new/renderer_policy.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c,$^) -o $@
$(BUILD)/test_renderer_sdl: tests/test_renderer_sdl.c new/renderer_sdl.h new/renderer_policy.h src/sdl2_abi.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -o $@

# R33 OpenGL compute primitives; no link-time GL dependency.
$(BUILD)/gl_primitives.o: new/gl_primitives.c new/gl_primitives.h new/gl_readback_plan.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/gpu.o: new/gl_gpu_bridge.h new/gl_dma_batch.h new/gl_primitives.h
$(BUILD)/frontend.o: new/gl_primitives.h
$(BUILD)/test_r33_gl: tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R35 same-workload quad benchmark and parity audit.
$(BUILD)/test_r35_gl: tests/test_r35_gl.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -DR35_BATCH $< $(filter %.o,$^) $(LDLIBS) -o $@

# R36 DMA2 cross-packet batching and transactional replay audit.
$(BUILD)/test_r36_dma: tests/test_r36_dma.c tests/test_r33_gl.c new/gl_readback_plan.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/gl_primitives.o: new/gl_high.inc new/gl_high_spans.h
$(BUILD)/gpu.o: new/gl_high_bridge.h
$(BUILD)/test_r37_high: tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r38_spans: tests/test_r38_spans.c new/gl_high_spans.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

$(BUILD)/runtime.o: new/movement_modifiers.h new/vertical_autoaim.h
$(MICRO): new/movement_modifiers.h
$(BUILD)/controls.o $(BUILD)/frontend.o $(BUILD)/pc_menu.o $(BUILD)/test_controls $(BUILD)/test_menu_layout: new/crosshair.h
$(BUILD)/test_r39: tests/test_r39.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R40 enhanced blend / destination-mask verification.
$(BUILD)/test_r40_blend: tests/test_r40_blend.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R41 exact enhanced input cache.
$(BUILD)/gl_primitives.o: new/gl_high_upload.h
$(BUILD)/test_r41_upload: tests/test_r41_upload.c new/gl_high_upload.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r41_cache_gl: tests/test_r41_cache_gl.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R42 tagged perspective enhanced path and exact rounding fallback.
$(BUILD)/test_r42_perspective: tests/test_r42_perspective.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R43 bounded exact enhanced result replay.
$(BUILD)/gl_primitives.o: new/gl_high_replay.h
$(BUILD)/test_r43_replay: tests/test_r43_replay.c tests/test_r37_high.c tests/test_r33_gl.c new/gl_high_replay.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r43_bench: tests/test_r43_bench.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/gl_primitives.o: new/gl_high_schedule.h
$(BUILD)/test_r44_schedule: tests/test_r44_schedule.c tests/test_r37_high.c tests/test_r33_gl.c new/gl_high_schedule.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R45 experimental bounded exact subpixel coverage.
$(BUILD)/test_r45_warp: tests/test_r45_warp.c tests/test_r42_perspective.c tests/test_r37_high.c tests/test_r33_gl.c new/gl_high_spans.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r45_plan_bench: tests/test_r45_plan_bench.c new/gl_high_spans.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

$(BUILD)/gl_primitives.o: new/gl_vram_upload.h
$(BUILD)/test_r46_upload: tests/test_r46_upload.c new/gl_vram_upload.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r46_sparse: tests/test_r46_sparse.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r47_visual: tests/test_r47_visual.c tests/test_r42_perspective.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/gpu.o: new/visual_shading.h
$(BUILD)/test_r47_shading: tests/test_r47_shading.c src/gpu.c new/visual_shading.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/gpu.o: new/visual_rows.h
$(BUILD)/gl_primitives.o: new/gl_high_mask_pack.h
$(BUILD)/test_r48_rows: tests/test_r48_rows.c src/gpu.c new/visual_rows.h new/gl_high_mask_pack.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r48_mask_bench: tests/test_r48_mask_bench.c new/gl_high_mask_pack.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r48_helpers: tests/test_r48_helpers.c new/visual_rows.h new/gl_high_mask_pack.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

# R49 exact display conversion and enhanced full-color transfer helpers.
$(BUILD)/gpu.o: new/visual_display.h
$(BUILD)/gl_primitives.o: new/gl_high_color_pairs.h
$(BUILD)/test_r49_display: tests/test_r49_display.c new/visual_display.h new/gl_high_color_pairs.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 $< -o $@

# R50 bounded affine texture band dependencies.
$(BUILD)/gl_primitives.o: new/gl_high_dependencies.h
$(BUILD)/test_r50_dependencies: tests/test_r50_dependencies.c new/gl_high_dependencies.h tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R51 bounded enhanced quad batching
$(BUILD)/gl_primitives.o: new/gl_high_pair.inc
$(BUILD)/gpu.o: new/gl_high_pair_bridge.h
$(BUILD)/test_r51_quad: tests/test_r51_quad.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r52_quad_schedule: tests/test_r52_quad_schedule.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r52_schedule_fault: tests/test_r52_schedule_fault.c tests/test_r52_quad_schedule.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R53 exact enhanced readback validation
$(BUILD)/gl_primitives.o: new/gl_high_validate.h
$(BUILD)/test_r53_validate: tests/test_r53_validate.c new/gl_high_validate.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 $< -o $@

# R54: standalone reticle capture and presentation tests (optional original MUFs).
$(BUILD)/test_r54_crosshair: tests/test_r54_crosshair.c new/crosshair.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

# R55: all geometry enhancement switches and replay may coexist with eligible quads.
$(BUILD)/test_r55_quad_options: tests/test_r55_quad_options.c tests/test_r52_quad_schedule.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/gpu.o: new/gl_high_dma_pair.h
$(BUILD)/test_r56_dma_pair: tests/test_r56_dma_pair.c tests/test_r52_quad_schedule.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@


# R57 unified per-context default policy, shared by shaders and host eligibility.
$(BUILD)/gl_primitives.o $(BUILD)/gpu.o $(BUILD)/frontend.o: new/gl_high_policy.h new/gl_primitives.h
$(BUILD)/test_r57_policy: tests/test_r57_policy.c new/gl_high_policy.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

$(BUILD)/test_r58_controls: tests/test_r58_controls.c src/controls.c src/pc_menu.c src/controls.h src/pc_menu.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c,$^) -o $@

$(BUILD)/test_r58_run: tests/test_r58_run.c tests/test_r56_dma_pair.c tests/test_r52_quad_schedule.c tests/test_r37_high.c tests/test_r33_gl.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r58_run.c $(filter %.o,$^) $(LDLIBS) -o $@

# R58 actual execution-dispatch regression for independent vertical ray and hitscan auto-aim.
$(BUILD)/test_r58_vertical_ray: tests/test_r58_vertical_ray.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r59_quick_actions: tests/test_r59_quick_actions.c src/controls.c new/quick_actions.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r59_quick_actions.c src/controls.c -o $@
$(BUILD)/runtime.o: new/player_modifiers.h
$(BUILD)/audio.o: new/xa_decode.h
$(BUILD)/test_r59_gameplay: tests/test_r59_gameplay.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r59_xa: tests/test_r59_xa.c src/disc.c new/xa_decode.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r59_xa.c src/disc.c -o $@

$(BUILD)/test_r60_audio_timing: tests/test_r60_audio_timing.c src/audio.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r60_audio_timing.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/frontend.o: new/audio_queue.h
$(BUILD)/test_r61_audio: tests/test_r61_audio.c src/audio.c new/audio_queue.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r61_audio.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/audio.o: new/qs_audio.h
$(BUILD)/test_r62_audio: tests/test_r62_audio.c src/audio.c new/qs_audio.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r62_audio.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r63_audio: tests/test_r63_audio.c src/audio.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r63_audio.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r64_guest: tests/test_r64_guest.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# Bootstrap source generation is independent of the P69 AOT generator.
BOOTROM ?= $(or $(firstword $(wildcard bin/game/SLPS_011.02 game/SLPS_011.02)),bin/game/SLPS_011.02)
build/bootstrap/boot_aot.c: new/generate_bootstrap.py tools/generate.py
	$(PYTHON) new/generate_bootstrap.py "$(BOOTROM)" $@
$(BUILD)/boot_aot.o: build/bootstrap/boot_aot.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O0 -w -c $< -o $@
$(BUILD)/bootstrap.o: new/bootstrap.c new/bootstrap.h src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@

$(BUILD)/mdec.o: new/mdec.c new/mdec.h new/mdec_state.h src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/test_r65_mdec: tests/test_r65_mdec.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r65_fmv: tests/test_r65_fmv.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/main.o $(BUILD)/runtime.o: new/bootstrap.h
$(BUILD)/platform.o $(BUILD)/quicksave.o: new/mdec.h
$(OBJECTS) $(DEVICES) $(BUILD)/main.o $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o: new/mdec_state.h

$(BUILD)/test_r67_cdda_timing: tests/test_r67_cdda_timing.c src/audio.c new/audio_queue.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r67_cdda_timing.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r67_retail_timeline: tests/test_r67_retail_timeline.c src/audio.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r67_retail_timeline.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r68_cd_stream: tests/test_r68_cd_stream.c src/cdrom.c new/qs_cdrom.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/cdrom.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r68_cd_stream.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r69_spu: tests/test_r69_spu.c src/audio.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r69_spu.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/audio.o: new/spu_volume.h
$(BUILD)/test_r70_volume: tests/test_r70_volume.c src/audio.c new/spu_volume.h new/qs_audio.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r70_volume.c $(filter %.o,$^) $(LDLIBS) -o $@

# R71 hardware Gaussian sample interpolation and legacy snapshot migration.
$(BUILD)/audio.o: new/spu_gaussian.h
$(BUILD)/test_r71_gaussian: tests/test_r71_gaussian.c src/audio.c new/spu_gaussian.h new/qs_audio.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r71_gaussian.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r71_legacy_save: tests/test_r71_legacy_save.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R72: shared PC-only preference guards.
$(BUILD)/runtime.o $(BUILD)/frontend.o $(BUILD)/quicksave.o: new/player_preferences.h
$(BUILD)/test_r72_preferences: tests/test_r72_preferences.c new/player_preferences.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c %.o,$^) $(LDLIBS) -o $@

$(BUILD)/cdrom.o: src/pc_options.h
$(BUILD)/test_r73_voice: tests/test_r73_voice.c src/audio.c new/qs_audio.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r73_voice.c $(filter %.o,$^) $(LDLIBS) -o $@

# R74: independent host draw/fog options, shared by normal and micro AOT.
$(BUILD)/runtime.o $(BUILD)/gte.o $(BUILD)/frontend.o $(BUILD)/controls.o $(BUILD)/pc_menu.o $(MICRO): new/render_distance.h
$(BUILD)/test_controls $(BUILD)/test_menu_layout: new/render_distance.h
$(BUILD)/test_r74_distance: tests/test_r74_distance.c new/render_distance.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r74_distance.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r75_fog: tests/test_r75_fog.c new/render_distance.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r75_fog.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/audio.o: new/spu_adsr.h
$(BUILD)/test_r76_adsr: tests/test_r76_adsr.c src/audio.c new/spu_adsr.h new/qs_audio.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/audio.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r76_adsr.c $(filter %.o,$^) $(LDLIBS) -o $@

# R77: selective Player Voice, including active XA and raw disc media.
$(BUILD)/cdrom.o $(BUILD)/frontend.o: new/voice_preferences.h
$(BUILD)/test_r77_voice: tests/test_r77_voice.c src/cdrom.c src/audio.c src/pc_menu.c src/disc.h src/pc_options.h new/voice_preferences.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/cdrom.o $(BUILD)/audio.o $(BUILD)/pc_menu.o,$(DEVICES))
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r77_voice.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/runtime.o $(MICRO): new/geometry_provenance.h
$(BUILD)/test_r78_cracks: tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r79_cracks: tests/test_r79_cracks.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r79_cracks.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r79_decomp: tests/test_r79_decomp.c decomp_drafts/room_emit_black_quad_8003207c.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r80_cracks: tests/test_r80_cracks.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r80_cracks.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r80_decomp: tests/test_r80_decomp.c decomp_drafts/gte_nclip_positive_80029d6c.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r81_cracks: tests/test_r81_cracks.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r81_cracks.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r81_decomp: tests/test_r81_decomp.c decomp_drafts/quad_edge_predicates.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/gte.o $(BUILD)/gpu.o $(BUILD)/runtime.o: new/geometry_projection.h
$(BUILD)/test_r82_cracks: tests/test_r82_cracks.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r82_cracks.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r82_decomp: tests/test_r82_decomp.c decomp_drafts/screen_clipped_ft4_8002fd7c.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/runtime.o: new/geometry_near_clip.h
$(BUILD)/gpu.o: new/geometry_near_raster.h
$(BUILD)/test_r83_near: tests/test_r83_near.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r83_near.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r83_decomp: tests/test_r83_decomp.c decomp_drafts/project_f4_marker_8002fa1c.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r84_flat_near: tests/test_r84_flat_near.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r84_flat_near.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r84_decomp: tests/test_r84_decomp.c decomp_drafts/project_line_f2_8002fb88.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r85_direct_near: tests/test_r85_direct_near.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r85_direct_near.c $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r85_decomp: tests/test_r85_decomp.c decomp_drafts/room_render_gte_setup_8002f7f4.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/runtime.o $(addprefix $(BUILD)/,micro_0.o micro_1.o micro_2.o micro_3.o): new/geometry_model_tags.h
$(BUILD)/test_r86_model_tags: tests/test_r86_model_tags.c tests/test_r78_cracks.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r86_model_tags.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r86_decomp: tests/test_r86_decomp.c decomp_drafts/world_line_8002e664.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R87 model clipping, quad coherence, GTE register accuracy and diagnostics.
$(BUILD)/runtime.o: new/geometry_model_cull.h
$(BUILD)/frontend.o: new/window_title.h
R87_TEST_CORE = $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
$(BUILD)/test_r87_gte_mac: tests/test_r87_gte_mac.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r87_quad_consistency: tests/test_r87_quad_consistency.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r87_model_near: tests/test_r87_model_near.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r87_model_cull: tests/test_r87_model_cull.c tests/test_r87_model_near.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r87_model_cull.c $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r87_decomp: tests/test_r87_decomp.c decomp_drafts/world_debug_label_8002e584.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r87_title: tests/test_r87_title.c src/controls.c src/pc_menu.c new/window_title.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c,$^) -o $@

# R88 exact-address projection cache shared by ordinary and optimized stores.
$(BUILD)/runtime.o $(MICRO): new/vertex_cache.h
$(BUILD)/test_r88_vertex_cache: tests/test_r88_vertex_cache.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r88_gte_depth: tests/test_r88_gte_depth.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r88_campaign_replay: tests/test_r88_campaign_replay.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R89 independent model tags and oversized quad policy, plus retail replay.
$(BUILD)/test_r89_model_policy: tests/test_r89_model_policy.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r89_model_policy.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r89_oversize_quad: tests/test_r89_oversize_quad.c tests/test_r87_quad_consistency.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r89_oversize_quad.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r89_campaign_options: tests/test_r89_campaign_options.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R90 ECD stack-to-packet projection metadata.
$(BUILD)/runtime.o $(BUILD)/micro_0.o $(BUILD)/micro_1.o $(BUILD)/micro_2.o $(BUILD)/micro_3.o: new/geometry_ecd_tags.h
$(BUILD)/test_r90_ecd_tags: tests/test_r90_ecd_tags.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r90_ecd_tags.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r90_decomp: tests/test_r90_decomp.c tests/test_r90_ecd_tags.c tests/test_r78_cracks.c decomp_drafts/ecd_ft4_packet_tail_8002cc00.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r90_decomp.c decomp_drafts/ecd_ft4_packet_tail_8002cc00.c $(R87_TEST_CORE) $(LDLIBS) -o $@

# R91 coherent saturated shared corners and wholly-near model rejection.
$(BUILD)/gpu.o: new/geometry_cracks.h new/geometry_near_raster.h
$(BUILD)/test_r91_model_near: tests/test_r91_model_near.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r91_model_near.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r91_quad_saturation: tests/test_r91_quad_saturation.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r91_quad_saturation.c $(R87_TEST_CORE) $(LDLIBS) -o $@

# R92 positive near-plane room clipping, range-local metadata invalidation and ECD wireframe reconstruction.
$(BUILD)/test_r92_room_near: tests/test_r92_room_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r92_room_near.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r92_bulk_tags: tests/test_r92_bulk_tags.c tests/test_r87_quad_consistency.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r92_bulk_tags.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r92_decomp: tests/test_r92_decomp.c decomp_drafts/ecd_wireframe_8002d454.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

$(BUILD)/test_r93_skip_intro: tests/test_r93_skip_intro.c src/controls.c src/pc_menu.c src/controls.h src/pc_menu.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c,$^) -o $@

# R94: complete original ECD renderers, staged only (no production dispatch).
$(BUILD)/test_r94_vertical: tests/test_r94_vertical.c decomp_drafts/ecd_vertical_8002d760.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r94_ecd_full: tests/test_r94_ecd_full.c decomp_drafts/ecd_geometry_8002c768.c decomp_drafts/ecd_ft4_packet_tail_8002cc00.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R95: original billboard and radial effect renderer drafts (research only).
$(BUILD)/test_r95_billboard: tests/test_r95_billboard.c decomp_drafts/ecd_billboard_8002bae4.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@
$(BUILD)/test_r95_radial: tests/test_r95_radial.c decomp_drafts/ecd_radial_8002bfc0.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -o $@

# R96: staged ECD primitive renderer. Requires original generated AOT/core.
$(BUILD)/test_r96_ecd_primitive: tests/test_r96_ecd_primitive.c decomp_drafts/ecd_primitive_8002b32c.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ $(LDLIBS) -lm -o $@

# R104 model/room provenance policy
$(BUILD)/runtime.o $(BUILD)/gpu.o $(MICRO): new/model_geometry_policy.h new/model_packet_bridge.h new/geometry_projection.h new/geometry_provenance.h
$(BUILD)/test_r104_model_policy: tests/test_r104_model_policy.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r104_model_gl: tests/test_r104_model_gl.c tests/test_r87_model_near.c tests/test_r78_cracks.c tests/test_renderer_sdl.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r104_semantic_model: tests/test_r104_semantic_model.c decomp_drafts/model_renderer_8002a304.c new/model_packet_bridge.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -DHYBRID_SEMANTIC_MODEL_BRIDGE $(filter %.c %.o,$^) $(LDLIBS) -o $@

# R105 resident native DMA runs
$(BUILD)/gl_primitives.o: new/gl_resident_plan.h
$(BUILD)/test_r105_resident_dma: tests/test_r105_resident_dma.c tests/test_r36_dma.c new/gl_resident_plan.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/gpu.o $(BUILD)/frontend.o: new/raster_audit.h

# R106 corrected enhanced DMA batches
$(BUILD)/test_r106_corrected_batch: tests/test_r106_corrected_batch.c tests/test_r56_dma_pair.c tests/test_r52_quad_schedule.c tests/test_r37_high.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R107 opt-in native mirror GPU experiment.
$(BUILD)/gpu.o $(BUILD)/frontend.o: new/raster_audit.h
$(BUILD)/test_r107_native_mirror: tests/test_r107_native_mirror.c tests/test_r106_corrected_batch.c tests/test_r56_dma_pair.c tests/test_r52_quad_schedule.c tests/test_r37_high.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/gl_primitives.o: new/gl_surface.inc new/gl_surface.h
$(BUILD)/gpu.o $(BUILD)/frontend.o: new/gl_surface.h
$(BUILD)/gpu.o: new/qs_gpu.h
$(BUILD)/test_r108_resident_surface: tests/test_r108_resident_surface.c tests/test_r106_corrected_batch.c tests/test_r56_dma_pair.c tests/test_r52_quad_schedule.c tests/test_r37_high.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r108_resident_surface.c $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r108_retail_surface: tests/test_r108_retail_surface.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/gpu.o: new/raster_span.h
$(BUILD)/test_r109_texture_cache: tests/test_r109_texture_cache.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r109_span: tests/test_r109_span.c new/raster_span.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

# R110 synchronous DMA2 resident GL state reuse.
$(BUILD)/test_r110_dma_scope: tests/test_r110_dma_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R111 DMA-local native VRAM tile equality proofs.
$(BUILD)/test_r111_texture_scope: tests/test_r111_texture_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R113 native VRAM transaction regression; generated AOT required as for R108.
$(BUILD)/test_r113_native_run: tests/test_r113_native_run.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/gpu.o: new/visual_shading.h src/gpu_window.h
$(BUILD)/quicksave.o $(BUILD)/machine.o $(BUILD)/main.o $(BUILD)/frontend.o: src/gpu_window.h

# R114 native GPU sprite/line transactions.
$(BUILD)/test_r114_native_2d: tests/test_r114_native_2d.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R115 bounded native transaction capacity; independent GP0 fixtures.
$(BUILD)/test_r115_native_capacity: tests/test_r115_native_capacity.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R116 native semantic geometry blocks with exact original scheduling boundaries.
$(BUILD)/frontend.o: new/native_geometry_blocks.h
$(BUILD)/test_r116_native_geometry: tests/test_r116_native_geometry.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r116_full_model: tests/test_r116_full_model.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R117 native textured subdivision at original recursion boundaries.
$(BUILD)/test_r117_subdivision: tests/test_r117_subdivision.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R118 shared flat subdivision and flat-lit model emission.
$(BUILD)/test_r118_flat_subdivision: tests/test_r118_flat_subdivision.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r118_full_model: tests/test_r118_full_model.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r118_model_faces: tests/test_r118_model_faces.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/test_r119_gouraud: tests/test_r119_gouraud.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r119_full_model: tests/test_r119_full_model.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R120 model traversal and culling
$(BUILD)/native.o: new/model_geometry_policy.h
$(BUILD)/test_r120_model_traversal: tests/test_r120_model_traversal.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r120_full_model: tests/test_r120_full_model.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R121 model setup, stack coverage and complete-model regression
$(BUILD)/native.o: new/render_distance.h
$(BUILD)/test_r121_model_setup: tests/test_r121_model_setup.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r121_full_model: tests/test_r121_full_model.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r121_scratch_gouraud: tests/test_r121_scratch_gouraud.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R122 visible-room geometry and traversal
$(BUILD)/native.o: new/native_room_blocks.inc
$(BUILD)/test_r122_room_blocks: tests/test_r122_room_blocks.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R123 room texture and grid initialization
$(BUILD)/native.o: new/native_room_grid.inc
$(BUILD)/test_r123_room_grid: tests/test_r123_room_grid.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
# R124 room lighting, entity enumeration/sorting, revisit and epilogue
$(BUILD)/native.o: new/native_room_lighting.inc
$(BUILD)/runtime.o: new/native_geometry_blocks.h
$(BUILD)/test_r124_room_lighting: tests/test_r124_room_lighting.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/native.o: new/native_room_surfaces.inc

$(BUILD)/native.o: new/native_room_wall_grid.inc
# R125 surface/grid integration regression fixtures.
$(BUILD)/test_r125_room_surfaces: tests/test_r125_room_surfaces.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r125_wall_grid: tests/test_r125_wall_grid.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R126: remaining ordinary room blocks and GTE differential verification.
$(BUILD)/native.o: new/native_room_finish.inc
$(BUILD)/test_r126_room_finish: tests/test_r126_room_finish.c new/native_geometry_blocks.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
# Test-only R125 implementation with renamed symbols; never linked into the game.
$(BUILD)/gte_r125_reference.o: tests/reference/gte_r125.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r125_gte_read -Dgte_write=r125_gte_write -Dgte_cmd=r125_gte_cmd -Dgte_nclip=r125_gte_nclip -c $< -o $@
$(BUILD)/test_r126_gte: tests/test_r126_gte.c $(R87_TEST_CORE) $(BUILD)/gte_r125_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/native.o: new/native_room_route.inc
# Test-only prior GTE implementation; never linked into game executable.
$(BUILD)/gte_r126_reference.o: tests/reference/gte_r126.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r126_gte_read -Dgte_write=r126_gte_write -Dgte_cmd=r126_gte_cmd -Dgte_nclip=r126_gte_nclip -c $< -o $@
$(BUILD)/test_r127_gte: tests/test_r127_gte.c $(R87_TEST_CORE) $(BUILD)/gte_r126_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R128 test-only previous implementations; production uses normal objects.
$(BUILD)/gte_r127_reference.o: tests/reference/gte_r127.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r127_gte_read -Dgte_write=r127_gte_write -Dgte_cmd=r127_gte_cmd -Dgte_nclip=r127_gte_nclip -c $< -o $@
$(BUILD)/test_r128_gte: tests/test_r128_gte.c $(R87_TEST_CORE) $(BUILD)/gte_r127_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r128_memory: tests/test_r128_memory.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/runtime_r127_reference.o: tests/reference/runtime_r127.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/gte_r127_baseline.o: tests/reference/gte_r127.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@
$(BUILD)/test_r127_memory: tests/test_r128_memory.c $(filter-out $(BUILD)/runtime.o $(BUILD)/gte.o,$(R87_TEST_CORE)) $(BUILD)/runtime_r127_reference.o $(BUILD)/gte_r127_baseline.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R129 exact platform-service routing and interrupt guards.
$(BUILD)/runtime.o $(BUILD)/platform.o: new/runtime_dispatch_guard.h
$(BUILD)/test_r129_timing: tests/test_r129_timing.c new/runtime_dispatch_guard.h $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/code_ranges_r128_test.o: tests/reference/code_ranges_r128.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dcode_overlap=r128_code_overlap -c $< -o $@
$(BUILD)/test_r129_code_guard: tests/test_r129_code_guard.c $(BUILD)/code_ranges.o $(BUILD)/code_ranges_r128_test.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $^ -o $@

# R130 exact runtime hook routing, micro dispatch and integer arithmetic.
$(BUILD)/runtime.o: new/runtime_hook_route.h
$(BUILD)/test_r130_routes: tests/test_r130_routes.c tests/reference/micro_route_r129.c $(BUILD)/micro_dispatch.o new/runtime_hook_route.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $(filter %.c %.o,$^) -o $@
$(BUILD)/test_r130_division: tests/test_r130_division.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r130_hook_state: tests/test_r130_hook_state.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r130_runtime_replay: tests/test_r130_runtime_replay.c $(OBJECTS) $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(DEVICES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R131 isolated renderer test uses production GPU code and a narrow RAM/port shim.
.PHONY: test-r131-video
test-r131-video: | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -ffunction-sections -fdata-sections tests/test_r131_resident_2d.c src/gpu.c new/gl_primitives.c -Wl,--gc-sections -ldl -pthread -o $(BUILD)/test_r131_resident_2d

# R132 default paired GPU polygon dispatch and explicit opt-out.
$(BUILD)/test_r132_pair_defaults: tests/test_r132_pair_defaults.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R135 enhanced-only depth visibility, real linked packets and saved menu preference.
$(BUILD)/test_r135_true3d: tests/test_r135_true3d.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R135 Full Vertical Look: authenticated retail pad clamps and host settings.
$(BUILD)/runtime.o $(BUILD)/frontend.o: new/pitch_modifier.h
$(BUILD)/block_011.o: src/pc_options.h
$(BUILD)/test_r135_full_look: tests/test_r135_full_look.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R136 extreme-pitch room projection
$(BUILD)/runtime.o: new/geometry_full_room.h new/geometry_near_clip.h new/geometry_projection.h
$(BUILD)/gpu.o: new/geometry_near_raster.h new/geometry_projection.h
$(BUILD)/test_r136_full_room: tests/test_r136_full_room.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R137 full-view room list and textured per-texel depth
$(BUILD)/test_r137_room_visibility: tests/test_r137_room_visibility.c tests/test_r136_full_room.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R138 optional model camera-plane clipping
$(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/gte.o $(BUILD)/gpu.o: src/pc_options.h new/model_packet_bridge.h new/geometry_model_cull.h new/geometry_near_raster.h
$(BUILD)/test_r138_model_clip: tests/test_r138_model_clip.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/runtime.o: new/geometry_ecd_tags.h new/vertical_attacks.h
$(BUILD)/test_r138_full_view: tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

$(BUILD)/runtime.o: new/inventory_cheats.h new/runtime_hook_route.h
$(BUILD)/controls.o: src/pc_options.h

# R139 full vertical combat and independent inventory modifiers
$(BUILD)/runtime.o: new/inventory_cheats.h new/vertical_collision.h
$(BUILD)/test_r139_gameplay: tests/test_r139_gameplay.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/test_r140_vertical_sweep: tests/test_r140_vertical_sweep.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/test_r141_live_fixes: tests/test_r141_live_fixes.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/test_r142_restore_texture: tests/test_r142_restore_texture.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R143 point-facing billboard regression through retail packet writer and DMA
$(BUILD)/test_r143_billboard: tests/test_r143_billboard.c tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r143_billboard_gl: tests/test_r143_billboard_gl.c tests/test_r143_billboard.c tests/test_r138_full_view.c tests/test_r52_quad_schedule.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R144 ECD dispatcher scratchpad stack regression
$(BUILD)/test_r144_ecd_dispatch_billboard: tests/test_r144_ecd_dispatch_billboard.c tests/test_r143_billboard.c tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R145 near/off-axis billboard proportions
$(BUILD)/test_r145_billboard_proportions: tests/test_r145_billboard_proportions.c tests/test_r143_billboard.c tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R146: fixed-depth translation and depth-based sprite sizing.
$(BUILD)/test_r146_sprite_depth: tests/test_r146_sprite_depth.c tests/test_r143_billboard.c tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R147: authenticated DMA depth rendering, scoped state and parity.
$(BUILD)/test_r147_depth_scope: tests/test_r147_depth_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R148: large semitransparent effect packet parity
$(BUILD)/test_r148_close_effects: tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R149: sustained additive effect and mixed blend parity
$(BUILD)/test_r149_rapid_effects: tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R150: compact compute launch grid and integrated effect fixture
$(BUILD)/gl_primitives.o: new/gl_dispatch_grid.h
$(BUILD)/test_r150_dispatch_grid: tests/test_r150_dispatch_grid.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c new/gl_dispatch_grid.h $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R151 shared host clipper (room, models, ECD billboards and legacy recovery)
$(BUILD)/gpu.o: new/geometry_clip_planes.h
$(BUILD)/test_r151_clip_planes: tests/test_r151_clip_planes.c new/geometry_clip_planes.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O3 $< -lm -o $@
# R151 exact, command-local RTPT duplicate endpoint reuse.
$(BUILD)/gte_r150_reference.o: tests/reference/gte_r150.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r150_gte_read -Dgte_write=r150_gte_write -Dgte_cmd=r150_gte_cmd -Dgte_nclip=r150_gte_nclip -c $< -o $@
$(BUILD)/test_r151_rtpt: tests/test_r151_rtpt.c $(R87_TEST_CORE) $(BUILD)/gte_r150_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R152 compact triangle tile planner
$(BUILD)/gl_primitives.o: new/gl_tile_plan.h

$(BUILD)/test_r152_tile_plan: tests/test_r152_tile_plan.c new/gl_tile_plan.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r152_model_depth: tests/test_r152_model_depth.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R153 packed compact tile rows, exact planner equivalence and GL integration.
$(BUILD)/test_r153_packed_tiles: tests/test_r153_packed_tiles.c tests/reference/gl_tile_plan_r152.h new/gl_tile_plan.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r153_packed_gl: tests/test_r153_packed_gl.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R154 dense GPU coverage table and high-span paired DMA integration.
$(BUILD)/test_r154_dense_tiles: tests/test_r154_dense_tiles.c new/gl_tile_plan.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r154_dense_gl: tests/test_r154_dense_gl.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R155 exact GTE matrix, reciprocal and duplicate normal/vertex reuse.
$(BUILD)/gte_r154_reference.o: tests/reference/gte_r154.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r154_gte_read -Dgte_write=r154_gte_write -Dgte_cmd=r154_gte_cmd -Dgte_nclip=r154_gte_nclip -c $< -o $@
$(BUILD)/test_r155_gte: tests/test_r155_gte.c $(R87_TEST_CORE) $(BUILD)/gte_r154_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@

# R156 GTE and tile edge differential tests.
$(BUILD)/gte_r155_reference.o: tests/reference/gte_r155.c src/runtime.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -Dgte_read=r155_gte_read -Dgte_write=r155_gte_write -Dgte_cmd=r155_gte_cmd -Dgte_nclip=r155_gte_nclip -c $< -o $@
$(BUILD)/test_r156_gte: tests/test_r156_gte.c $(R87_TEST_CORE) $(BUILD)/gte_r155_reference.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(filter %.o,$^) $(LDLIBS) -o $@
$(BUILD)/test_r156_tile_edges: tests/test_r156_tile_edges.c new/gl_tile_plan.h tests/reference/gl_tile_plan_r155.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@

# R157 direct dense coverage and incremental uniform upload.
$(BUILD)/gl_primitives.o: new/gl_uniform_delta.h
$(BUILD)/test_r157_dense_direct: tests/test_r157_dense_direct.c new/gl_tile_plan.h tests/reference/gl_tile_plan_r156.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r157_uniform_delta: tests/test_r157_uniform_delta.c new/gl_uniform_delta.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r157_uniform_gl: tests/test_r157_uniform_gl.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R158 per-band compact native VRAM gather.
$(BUILD)/gl_primitives.o: new/gl_native_gather.h
$(BUILD)/test_r158_gather: tests/test_r158_gather.c new/gl_native_gather.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -o $@
$(BUILD)/test_r158_pickup_filter: tests/test_r158_pickup_filter.c tests/test_r138_full_view.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
# R158-Claude-GL01: ordered paired batch parity (software / batched / per-triangle).
$(BUILD)/test_r159_pair_batch: tests/test_r159_pair_batch.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R159: same-context resize / deferred ordered-batch failure recovery.
$(BUILD)/test_r159_batch_lifetime: tests/test_r159_batch_lifetime.c tests/test_r159_pair_batch.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/test_r159_resize: tests/test_r159_resize.c tests/test_r159_pair_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r159_model_resize: tests/test_r159_model_resize.c tests/test_r87_model_near.c tests/test_r78_cracks.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

$(BUILD)/test_r160_depth_batch: tests/test_r160_depth_batch.c tests/test_r135_true3d.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 tests/test_r160_depth_batch.c $(R87_TEST_CORE) $(LDLIBS) -o $@

# Optional direct-launch profiler, using identical game/render objects.
$(BUILD)/frontend_profile.o: src/frontend.c new/performance_capture.h src/runtime.h src/controls.h src/pc_menu.h src/sdl2_abi.h src/gpu_window.h new/quick_actions.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -DHYBRID_PROFILE_BUILD -c $< -o $@
$(BUILD)/hybrid_pc_profile: $(OBJECTS) $(BUILD)/music.o $(BUILD)/runtime.o $(BUILD)/native.o $(BUILD)/main.o $(BUILD)/platform.o $(BUILD)/gpu.o $(BUILD)/gte.o $(filter-out $(BUILD)/frontend.o,$(DEVICES)) $(BUILD)/frontend_profile.o
	$(CC) $^ $(LDLIBS) -o $@
.PHONY: profile
profile: $(BUILD)/hybrid_pc_profile

# R161: direct A/B of cache-enabled and R160-style ordered paired shaders.
$(BUILD)/test_r161_cached_pair: tests/test_r161_cached_pair.c tests/test_r159_pair_batch.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
$(BUILD)/test_r161_cached_depth: tests/test_r161_cached_depth.c tests/test_r159_pair_batch.c tests/test_r149_rapid_effects.c tests/test_r148_close_effects.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@

# R162 retail-independent OpenGL backend regression (no generated AOT required).
$(BUILD)/test_r162_batch_upload: tests/test_r162_batch_upload.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r162-upload
test-r162-upload: $(BUILD)/test_r162_batch_upload
	$(BUILD)/test_r162_batch_upload

# R163 retail-independent resident download regression.
$(BUILD)/test_r163_download: tests/test_r163_download.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r163-download
test-r163-download: $(BUILD)/test_r163_download
	$(BUILD)/test_r163_download

# R164 native gather packing and transactional validation.
$(BUILD)/test_r164_packed_gather: tests/test_r164_packed_gather.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r164-gather
test-r164-gather: $(BUILD)/test_r164_packed_gather
	$(BUILD)/test_r164_packed_gather

# R165 source-only native copy cache.
$(BUILD)/test_r165_copy_source: tests/test_r165_copy_source.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r165-copy
test-r165-copy: $(BUILD)/test_r165_copy_source
	$(BUILD)/test_r165_copy_source

# R166 destination overwrite elision on native GPU copies.
$(BUILD)/test_r166_copy_overwrite: tests/test_r166_copy_overwrite.c tests/test_r165_copy_source.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r166-copy
test-r166-copy: $(BUILD)/test_r166_copy_overwrite
	$(BUILD)/test_r166_copy_overwrite

# R167 coalesced enhanced surface upload.
$(BUILD)/test_r167_upload: tests/test_r167_upload.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r167-upload
test-r167-upload: $(BUILD)/test_r167_upload
	$(BUILD)/test_r167_upload

# R168 ordered-batch and native gather barrier elision.
$(BUILD)/test_r168_barriers: tests/test_r168_barriers.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r168-barriers
test-r168-barriers: $(BUILD)/test_r168_barriers
	$(BUILD)/test_r168_barriers

# R169 DMA-local indexed palette proof cache; reuses production GP0 fixture.
$(BUILD)/test_r169_clut_cache: tests/test_r169_clut_cache.c tests/test_r111_texture_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
.PHONY: test-r169-clut
test-r169-clut: $(BUILD)/test_r169_clut_cache
	$(BUILD)/test_r169_clut_cache

# R170 multi-palette proof cache; single-way diagnostic uses the same path.
$(BUILD)/test_r170_clut_multi: tests/test_r170_clut_multi.c tests/test_r111_texture_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
.PHONY: test-r170-clut
test-r170-clut: $(BUILD)/test_r170_clut_multi
	$(BUILD)/test_r170_clut_multi

# R171 directly indexed palette validity map.
$(BUILD)/test_r171_clut_map: tests/test_r171_clut_map.c tests/test_r111_texture_scope.c tests/test_r106_corrected_batch.c $(R87_TEST_CORE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< $(R87_TEST_CORE) $(LDLIBS) -o $@
.PHONY: test-r171-clut
test-r171-clut: $(BUILD)/test_r171_clut_map
	$(BUILD)/test_r171_clut_map
$(BUILD)/test_r171_clut_index: tests/test_r171_clut_index.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r171-index
test-r171-index: $(BUILD)/test_r171_clut_index
	$(BUILD)/test_r171_clut_index

# R172 shared uniform location index and real rendering A/B.
$(BUILD)/test_r172_uniform_index: tests/test_r172_uniform_index.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
$(BUILD)/test_r172_uniform_render: tests/test_r172_uniform_render.c tests/test_r168_barriers.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r172-index test-r172-render
test-r172-index: $(BUILD)/test_r172_uniform_index
	$(BUILD)/test_r172_uniform_index
test-r172-render: $(BUILD)/test_r172_uniform_render
	$(BUILD)/test_r172_uniform_render

# R173 partial-array element location index; real GL A/B.
$(BUILD)/test_r173_delta_index: tests/test_r173_delta_index.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
$(BUILD)/test_r173_delta_render: tests/test_r173_delta_render.c tests/test_r168_barriers.c tests/test_renderer_sdl.c new/gl_primitives.c $(wildcard new/gl_*.h new/gl_*.inc) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 $< -ldl -lm -o $@
.PHONY: test-r173-index test-r173-render
test-r173-index: $(BUILD)/test_r173_delta_index
	$(BUILD)/test_r173_delta_index
test-r173-render: $(BUILD)/test_r173_delta_render
	$(BUILD)/test_r173_delta_render
