#ifndef DESKTOP_LIGHT_H
#define DESKTOP_LIGHT_H

/* What the desktop build's enhanced lighting (native/desktop/light.c) needs from the game: the
 * camera, the people in the rooms and the Evas and angels in attack scenes with the lamps that light them, and
 * the sky. It only adds to the picture.
 * The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
struct HHObject;
/* blob: the round shadow under a person. giant: an Eva, an angel or what they hold.
 * shines: the sky, and what glows. Nothing darkens it. room: what stands in the sunlight that comes in.
 * part: what belongs to a person but does not bend, like some faces. It casts no shadow, and that person's does not fall on it.
 * For a person and their parts, the number of the person is above the low 8 bits. */
enum { LIGHT_NONE, LIGHT_PERSON, LIGHT_BLOB, LIGHT_GIANT, LIGHT_SHINES, LIGHT_ROOM, LIGHT_PART };
/* In a word of the vertex programs' memory that they leave alone: this model has lamps, so its light can be worked out
 * for every pixel. Added: 1 if the model has bones, 2 if its highlight is a small one, 4 if distance fades the model
 * too, 8 if it has no highlight. */
enum { LIGHT_HIGHLIGHT = 0x48494740 };
#ifndef CROSS                                                   /* the game's side */
extern int desktop_lighting(void);                              /* the player wants it, and the card draws */
extern void desktop_light_mark(struct HHObject *obj, int kind);  /* hhobject.c */
extern int desktop_light_kind(struct HHObject *obj);
extern int desktop_light_attack;                                /* an attack scene is on */
/* The room the picture shows (0: none), the minute of the day with its fraction, and how much of each of the game's five times of
 * day there is, of 1: lamps on, dawn, day, evening, night. */
extern void desktop_light_room(int map, float minute, const float *level);
extern int desktop_light_windows(void);                         /* the sun comes into this room */
extern void desktop_light_camera(float (*screen)[4]);           /* from the world to the PS2's screen */
/* Corners are on the screen, not divided by their distance yet. Lamps: three directions towards them, three
 * colours, and how solid the model is. Facing: which way each corner faces, as a step on the screen like the corners, or NULL. */
extern void desktop_light_model(int kind, float (*corner)[4], float (*facing)[4], int corners, unsigned short (*triangle)[3], int triangles, float (*lamp)[4]);
#endif
#endif

#endif
