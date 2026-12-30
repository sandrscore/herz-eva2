#include "archive.h"
#include "platform.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern CROSS unsigned short func_001139F8(const char *name);
static void put(Uint8 *p, unsigned x) { p[0] = x; p[1] = x >> 8; }

int main(int argc, char **argv)
{
    /* One named, uncompressed 16x16 image. Empty hash slots must be skipped. */
    _Alignas(4) Uint8 data[40 + 20 + 36 + 256 + 1032] = "HGAR";
    put(data + 4, 3);
    put(data + 6, 1);
    put(data + 8, 40);
    unsigned short hash = func_001139F8("test.zpt");
    put(data + 12 + 4 * (hash % 2), hash);
    memcpy(data + 24, "test.zpt", 9);
    put(data + 56, sizeof(data) - 60);
    Uint8 *tex = data + 60;
    memcpy(tex, "HGPT", 4);
    put(tex + 4, 12);
    put(tex + 14, 0x13);
    put(tex + 16, 16);
    put(tex + 18, 16);
    memcpy(tex + 28, "PPD\0\10\0\10\0", 8);
    tex[36] = 8;
    memcpy(tex + 292, "PPD\0\20\0\20\0", 8);
    memcpy(tex + 300 + 16 * 4, "\1\2\3\100", 4);
    SDL_Surface *s = desktop_texture(data, sizeof(data), "test.zpt");
    assert(s && s->w == 16 && s->h == 16);
    assert(!memcmp(s->pixels, "\1\2\3\200", 4));
    SDL_DestroySurface(s);
    for (size_t n = 0; n < sizeof(data); n++)
        assert(!desktop_texture(data, n, "test.zpt") && !desktop_picture(data, n, "test.zpt") && !desktop_picture(tex, SDL_min(n, sizeof(data) - 61), NULL));
    /* Without the game's lookup the names are the ones the members begin with. */
    assert(!desktop_picture(data, sizeof(data), "test.zpt"));
    memcpy(data + 40, "test    .zpt", 12);
    for (int i = 0; i < 2; i++) {
        s = i ? desktop_picture(tex, sizeof(data) - 60, NULL) : desktop_picture(data, sizeof(data), "TEST.zpt");
        assert(s && s->w == 16 && !memcmp(s->pixels, "\1\2\3\200", 4));
        SDL_DestroySurface(s);
    }
    assert(!desktop_picture(data, sizeof(data), "test.zp") && !desktop_picture(data, sizeof(data), "test.zptt") && !desktop_picture(data, sizeof(data), ""));
    assert(!desktop_texture(data, sizeof(data), "absent"));
    put(data + 14 + 4 * (hash % 2), 0xffff);
    assert(!desktop_texture(data, sizeof(data), "test.zpt"));
    if (argc == 3) {
        size_t bytes;
        void *archive = desktop_load(argv[1], &bytes);
        assert(archive);
        char name[64];
        SDL_strlcpy(name, argv[2], sizeof(name));   /* arguments lie in high memory */
        s = desktop_texture(archive, bytes, name);
        assert(s);
        for (int y = 0; y < s->h; y++)
            assert(fwrite((Uint8 *)s->pixels + s->pitch * y, 4, s->w, stdout) == (size_t)s->w);
        SDL_DestroySurface(s);
        platform_free(archive, (unsigned)bytes);
    } else {
        puts("HGAR and HGPT tests passed");
    }
    return 0;
}
