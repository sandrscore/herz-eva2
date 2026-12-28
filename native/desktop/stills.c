/* How the pictures of a story scene fill a picture wider than 4:3 (desktop_place.h).
 *
 * They are 512 pixels wide: 448 high for a whole PS2 screen, 384 for backgrounds between black bars.
 * Those fill the wider picture and lose a little at the top and bottom, or are shown whole with
 * black sides ("Story backgrounds" on the Picture page). The stills are 256 high,
 * wider than 16:9 themselves. They reach both sides and are never cut. */
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "desktop_place.h"
#include "platform.h"

/* The danger sign: flat bands with small labels in the corners */
static const char *const stretched[] = {"f013_11a", "f013_11b", "f013_11c", "f013_11d"};
/* 384 high, but no background: the NERV logo, whole and at a still's size */
static const char *const fitted[] = {"s001_15a"};
/* 448 high. The others of this size are lettering on black, menus and maps. */
static const char *const screens[] = {
    "e002_16a", "e002_18a", "ev099_01", "ev099_02", "f006_01a", "fm008a", "fm033a", "im033102", "im035901", "im035902",
    "im035903", "im048601", "im050401", "im057602", "im060502", "im066000", "im066600", "myroom01", "myroom02",
};
/* The black bars of a PS2 scene are in these pictures themselves. */
static const char *const barred[] = {"f006_01a", "fm008a"}, *const wide[] = {"myroom01", "myroom02"};

static bool listed(const char *name, const char *const *list, size_t count)
{
    const char *slash = strrchr(name, '/');
    if (slash)
        name = slash + 1;
    size_t length = strcspn(name, ".");
    for (size_t i = 0; i < count; i++)
        if (strlen(list[i]) == length && !strncmp(name, list[i], length))
            return true;
    return false;
}
#define LISTED(name, list) listed(name, list, sizeof(list) / sizeof(list[0]))

/* Lettering on black, which is not quite black: "f013_15a", "bs001_51", "tangel03", "tnum05" and the
 * lines of im0035, whose first picture is a sky. */
static bool lettering(const char *name)
{
    const char *slash = strrchr(name, '/');
    if (slash)
        name = slash + 1;
    size_t letters = strcspn(name, "0123456789");
    if (letters <= 2 && strspn(name + letters, "0123456789") == 3 && name[letters + 3] == '_')
        return true;
    return !strncmp(name, "tangel", 6) || !strncmp(name, "tnum", 4) || (!strncmp(name, "im0035", 6) && name[6] >= '5');
}

CROSS int desktop_still_place(const char *name, int width, int height)
{
    if (width != 512 || height < 200 || height > 448)
        return PLACE_MIDDLE;
    int fill = PLACE_FILL | (LISTED(name, barred) ? PLACE_BLACK : LISTED(name, wide) ? PLACE_MORE_BLACK : 0);
    if (height == 448)
        return LISTED(name, screens) ? fill : lettering(name) ? PLACE_BAR : PLACE_MIDDLE;
    return height < 384 || LISTED(name, fitted) ? PLACE_STILL : LISTED(name, stretched) ? PLACE_COVER : fill;
}
