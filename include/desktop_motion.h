#ifndef DESKTOP_MOTION_H
#define DESKTOP_MOTION_H

/* What the desktop build's frame interpolation (native/desktop/motion.c) needs from the game: which object draws
 * what comes next, and the camera it is seen by. They go with the drawing, as writes to registers the GS does not
 * have, so they arrive in order. The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
enum {
    MOTION_CAMERA = 0x7B,           /* the number of a camera. Its matrix follows. */
    MOTION_MATRIX = 0x7C,           /* 8 times: two numbers of it, from the world to the PS2's screen */
    MOTION_OBJECT = 0x7D            /* the object's number, or 0 */
};
#ifndef CROSS                                                   /* the game's side */
extern int desktop_motion(void);                                /* the player wants it, and the card draws */
#endif
#endif

#endif
