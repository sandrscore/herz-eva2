# Run from the repository root with make -f native/Makefile test, or check without the game's files
#
# The program has two sides (native/desktop/platform.h). GAME objects have 4-byte
# pointers and come from tools/gamecc.py. The rest is ordinary 64-bit C.
OUT := build/native
G := $(OUT)/game
HOST_FLAGS := -std=gnu11 -O2 -g -fno-pie -Wall -Wextra -Wno-unused-parameter -Werror \
	-Iinclude -Inative/desktop -DEVA2_DESKTOP -DHERZ_VERSION='"$(shell cat native/release/VERSION)"' $(CFLAGS)
GAMECC := python3 tools/gamecc.py --cc $(CC) -Wall -Werror $(CFLAGS)
# Unused routines that touch PS2 hardware are dropped here.
LINK := -no-pie -Wl,--gc-sections
SDL_FLAGS = $(shell pkg-config --cflags --libs sdl3)

.PHONY: test-disc test-discover test check test-tasks test-money test-input test-overlay test-presence test-session test-card test-archive test-mods test-hd test-gs test-menu-entry test-update test-pointers input-monitor desktop FORCE
test: check test-pointers
check: test-disc test-tasks test-money test-input test-overlay test-presence test-session test-card test-archive test-mods test-hd test-gs test-menu-entry test-update test-discover

# The game source is old C. These warnings do not point at pointer problems.
$(G)/hhdprint.o: WARN := -Wno-unused
# gamelib.c reports assertions. The game's own error screen needs the font.
$(G)/debug.o: WARN := -Wno-unused -Dfunc_001051D0=game_error_screen
$(G)/cdfile.o $(G)/clock.o $(G)/menu.o: WARN := -Wno-implicit-int -Wno-return-type -Wno-unused-variable
$(G)/pointer_game.o: WARN := -Wno-unused -Wno-format -Wno-tautological-compare -Wno-pointer-sign -Wno-address -Wno-int-to-pointer-cast
$(G)/hhlight.o: WARN := -Wno-unused
$(G)/saveload.o: WARN := -Wno-tautological-compare
# Drop EE file-scope assembler alignment and rodata in discarded routines.
$(G)/cdfile.o $(G)/saveload.o: WARN += -D'__asm__(...)='
# The save browser's stand-ins for the main loop and the mode loop.
$(G)/cdfile.o $(G)/saveload.o $(G)/gmmain.o: WARN += -DEVA2_BROWSER

$(G)/%.o: src/%.c FORCE
	$(GAMECC) $(WARN) $< -o $@
$(G)/%.o: src/hahig/%.c FORCE
	$(GAMECC) $(WARN) $< -o $@
$(G)/%.o: native/desktop/%.c FORCE
	$(GAMECC) $(WARN) $< -o $@

$(G)/%.o: native/tests/%.c FORCE
	$(GAMECC) $(WARN) $< -o $@

BASE := $(G)/gamelib.o native/desktop/platform.c native/desktop/keep.c
TASKS := $(G)/tasks.o $(G)/gmmain.o $(BASE)
INPUT := $(G)/menu.o $(G)/pad.o $(G)/debug.o $(TASKS) native/desktop/input.c native/desktop/options.c native/desktop/pointer.c native/desktop/prompts.c native/desktop/symbols.c
SESSION := $(G)/cdfile.o $(G)/clock.o $(G)/saveload.o $(INPUT) native/desktop/session.c
ARCHIVE := $(G)/hhdprint.o native/desktop/archive.c native/desktop/inflate.c

test-money: native/tests/cpmoney.c $(G)/cpmoney.o $(BASE)
	$(CC) $(HOST_FLAGS) $^ $(LINK) -o $(OUT)/cpmoney
	$(OUT)/cpmoney

test-tasks: native/tests/tasks.c $(TASKS)
	$(CC) $(HOST_FLAGS) $^ $(LINK) -o $(OUT)/tasks
	$(OUT)/tasks

test-input: native/tests/input.c $(INPUT)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -lm -o $(OUT)/test-input
	SDL_VIDEODRIVER=dummy $(OUT)/test-input

# Leaves pictures of the bar and the settings in build/native.
test-overlay: native/tests/overlay.c $(addprefix native/desktop/,overlay.c settings.c extras.c achievements.c command.c ui.c mods.c json.c inflate.c) $(INPUT) test-mods
	$(CC) $(HOST_FLAGS) $(filter-out test-mods,$^) $(LINK) $(SDL_FLAGS) -lm -lz -o $(OUT)/test-overlay
	SDL_VIDEODRIVER=dummy $(OUT)/test-overlay

