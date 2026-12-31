#ifndef EVA2_DESKTOP_JSON_H
#define EVA2_DESKTOP_JSON_H
#include <stddef.h>

/* Steps through JSON. Each takes the place it has got to and returns the one after what it read, or NULL if that is no JSON. */
const char *json_space(const char *p);                          /* past spaces and the like */
const char *json_text(const char *p, char *out, size_t room);   /* past a text in quotes, which goes to `out` as UTF-8 without its line ends, if there is one. Cut to fit */
const char *json_value(const char *p);                          /* past any value, however deep */

#endif
