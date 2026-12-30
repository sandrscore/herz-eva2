/* A portable version replaces itself (unpack.h). */
#include "unpack.h"
#include "inflate.h"
#include "mods.h"
#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <sys/stat.h>
#endif

enum { MOST = 100, LARGEST = 512 << 20 };
typedef struct { char *name; void *data; size_t size; bool runs; } File;
typedef struct { File file[MOST]; int count; } Files;

static bool add(Files *f, const char *name, void *data, size_t size, bool runs)
{
    if (f->count == MOST || !data) {
        SDL_free(data);
        return false;
    }
    f->file[f->count++] = (File){SDL_strdup(name), data, size, runs};
    return true;
}

static bool read_zip(const char *path, Files *f)
{
    Mod m = {.path = (char *)path, .archive = true};
    bool good = mod_list_archive(&m);
    for (int i = 0; i < m.file_count; i++) {
        size_t size = 0;
        SDL_IOStream *in = good ? mod_open(&m, &m.files[i]) : NULL;
        void *data = in ? SDL_LoadFile_IO(in, &size, true) : NULL;
        good = add(f, m.files[i].name, data, size, false);
        SDL_free(m.files[i].name);
    }
    SDL_free(m.files);
    return good;
}

/* Only what tools/release.py writes: no gzip extras, short names and plain files */
static bool read_tar(const Uint8 *in, size_t packed, Files *f)
{
    enum { HEAD = 10, TAIL = 8, BLOCK = 512 };
    if (packed < HEAD + TAIL || memcmp(in, "\x1f\x8b\x08", 4))
        return false;
    const Uint8 *end = in + packed - TAIL;
    const Uint32 checksum = end[0] | end[1] << 8 | end[2] << 16 | (Uint32)end[3] << 24;
    const size_t size = end[4] | end[5] << 8 | end[6] << 16 | (size_t)end[7] << 24;
    char *tar = size <= LARGEST ? SDL_malloc(size + 1) : NULL;
    bool good = tar && desktop_inflate(tar, size, in + HEAD, packed - HEAD - TAIL) && SDL_crc32(0, tar, size) == checksum;
    for (size_t at = 0; good && size - at >= BLOCK && tar[at];) {
        const char *head = tar + at;
        char name[101] = "", number[13] = "";
        memcpy(name, head, 100), memcpy(number, head + 124, 12);
        const Uint64 length = SDL_strtoull(number, NULL, 8);
        SDL_strlcpy(number, head + 100, 8);
        at += BLOCK;
        good = (head[156] == '0' || !head[156]) && !head[345] && length <= size - at;
        if (!good)
            break;
        void *data = SDL_malloc(length + 1);
        if (data)
            memcpy(data, tar + at, length);
        good = add(f, name, data, length, SDL_strtoul(number, NULL, 8) & 0100);
        at += SDL_min((length + BLOCK - 1) / BLOCK * BLOCK, size - at);
    }
    SDL_free(tar);
    return good;
}

/* Everything is in the folder HERZ. What follows it, or NULL if it leads elsewhere */
static const char *inside(const char *name)
{
    if (strncmp(name, "HERZ/", 5) || !name[5] || strstr(name, "..") || strstr(name, "//") || strpbrk(name, ":\\"))
        return NULL;
    return name + 5;
}

static bool of_the_player(const char *name)
{
    static const char *const kept[] = {"portable.txt", "saves/", "settings/", "mods/", "updates/"};
    for (unsigned i = 0; i < SDL_arraysize(kept); i++)
        if (!SDL_strncasecmp(name, kept[i], strlen(kept[i])))
            return true;
    return false;
}

static char *joined(const char *a, const char *b, const char *c)
{
    const size_t room = strlen(a) + strlen(b) + strlen(c) + 1;
    char *out = SDL_malloc(room);
    if (out)
        SDL_snprintf(out, room, "%s%s%s", a, b, c);
    return out;
}

