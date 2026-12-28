#ifndef DESKTOP_LIGHT_H
#define DESKTOP_LIGHT_H

/* What the desktop build's enhanced lighting (native/desktop/light.c) needs from the game: the
 * camera, the people in the rooms and the Evas and angels in attack scenes with the lamps that light them, and
 * the sky. It only adds to the picture.
 * The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
struct HHObject;
/* blob: the round shadow under a person. giant: an Eva, an angel or what they hold.
 * shines: the sky, and what glows. Nothing darkens it. */
enum { LIGHT_NONE, LIGHT_PERSON, LIGHT_BLOB, LIGHT_GIANT, LIGHT_SHINES };
/* In a word of the vertex programs' memory that they leave alone: this model gets a highlight. Added: 1 if
 * the model has bones, 2 if the highlight is a small one, 4 if distance fades the model too. */
enum { LIGHT_HIGHLIGHT = 0x48494748 };
#ifndef CROSS                                                   /* the game's side */
extern int desktop_lighting(void);                              /* the player wants it, and the card draws */
extern void desktop_light_mark(struct HHObject *obj, int kind);  /* hhobject.c */
extern int desktop_light_kind(struct HHObject *obj);
extern int desktop_light_attack;                                /* an attack scene is on */
extern void desktop_light_camera(float (*screen)[4]);           /* from the world to the PS2's screen */
/* Corners are on the screen, not divided by their distance yet. Lamps: three directions towards them, three
 * colours, and how solid the model is. */
extern void desktop_light_model(int kind, float (*corner)[4], int corners, unsigned short (*triangle)[3], int triangles, float (*lamp)[4]);
#endif
#endif

#endif
