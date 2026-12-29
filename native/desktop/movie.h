#ifndef EVA2_DESKTOP_MOVIE_H
#define EVA2_DESKTOP_MOVIE_H
#include "platform.h"

/* A movie on the disc: MPEG-2 video and sound in a PSS file. */
CROSS void desktop_movie_open(unsigned lsn, unsigned size);
CROSS int desktop_movie_next(void);     /* the next picture; 0 after the last */
CROSS void desktop_movie_close(void);

/* The picture on display, like render_picture. NULL when no movie plays. */
const unsigned *movie_picture(int *width, int *height);

void movie_aside(int on);               /* it does not show: its game waits for another one */

#endif
