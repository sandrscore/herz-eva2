#ifndef DESKTOP_PLACE_H
#define DESKTOP_PLACE_H

/* Where flat pictures go when the desktop build's picture is wider than the PS2's 512 pixels.
 * New objects take the place set last: PLACE(HUD_LEFT); create...; PLACE(MIDDLE);
 * It only changes the drawing (native/desktop/gs.c). The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
enum {
    PLACE_MIDDLE,                   /* as on the PS2, in the middle */
    PLACE_LEFT, PLACE_RIGHT,        /* moved to that edge */
    PLACE_HUD_LEFT, PLACE_HUD_RIGHT, /* the same, if the player wants the HUD there */
    PLACE_BAR,                      /* both ends go on to the edges, also while it slides */
    PLACE_BAR_LEFT, PLACE_BAR_RIGHT, /* that end does, the other if it is at the 4:3 edge */
    PLACE_STRETCH,                  /* as much wider as the picture (gradients) */
    PLACE_REPEAT,                   /* repeated over the whole width */
    PLACE_STILL,                    /* a picture: enlarged until it meets the sides or the top */
    PLACE_FILL,                     /* a picture: enlarged until it fills all, and cut, unless the player wants it whole */
    PLACE_COVER,                    /* a picture: stretched over all */
    PLACE_NARROW,                   /* only in a 4:3 picture */
    PLACE_LOWER                     /* lower in a wider one: where the gauges and the clock of a room end */
};
/* PLACE_BAR_LEFT or _RIGHT while it wipes in: it shows from its edge up to `front`, and fades
 * out over the next 64 pixels. */
#define PLACE_WIPE(bar, front) ((bar) | ((front) + 2048) << 8)
/* Added to a place: a piece of the picture under it, such as a mouth on a face. It shows its
 * texture up to its corners. Other sprites end where the PS2's last pixel reads it, because what
 * is next to them there may be another picture. */
#define PLACE_PIECE 16
/* Added to PLACE_FILL: at least that many lines at the top and at the bottom of the picture itself are black. */
#define PLACE_BLACK 32
#define PLACE_MORE_BLACK 64
#define LOWER_LINES 42               /* so much lower is PLACE_LOWER */
struct HHObject;
extern int desktop_place;
extern int desktop_margin(void);                                /* pixels added on each side */
extern int desktop_flies(void);                                 /* the free camera is on, which may be anywhere (input.c) */
extern void desktop_place_object(struct HHObject *obj, int place); /* a sprite or primitive */
extern void desktop_place_sprite(int no, int place);            /* ezsprite.c */
extern void desktop_piece_sprite(int no);                       /* adds PLACE_PIECE */
extern void desktop_show_beside(struct HHObject *obj, int on);   /* hhobject.c */
extern void desktop_model_continue(void *obj, int axis, float at, float length, void *camera); /* hhmodel.c */
extern void desktop_model_continue_none(void);
extern void desktop_model_continue_draw(void *obj);
#define PLACE(place) (desktop_place = PLACE_##place)
#define PLACE_OBJECT(obj, place) desktop_place_object(obj, PLACE_##place)
#define PLACE_SPRITE(no, place) desktop_place_sprite(no, PLACE_##place)
/* How far beyond the 512 pixels something must be to be out of sight */
#define BESIDE_WIDTH desktop_margin()
/* Whether a circle is left or right of the picture */
#define BESIDE_SCREEN(x, r) ((x) < -(r) - desktop_margin() || (r) + 512.0f + desktop_margin() < (x))
#else
#define PLACE(place) ((void)0)
#define PLACE_OBJECT(obj, place) ((void)0)
#define PLACE_SPRITE(no, place) ((void)0)
#define BESIDE_WIDTH 0
#define BESIDE_SCREEN(x, r) ((x) < -(r) || (r) + 512.0f < (x))
#endif

#endif
