#ifndef EVA2_DESKTOP_PROMPTS_H
#define EVA2_DESKTOP_PROMPTS_H

/* Which buttons the game shows: Options.prompts, and the style in use, which is never automatic. */
enum { PROMPTS_AUTO, PROMPTS_PLAYSTATION, PROMPTS_XBOX, PROMPTS_STEAM, PROMPTS_SWITCH, PROMPTS_KEYS, PROMPTS_COUNT };
int prompts_style(void);
int prompts_pad_style(void);                    /* the controller's, also while the keyboard is in use */

/* What is written on an input of a controller (Options.pad). The mark is a letter or two, or one of
 * the signs pointer.c draws: o x s t for PlayStation's symbols, = + - and < > ^ v. */
const char *prompts_name(int input);
const char *prompts_mark(int input);

#endif
