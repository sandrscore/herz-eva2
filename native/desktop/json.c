/* Reads JSON as it is needed here (json.h) */
#include "json.h"
#include <SDL3/SDL.h>
#include <string.h>

const char *json_space(const char *p) { while (*p && (Uint8)*p <= ' ') p++; return p; }

const char *json_text(const char *p, char *out, size_t room)
{
    size_t n = 0;
    if (*p++ != '"')
        return NULL;
    while (*p != '"') {
        char piece[5] = {*p++};
        int length = 1;
        if ((Uint8)piece[0] < ' ' && piece[0] != '\t')  /* also the end of the file */
            return NULL;
        if (piece[0] == '\\') {
            static const char from[] = "\"\\/bfnrt", to[] = "\"\\/   \n  ";
            const char kind = *p, *at = kind ? strchr(from, kind) : NULL;
            if (at) {
                piece[0] = to[at - from], p++;
            } else if (kind == 'u') {
                Uint32 code = 0;
                for (int part = 0; part < 2; part++) {
                    Uint32 unit = 0;
                    for (int i = 0; i < 4; i++) {
                        const char c = p[1 + i];
                        if (!SDL_isxdigit(c))
                            return NULL;
                        unit = unit << 4 | (c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
                    }
                    p += 5;
                    code = part ? 0x10000 + ((code & 0x3FF) << 10) + (unit & 0x3FF) : unit;
                    if (part || unit < 0xD800 || unit > 0xDBFF || p[0] != '\\' || p[1] != 'u')
                        break;
                    p++;
                }
                length = (int)(SDL_UCS4ToUTF8(code ? code : ' ', piece) - piece);
            } else {
                return NULL;
            }
        }
        if (out && n + length < room)
            memcpy(out + n, piece, length), n += length;
        else
            room = 0;                           /* a letter is not cut in two */
    }
    if (out)
        out[n] = 0;
    return p + 1;
}

const char *json_value(const char *p)
{
    int depth = 0;
    do {
        p = json_space(p);
        if (*p == '"') {
            if (!(p = json_text(p, NULL, 0)))
                return NULL;
        } else if (*p == '{' || *p == '[') {
            depth++, p++;
        } else if (*p == '}' || *p == ']') {
            depth--, p++;
        } else if (depth && (*p == ',' || *p == ':')) {
            p++;
        } else {
            const size_t n = strcspn(p, " \t\r\n,:{}[]\"");
            if (!n)
                return NULL;
            p += n;
        }
    } while (depth > 0);
    return depth < 0 ? NULL : p;
}
