#ifndef EVA2_DESKTOP_INPUT_H
#define EVA2_DESKTOP_INPUT_H

#include <SDL3/SDL.h>
#include "game/pad.h"

/* Initialize SDL video and gamepad first. Forward events before stepping
 * input once per simulation tick, before the HiG tasks run. */
void desktop_input_init(bool keyboard);
void desktop_input_event(const SDL_Event *event);
void desktop_input_step(void);
void desktop_input_close(void);
const char *desktop_gamepad_name(int port);

#endif
