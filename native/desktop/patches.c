/* What mods change in the program (patches.h). Changed disc files are served by disc.c. The rest is here: the
 * program's data tables are patched when they are loaded, and the texts in the C source,
 * which gamecc.py lists and gives spare room, are replaced at the start. */
#include "patches.h"
#include "platform.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u32 text, room, where, zero; } Text;       /* PC addresses. 16 bytes, like the ends on Windows */
extern const Text __start_texts_data[], __stop_texts_data[];

typedef struct { const char *where, *new; u32 where_size, new_size; Uint64 old; } Entry;       /* old: the mark of the original text */

int desktop_word_wrap;                      /* hhtext.c breaks lines between words */
static bool ascii_numbers;
static char *original;                      /* what the texts were, one after the other */

/* FNV-1a */
static Uint64 mark(const char *text, u32 size)
{
    Uint64 sum = 0xCBF29CE484222325ull;
    while (size--)
        sum = (sum ^ (u8)*text++) * 0x100000001B3ull;
    return sum;
}

static int by_text(const void *a, const void *b)
{
    const Entry *x = a, *y = b;
    int d = memcmp(x->where, y->where, SDL_min(x->where_size, y->where_size));
    if (d || x->where_size != y->where_size)
        return d ? d : x->where_size < y->where_size ? -1 : 1;
    return x->old < y->old ? -1 : x->old > y->old;
}

/* Every text of the C source with its room, to `original` or back */
static void keep_texts(bool back)
{
    size_t size = 0;
    for (const Text *t = __start_texts_data; t < __stop_texts_data; t++)
        size += t->text ? t->room : 0;
    if (!original)
        original = SDL_malloc(size + 1);
    char *at = original;
    for (const Text *t = __start_texts_data; t < __stop_texts_data; t++) {
        char *text = (char *)(uintptr_t)t->text;
        if (!text)
            continue;
        memcpy(back ? text : at, back ? at : text, t->room);
        at += t->room;
    }
}

void patches_leave(void)
{
    if (original)
        keep_texts(true);
    desktop_word_wrap = ascii_numbers = false;
}

static bool replace_texts(const u8 *data, size_t size)
{
    size_t at = 12;
    if (size < 12 || (memcmp(data, "E2TEXT2", 8) && memcmp(data, "E2TEXT1", 8)))
        return false;
    const bool first = data[6] == '1';          /* it has the original itself, not its mark */
    const u32 count = SDL_Swap32LE(*(const u32 *)(data + 8));
    Entry *entries = count <= size / 6 ? SDL_calloc(count + 1, sizeof(*entries)) : NULL;
    for (u32 i = 0; entries && i < count; i++) {
        u32 n[3];
        for (int k = 0; k < 3 && at + 6 <= size; k++)
            n[k] = data[at + 2 * k] | data[at + 2 * k + 1] << 8;
        if (at + 6 > size || (at += 6) + n[0] + n[1] + n[2] > size) {
            SDL_free(entries);
            return false;
        }
        const char *p = (const char *)data + at;
        entries[i] = (Entry){p, p + n[0] + n[1], n[0], n[2], 0};
        if (first)
            entries[i].old = mark(p + n[0], n[1]);
        else if (n[1] == 8)
            memcpy(&entries[i].old, p + n[0], 8);
        at += n[0] + n[1] + n[2];
    }
    if (!entries)
        return false;
    if (!original)
        keep_texts(false);
    SDL_qsort(entries, count, sizeof(*entries), by_text);
    for (const Text *t = __start_texts_data; t < __stop_texts_data; t++) {
        if (!t->text)                       /* the ends of the list */
            continue;
        char *text = (char *)(uintptr_t)t->text;
        const char *where = (const char *)(uintptr_t)t->where;      /* "free/im0238": that file, else all of "free" */
        Entry key = {where, NULL, strlen(where), 0, mark(text, strlen(text))};
        const Entry *e = SDL_bsearch(&key, entries, count, sizeof(key), by_text);
        if (!e) {
            key.where_size = strcspn(where, "/");
            e = SDL_bsearch(&key, entries, count, sizeof(key), by_text);
        }
        if (!e)
            continue;
        if (e->new_size >= t->room) {
            fprintf(stderr, "A text for %s has %u bytes, and there is room for %u\n", where, e->new_size, t->room - 1);
            continue;
        }
        memcpy(text, e->new, e->new_size);
        memset(text + e->new_size, 0, t->room - e->new_size);
    }
    SDL_free(entries);
    return true;
}