/* The folders on the way to a file. SDL makes all of them. HERZ's own ends with a backslash on Windows. */
static bool make_way(const char *path)
{
    size_t end = strlen(path);
    while (end && path[end] != '/' && path[end] != '\\')
        end--;
    char *folder = SDL_strndup(path, end);
    const bool good = SDL_CreateDirectory(folder);
    SDL_free(folder);
    return good;
}

static bool move(const char *from, const char *to)
{
    bool good = make_way(to) && SDL_RenamePath(from, to);
    for (int i = 0; i < 20 && !good; i++) {     /* Windows' virus scanner may have it for a moment */
        SDL_Delay(50);
        good = SDL_RenamePath(from, to);
    }
    if (!good)
        fprintf(stderr, "%s could not be moved: %s\n", from, SDL_GetError());
    return good;
}

static bool write_new(const File *f, const char *path)
{
    bool good = make_way(path) && SDL_SaveFile(path, f->data, f->size);
#ifndef _WIN32
    good = good && !chmod(path, f->runs ? 0755 : 0644);
#endif
    if (!good)
        fprintf(stderr, "%s could not be written\n", path);
    return good;
}

/* One file goes to `old` and the new one takes its place, or the other way round. lost: the old one is still in `old` after a failure. */
static bool swap(const char *name, const char *folder, const char *work, bool back, bool *lost)
{
    char *here = joined(folder, name, ""), *new = joined(work, "new/", name), *old = joined(work, "old/", name);
    const bool was = SDL_GetPathInfo(back ? old : here, NULL);
    bool good;
    if (back)
        good = move(here, new) && (!was || move(old, here));
    else if ((good = !was || move(here, old)) && !(good = move(new, here)) && was && !move(old, here))
        *lost = true;
    SDL_free(here), SDL_free(new), SDL_free(old);
    return good;
}

bool unpack_over(const char *archive, const char *folder, const char *work, const char *program, SDL_AtomicInt *stop)
{
    Files all = {0};
    size_t packed = 0;
    Uint8 *data = SDL_LoadFile(archive, &packed);
    bool good = data && (packed > 2 && !memcmp(data, "PK", 2) ? read_zip(archive, &all) : read_tar(data, packed, &all)), whole = false;
    SDL_free(data);
    for (int i = 0; i < all.count && good && !SDL_GetAtomicInt(stop); i++) {
        const char *name = inside(all.file[i].name);
        good = name != NULL;
        if (!name || of_the_player(name))
            continue;
        whole |= !strcmp(name, program);
        char *path = joined(work, "new/", name);
        good = write_new(&all.file[i], path);
        SDL_free(path);
    }
    good = good && whole && !SDL_GetAtomicInt(stop);
    int done = 0;
    bool lost = false;                          /* an old file could not come back */
    for (; done < all.count && good; done++) {
        const char *name = inside(all.file[done].name);
        if (!of_the_player(name) && !(good = swap(name, folder, work, false, &lost)))
            break;
    }
    while (!good && done-- > 0)
        if (!of_the_player(inside(all.file[done].name)))
            lost |= !swap(inside(all.file[done].name), folder, work, true, &lost);
    for (int i = 0; !lost && i < 2; i++) {
        char *path = joined(work, i ? "old" : "new", "");
        unpack_remove(path);
        SDL_free(path);
    }
    for (int i = 0; i < all.count; i++)
        SDL_free(all.file[i].name), SDL_free(all.file[i].data);
    return good;
}

static SDL_EnumerationResult SDLCALL remove_one(void *data, const char *folder, const char *name)
{
    (void)data;
    char *path = joined(folder, name, "");
    unpack_remove(path);
    SDL_free(path);
    return SDL_ENUM_CONTINUE;
}

bool unpack_remove(const char *path)
{
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(path, &info))
        return true;
    if (info.type == SDL_PATHTYPE_DIRECTORY)
        SDL_EnumerateDirectory(path, remove_one, NULL);
    return SDL_RemovePath(path);
}
