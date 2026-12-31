#ifndef EVA2_DESKTOP_INPUT_H
#define EVA2_DESKTOP_INPUT_H

#include "platform.h"
#include <SDL3/SDL.h>
#include "game/pad.h"
#include "keep.h"

/* Initialize SDL video and gamepad first. Forward events before stepping
 * input once per simulation tick, before the HiG tasks run. */
void desktop_input_init(bool keyboard);
void desktop_input_event(const SDL_Event *event);
void desktop_input_step(void);
void desktop_input_close(void);
/* The pointer has moved, in the PS2's pixels (pointer.h). */
void desktop_input_mouse(float x, float y);
/* For tests: hold or let go of a controller's buttons. 0x10000 on is its stick: up, left, down, right. */
void desktop_input_script(unsigned pressed, bool down);
void desktop_input_back(void);          /* as if the key for it had been pressed */
const char *desktop_gamepad_name(int port);
SDL_Gamepad *desktop_gamepad(int port);         /* NULL if none */
SDL_Gamepad *desktop_gamepad_used(void);        /* the last one in use */

/* Whether fast-forward is pressed, or was since the last call. */
bool desktop_input_walks(void);          /* a left click walks: in rooms, battles and before anything else, not on the battle map */
bool desktop_input_fast(void);

/* Around a pause: stop the motors, and then ignore what is still held. */
void desktop_input_pause(void);
void desktop_input_resume(void);
/* The bar over the running game takes all input. The game then finds nothing pressed. */
void desktop_input_take(bool on);
void input_keep(Keep *k);
/* F7, or a click on both sticks: for the free camera. Not while the bar or a page has the sticks. */
bool desktop_input_camera(const SDL_Event *event);
CROSS int desktop_flies(void);          /* the same for the game (desktop_place.h) */
bool desktop_input_flies(void);         /* it is on */
void desktop_input_land(void);          /* and ends with the next step of the game */

#endif
