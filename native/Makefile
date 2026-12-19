# Run from the repository root with make -f native/Makefile test
OUT := build/native
HOST_FLAGS := -std=gnu11 -O2 -Wall -Werror -DM2CTX -Iinclude $(CFLAGS)

.PHONY: test test-tasks test-money test-input input-monitor FORCE
test: test-tasks test-money test-input

$(OUT):
	mkdir -p $@

test-money: | $(OUT)
	$(CC) $(HOST_FLAGS) -Wextra src/cpmoney.c native/tests/cpmoney.c -o $(OUT)/cpmoney
	$(OUT)/cpmoney

# Keep the game's controller connection check without linking unrelated modes.
test-tasks: | $(OUT)
	$(CC) $(HOST_FLAGS) -ffunction-sections -fdata-sections -c src/gmmain.c -o $(OUT)/gmmain.o
	$(CC) $(HOST_FLAGS) -Wextra -Inative/desktop -Wl,--gc-sections \
		native/desktop/tasks.c native/tests/tasks.c $(OUT)/gmmain.o -o $(OUT)/tasks
	$(OUT)/tasks

INPUT_FLAGS := $(HOST_FLAGS) -Inative/desktop -ffunction-sections -fdata-sections
INPUT_SOURCES := native/desktop/menu.c native/desktop/input.c native/desktop/tasks.c src/pad.c src/gmmain.c
SDL_FLAGS = $(shell pkg-config --cflags --libs sdl3)


# Only the port state machine and pad publication are linked from debug.c.
$(OUT)/pad-debug.o: src/debug.c include/game/pad.h FORCE | $(OUT)
	$(CC) $(INPUT_FLAGS) -Wno-int-to-pointer-cast -D__builtin_stdarg_start=__builtin_va_start -c $< -o $@

test-input: $(OUT)/pad-debug.o
	$(CC) $(INPUT_FLAGS) $(INPUT_SOURCES) native/tests/input.c $< -Wl,--gc-sections $(SDL_FLAGS) -lm -o $(OUT)/test-input
	SDL_VIDEODRIVER=dummy $(OUT)/test-input

input-monitor: $(OUT)/pad-debug.o
	$(CC) $(INPUT_FLAGS) $(INPUT_SOURCES) native/desktop/monitor.c $< -Wl,--gc-sections $(SDL_FLAGS) -lm -o $(OUT)/input-monitor

# Original frame, mode and card routines. Discard unrelated EE entry points.
SESSION_FLAGS := $(INPUT_FLAGS) -DEVA2_DESKTOP
# Drop EE file-scope assembler alignment and rodata in discarded routines.
$(OUT)/cdfile.o $(OUT)/saveload.o: private SESSION_FLAGS += -D'__asm__(...)='
SESSION_OBJECTS := $(OUT)/pad-debug.o $(OUT)/cdfile.o $(OUT)/clock.o $(OUT)/saveload.o
SESSION_SOURCES := $(INPUT_SOURCES) native/desktop/session.c
SESSION_LIBS = -Wl,--gc-sections $(SDL_FLAGS) -lm
$(OUT)/clock.o: native/desktop/clock.c src/gmsave.c FORCE | $(OUT)
$(OUT)/cdfile.o: src/cdfile.c FORCE | $(OUT)
$(OUT)/cdfile.o $(OUT)/clock.o:
	$(CC) $(SESSION_FLAGS) -Wno-implicit-int -Wno-return-type -Wno-unused-variable -c $< -o $@

$(OUT)/saveload.o: src/saveload.c FORCE | $(OUT)
	$(CC) $(SESSION_FLAGS) -Wno-tautological-compare -c $< -o $@

.PHONY: test-session
test: test-session
test-session: $(SESSION_OBJECTS)
	$(CC) $(SESSION_FLAGS) $(SESSION_SOURCES) native/tests/session.c $^ $(SESSION_LIBS) -o $(OUT)/test-session
	SDL_VIDEODRIVER=dummy $(OUT)/test-session

ARCHIVE_SOURCES := native/desktop/archive.c src/hahig/hhdprint.c
.PHONY: test-archive
test: test-archive
test-archive: | $(OUT)
	$(CC) $(INPUT_FLAGS) -D__builtin_stdarg_start=__builtin_va_start $(ARCHIVE_SOURCES) native/tests/archive.c $(SESSION_LIBS) -lz -o $(OUT)/test-archive
	$(OUT)/test-archive

.PHONY: desktop
desktop: $(SESSION_OBJECTS)
	$(CC) $(SESSION_FLAGS) -D__builtin_stdarg_start=__builtin_va_start $(SESSION_SOURCES) \
		$(ARCHIVE_SOURCES) native/desktop/main.c $^ $(SESSION_LIBS) -lz -o $(OUT)/eva2-desktop