bool patches_texts(const Mod *mod)
{
    size_t size;
    if (mod_file(mod, "eva2.strings")) {
        u8 *data = mod_read(mod, "eva2.strings", &size);
        const bool good = data && replace_texts(data, size);
        SDL_free(data);
        if (!good)
            return false;
    }
    char *features = mod_read(mod, "eva2.runtime", &size);
    if (features) {
        desktop_word_wrap |= strstr(features, "word-wrap") != NULL;
        ascii_numbers |= strstr(features, "ascii-numbers") != NULL;
        SDL_free(features);
    }
    return true;
}

bool patches_data(const Mod *mod, u8 *data, const u8 *unpatched, u32 from, u32 room)
{
    size_t size;
    if (!mod_file(mod, "eva2.elf.patch"))
        return true;
    u8 *patch = mod_read(mod, "eva2.elf.patch", &size);
    bool good = patch && size >= 12 && (!memcmp(patch, "E2PATCH2", 8) || !memcmp(patch, "E2PATCH1", 8));
    const bool first = good && patch[7] == '1';     /* it has the old bytes themselves, not their checksum */
    for (int change = 0; good && change < 2; change++) {        /* only after all of it was looked at */
        size_t at = 12;
        for (u32 left = SDL_Swap32LE(*(u32 *)(patch + 8)); good && left; left--) {
            u32 to[2];                      /* address and length, then the checksum of the old bytes and the new ones */
            good = at + 8 <= size;
            if (!good)
                break;
            memcpy(to, patch + at, 8);
            at += 8;
            const u32 old = first ? to[1] : 4;
            good = to[0] >= from && to[1] <= room && to[0] - from <= room - to[1] && at + old + (size_t)to[1] <= size;
            if (good) {
                const u8 *is = unpatched + (to[0] - from);
                const u32 checksum = SDL_Swap32LE(SDL_crc32(0, is, to[1]));
                good = !memcmp(first ? is : (const u8 *)&checksum, patch + at, old);
            }
            if (good && change)
                memcpy(data + (to[0] - from), patch + at + old, to[1]);
            at += old + (size_t)to[1];
        }
    }
    SDL_free(patch);
    return good;
}

/* A number or area the game made for a text, in full-width characters: "Ｂ－１０" becomes "B-10". */
CROSS int desktop_ascii_digits(void) { return ascii_numbers; }

CROSS void desktop_ascii_numbers(char *text)
{
    const u8 *s = (u8 *)text;
    char *d = text;
    if (!ascii_numbers)
        return;
    while (*s) {
        if ((s[0] < 0x81 || s[0] > 0x9F) && s[0] < 0xE0) {
            *d++ = *s++;
            continue;
        }
        if (!s[1])
            break;
        int c = s[0] << 8 | s[1];
        if (c >= 0x824F && c <= 0x8258)
            *d++ = '0' + c - 0x824F;
        else if (c >= 0x8260 && c <= 0x8279)
            *d++ = 'A' + c - 0x8260;
        else if (c >= 0x8281 && c <= 0x829A)
            *d++ = 'a' + c - 0x8281;
        else if (c == 0x817C)
            *d++ = '-';
        else
            *d++ = s[0], *d++ = s[1];
        s += 2;
    }
    *d = 0;
}