# A stand-in for the Discord app at the other end of the socket.
test-presence: native/tests/presence.c native/desktop/presence.c
	mkdir -p $(OUT)
	$(CC) $(HOST_FLAGS) -Wno-missing-field-initializers $< $(LINK) $(SDL_FLAGS) -o $(OUT)/test-presence
	$(OUT)/test-presence

test-session: native/tests/session.c $(SESSION)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -lm -o $(OUT)/test-session
	SDL_VIDEODRIVER=dummy $(OUT)/test-session

test-card: native/tests/card.c native/desktop/card.c $(BASE)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -o $(OUT)/test-card
	$(OUT)/test-card $(OUT)/test-saves

test-archive: native/tests/archive.c $(ARCHIVE) $(BASE)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -lz -o $(OUT)/test-archive
	$(OUT)/test-archive

test-mods: native/tests/mods.c native/desktop/mods.c native/desktop/json.c native/desktop/inflate.c
	python3 native/tests/mods_data.py
	$(CC) $(HOST_FLAGS) $< native/desktop/json.c native/desktop/inflate.c $(LINK) $(SDL_FLAGS) -lz -o $(OUT)/test-mods-run
	$(OUT)/test-mods-run 2>$(OUT)/test-mods.log

test-disc: native/tests/disc.c $(addprefix native/desktop/,change.c mods.c json.c inflate.c) test-mods
	$(CC) $(HOST_FLAGS) $(filter-out test-mods,$^) $(LINK) $(SDL_FLAGS) -lz -o $(OUT)/test-disc-run
	$(OUT)/test-disc-run 2>$(OUT)/test-disc.log

test-hd: native/tests/hd.c native/desktop/hd.c
	$(CC) $(HOST_FLAGS) $< $(LINK) $(SDL_FLAGS) -o $(OUT)/test-hd
	$(OUT)/test-hd 2>$(OUT)/test-hd.log

test-gs: native/tests/gs.c native/desktop/gs.c native/desktop/keep.c
	$(CC) $(HOST_FLAGS) $< native/desktop/keep.c $(LINK) -Wl,--unresolved-symbols=ignore-all $(SDL_FLAGS) -lm -o $(OUT)/test-gs
	$(OUT)/test-gs

test-menu-entry: native/tests/menu_entry.c native/desktop/menu_entry.c
	$(CC) $(HOST_FLAGS) $< $(LINK) $(SDL_FLAGS) -o $(OUT)/test-menu-entry
	$(OUT)/test-menu-entry $(abspath $(OUT))/test-menu

# A server on this PC stands in for GitHub.
test-update: native/tests/update.c native/desktop/update.c $(addprefix native/desktop/,http.c sha.c unpack.c mods.c json.c inflate.c)
	$(CC) $(HOST_FLAGS) $< $(filter-out %/update.c,$^) $(LINK) $(SDL_FLAGS) -lz -o $(OUT)/test-update-run
	python3 native/tests/update_server.py $(OUT)/test-update-run

test-discover: native/tests/discover.c native/desktop/discover.c $(addprefix native/desktop/,http.c sha.c mods.c json.c inflate.c)
	$(CC) $(HOST_FLAGS) $< $(filter-out %/discover.c,$^) $(LINK) $(SDL_FLAGS) -lz -o $(OUT)/test-discover-run
	python3 native/tests/discover_server.py $(OUT)/test-discover-run

# Needs the local game image and the split assembly.
$(OUT)/pointer_data.s: native/tests/pointer_data.py asm/data/cod/data.data.s
	python3 $< > $@
$(OUT)/pointer_data.o: $(OUT)/pointer_data.s
	$(CC) -c $< -o $@
test-pointers: native/tests/pointers.c $(G)/pointer_game.o $(G)/hhlight.o $(OUT)/pointer_data.o $(BASE)
	$(CC) $(HOST_FLAGS) $^ $(LINK) -o $(OUT)/test-pointers
	$(OUT)/test-pointers

input-monitor: native/desktop/monitor.c $(INPUT)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -lm -o $(OUT)/input-monitor

desktop: native/desktop/main.c $(SESSION) $(ARCHIVE)
	$(CC) $(HOST_FLAGS) $^ $(LINK) $(SDL_FLAGS) -lm -lz -o $(OUT)/eva2-desktop
