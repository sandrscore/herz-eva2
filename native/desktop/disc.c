/* The game disc: an image file, or a folder with the disc's files shown as one.
 * The game builds its file tables from ISO 9660 sectors and reads by sector
 * number, so a folder gets a directory of its own. Files may have any size,
 * which is what makes replacing them possible. */
#include "disc.h"
#include "platform.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SECTOR = 2048, TABLE_LSN = 20, DIRECTORIES = 32, FIRST_FILE = 400 };

typedef struct {
    char *path;                         /* or, from a mod: */
    const Mod *mod;
    const ModFile *file;
    unsigned lsn, size;
} File;

static File *files;
static int file_count, file_room;
static SDL_IOStream *image;
/* Files in use. A packed file of a mod is unpacked when it is opened, so a few of them stay open. */
static struct { SDL_IOStream *f; int index; unsigned used; } opened[8];
static unsigned use;
static unsigned char *tables;           /* sectors 16 to FIRST_FILE - 1 */
static char *folder;
static ModList replacements;
typedef struct { unsigned sector, at, lsn, size; } Moved;       /* a directory record in the image */
static Moved *moved;
static unsigned moved_first, moved_last;

static void le32(unsigned char *p, unsigned v) { p[0] = v, p[1] = v >> 8, p[2] = v >> 16, p[3] = v >> 24; }
static unsigned rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

static unsigned char *put_record(unsigned char *base, unsigned *at, const char *name, unsigned length,
                                 unsigned lsn, unsigned size, bool directory)
{
    unsigned bytes = (33 + length + 1) & ~1u;
    if (*at % SECTOR + bytes >= SECTOR)         /* a record stays in one sector */
        *at = (*at / SECTOR + 1) * SECTOR;
    unsigned char *p = base + *at;
    p[0] = bytes;
    le32(p + 2, lsn);
    le32(p + 10, size);
    p[25] = directory ? 2 : 0;
    p[32] = length;
    memcpy(p + 33, name, length);
    *at += bytes;
    return p;
}

static void add_file(File file)
{
    if (file_count == file_room)
        files = realloc(files, (file_room = file_room * 2 + 256) * sizeof(*files));
    files[file_count++] = file;
}

void disc_replace(const ModList *mods) { replacements = *mods; }

/* The first mod with this file, as "disc/EVENT/F042.HAR" */
static const ModFile *replaced(const char *name, const Mod **mod)
{
    for (int i = 0; i < replacements.count; i++) {
        const ModFile *file = mod_file(replacements.mod[i], name);
        if (file) {
            *mod = replacements.mod[i];
            return file;
        }
    }
    return NULL;
}

static SDL_IOStream *open_file(int index)
{
    int oldest = 0;
    for (int i = 0; i < (int)SDL_arraysize(opened); i++) {
        if (opened[i].f && opened[i].index == index) {
            opened[i].used = ++use;
            return opened[i].f;
        }
        if (opened[i].used < opened[oldest].used)
            oldest = i;
    }
    const File *file = &files[index];
    SDL_CloseIO(opened[oldest].f);
    opened[oldest].f = file->mod ? mod_open(file->mod, file->file) : SDL_IOFromFile(file->path, "rb");
    if (!opened[oldest].f)
        platform_fail(__FILE__, __LINE__, file->mod ? file->file->name : file->path);
    opened[oldest].index = index, opened[oldest].used = ++use;
    return opened[oldest].f;
}

static int by_name(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static bool open_folder(const char *path)
{
    int count = 0;
    char **dirs = SDL_GlobDirectory(path, "*", 0, &count);
    if (!dirs)
        return false;
    folder = SDL_strdup(path);
    tables = calloc(FIRST_FILE - 16, SECTOR);
    unsigned char *volume = tables, *paths = tables + (TABLE_LSN - 16) * SECTOR;
    unsigned char *root = paths + SECTOR;
    unsigned path_bytes = 10, root_bytes = 0, next = TABLE_LSN + 2, lsn = FIRST_FILE;
    paths[0] = 1, paths[6] = 1;                 /* the root */
    put_record(root, &root_bytes, "\0", 1, TABLE_LSN + 1, SECTOR, true);
    put_record(root, &root_bytes, "\1", 1, TABLE_LSN + 1, SECTOR, true);
    qsort(dirs, count, sizeof(*dirs), by_name);
    for (int d = 0; d < count; d++) {
        unsigned length = strlen(dirs[d]);
        char *sub = NULL;
        SDL_PathInfo info;
        SDL_asprintf(&sub, "%s/%s", path, dirs[d]);
        if (!strpbrk(dirs[d], "/\\") && length <= 8 && SDL_GetPathInfo(sub, &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
            int n = 0;
            char **names = SDL_GlobDirectory(sub, "*", 0, &n);
            unsigned char *base = tables + (next - 16) * SECTOR, *p = paths + path_bytes;
            unsigned at = 0;
            p[0] = length;
            le32(p + 2, next);
            p[6] = 1;
            for (unsigned i = 0; i < length; i++)
                p[8 + i] = SDL_toupper(dirs[d][i]);
            path_bytes += (length + 9) & ~1u;
            unsigned char *self = put_record(base, &at, "\0", 1, next, 0, true);
            put_record(base, &at, "\1", 1, TABLE_LSN + 1, SECTOR, true);
            qsort(names, n, sizeof(*names), by_name);
            for (int i = 0; i < n; i++) {
                char upper[20], *full = NULL;
                SDL_asprintf(&full, "%s/%s", sub, names[i]);
                if (strlen(names[i]) > 13 || !SDL_GetPathInfo(full, &info) || info.type != SDL_PATHTYPE_FILE) {
                    SDL_free(full);
                    continue;
                }
                SDL_snprintf(upper, sizeof(upper), "%s;1", names[i]);
                SDL_strupr(upper);
                char other[40];
                const Mod *mod = NULL;
                SDL_snprintf(other, sizeof(other), "disc/%s/%s", dirs[d], names[i]);
                const ModFile *instead = replaced(other, &mod);
                if (instead)
                    SDL_free(full), full = NULL, info.size = instead->size;
                if (at + SECTOR >= (FIRST_FILE - next) * SECTOR)
                    platform_fail(__FILE__, __LINE__, "disc directory size");
                put_record(base, &at, upper, strlen(upper), lsn, info.size, false);
                add_file((File){full, mod, instead, lsn, info.size});
                lsn += (info.size + SECTOR - 1) / SECTOR;
            }
            unsigned sectors = at / SECTOR + 1;
            le32(self + 10, sectors * SECTOR);
            put_record(root, &root_bytes, (char *)p + 8, length, next, sectors * SECTOR, true);
            next += sectors;
            if (root_bytes > SECTOR - 64)
                platform_fail(__FILE__, __LINE__, "too many folders");
            SDL_free(names);
        }
        SDL_free(sub);
    }
    SDL_free(dirs);
    memcpy(volume + 156, root, 34);
    le32(volume + 0x84, path_bytes);
    le32(volume + 0x8C, TABLE_LSN);
    return file_count > 0;
}

static bool find(const char *path, unsigned *lsn, unsigned *size, Moved *record);

/* Give the replaced files of a disc image a place after its end. */
static void move_files(void)
{
    unsigned next = SDL_GetIOSize(image) / SECTOR + 1;
    int n = 0, room = 1;
    for (int i = 0; i < replacements.count; i++)
        room += replacements.mod[i]->file_count;
    Moved *all = malloc(room * sizeof(*all));
    for (int i = 0; i < replacements.count; i++) {
        const Mod *m = replacements.mod[i], *first;
        const size_t inside = strlen(m->inside);
        for (int k = 0; k < m->file_count; k++) {
            const ModFile *file = &m->files[k];
            unsigned lsn, size;
            if (strlen(file->name) < inside || SDL_strncasecmp(file->name + inside, "disc/", 5) || replaced(file->name + inside, &first) != file)
                continue;
            char *name = SDL_strdup(file->name + inside + 5);
            for (char *p = name; *p; p++)
                *p = *p == '/' ? '\\' : SDL_toupper(*p);
            if (strchr(name, '\\') && find(name, &lsn, &size, &all[n])) {
                all[n].lsn = next, all[n].size = file->size;
                add_file((File){NULL, m, file, next, file->size});
                next += (file->size + SECTOR - 1) / SECTOR;
                moved_first = n ? SDL_min(moved_first, all[n].sector) : all[n].sector;
                moved_last = SDL_max(moved_last, all[n].sector);
                n++;
            } else {
                fprintf(stderr, "Mod %s: the disc has no %s\n", m->id, name);
            }
            SDL_free(name);
        }
    }
    moved = all;                                /* disc_read uses it from here on */
}

bool disc_open(const char *path)
{
    static const char program[] = "SLPS_252.99";
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(path, &info))
        return false;
    if (info.type == SDL_PATHTYPE_DIRECTORY)
        return open_folder(path);
    size_t length = strlen(path), start = length;
    while (start && !strchr("/\\", path[start - 1]))
        start--;
    if (!SDL_strcasecmp(path + start, program)) {       /* its folder */
        char *parent = start ? SDL_strndup(path, start) : SDL_strdup(".");
        bool opened = open_folder(parent);
        SDL_free(parent);
        return opened;
    }
    image = SDL_IOFromFile(path, "rb");
    if (image)
        move_files();
    return image != NULL;
}

void disc_close(void)
{
    SDL_CloseIO(image);
    for (unsigned i = 0; i < SDL_arraysize(opened); i++)
        SDL_CloseIO(opened[i].f);
    memset(opened, 0, sizeof(opened));
    for (int i = 0; i < file_count; i++)
        SDL_free(files[i].path);
    free(files);
    free(tables);
    free(moved);
    moved = NULL, moved_last = 0;
    SDL_free(folder);
    image = NULL, files = NULL, tables = NULL, folder = NULL;
    file_count = file_room = 0;
}

static bool read_at(SDL_IOStream *f, Sint64 at, void *out, size_t size)
{
    size_t got = SDL_SeekIO(f, at, SDL_IO_SEEK_SET) == at ? SDL_ReadIO(f, out, size) : 0;
    memset((char *)out + got, 0, size - got);   /* the end of a file's last sector */
    return got == size;
}

void disc_read(unsigned lsn, unsigned sectors, void *buffer)
{
    char *out = buffer;
    if (image && (!file_count || lsn < files[0].lsn)) {
        read_at(image, (Sint64)lsn * SECTOR, out, (size_t)sectors * SECTOR);
        for (int i = 0; moved && lsn <= moved_last && lsn + sectors > moved_first && i < file_count; i++)
            if (moved[i].sector - lsn < sectors) {
                unsigned char *record = (unsigned char *)out + (moved[i].sector - lsn) * SECTOR + moved[i].at;
                le32(record + 2, moved[i].lsn);
                le32(record + 10, moved[i].size);
            }
        return;
    }
    while (sectors) {
        if (!image && lsn < FIRST_FILE) {
            if (lsn >= 16)
                memcpy(out, tables + (lsn - 16) * SECTOR, SECTOR);
            else
                memset(out, 0, SECTOR);
            lsn++, sectors--, out += SECTOR;
            continue;
        }
        int low = 0, high = file_count - 1;
        while (low < high) {
            int mid = (low + high + 1) / 2;
            if (files[mid].lsn <= lsn)
                low = mid;
            else
                high = mid - 1;
        }
        unsigned length = (files[low].size + SECTOR - 1) / SECTOR, from = lsn - files[low].lsn, n = 1;
        if (from < length) {
            n = SDL_min(sectors, length - from);
            read_at(open_file(low), (Sint64)from * SECTOR, out, (size_t)n * SECTOR);
        } else {
            memset(out, 0, SECTOR);
        }
        lsn += n, sectors -= n, out += (size_t)n * SECTOR;
    }
}

/* Find a file by its path, as "MOVIE\OPENING.PSS;1" or "MOVIE/OPENING.PSS". The version does not matter. */
static bool find(const char *path, unsigned *lsn, unsigned *size, Moved *record)
{
    unsigned char sector[SECTOR];
    disc_read(16, 1, sector);
    if (memcmp(sector + 1, "CD001", 5) && !folder)
        return false;                           /* not a disc image */
    *lsn = rd32(sector + 156 + 2), *size = rd32(sector + 156 + 10);     /* the root */
    while (*path == '\\')
        path++;
    while (*path) {
        size_t length = strcspn(path, "\\/;");
        unsigned from = *lsn, to = from + (*size + SECTOR - 1) / SECTOR;
        bool found = false;
        while (from < to && !found) {
            disc_read(from++, 1, sector);
            for (unsigned at = 0; at + 34 <= SECTOR && at + sector[at] <= SECTOR && sector[at] >= 34 && !found; at += sector[at]) {
                const unsigned char *name = sector + at + 33;
                unsigned n = sector[at + 32];
                if (n >= length && !memcmp(name, path, length) && (n == length || name[length] == ';'))
                    *lsn = rd32(sector + at + 2), *size = rd32(sector + at + 10), *record = (Moved){from - 1, at, 0, 0}, found = true;
            }
        }
        if (!found)
            return false;
        path += length;
        path += *path == ';' ? strlen(path) : *path == '\\' || *path == '/';
    }
    return true;
}

void *disc_file(const char *path, size_t *size)
{
    unsigned lsn, bytes;
    Moved record;
    if (!find(path, &lsn, &bytes, &record))
        return NULL;
    char *data = SDL_malloc((size_t)bytes + SECTOR);
    if (!data)
        return NULL;
    disc_read(lsn, (bytes + SECTOR - 1) / SECTOR, data);
    *size = bytes;
    return data;
}

/* The game executable from the disc's root. */
void *disc_executable(size_t *size)
{
    if (folder) {
        char *path = NULL;
        SDL_asprintf(&path, "%s/SLPS_252.99", folder);
        void *data = SDL_LoadFile(path, size);
        SDL_free(path);
        return data;
    }
    return disc_file("SLPS_252.99", size);
}

/* libcdvd. Reads finish at once. */
CROSS int sceCdInit(int mode) { (void)mode; return 1; }
CROSS int sceCdMmode(int media) { (void)media; return 1; }
CROSS int sceCdGetDiskType(void) { return 0x14; }
CROSS int sceCdGetError(void) { return 0; }
CROSS int sceCdSync(int mode) { (void)mode; return 0; }
CROSS int func_001962F0(int mode) { (void)mode; return 2; }     /* sceCdDiskReady */
CROSS void func_0019DEC8(void) {}                               /* sceFsReset */
CROSS int func_001966D8(void) { return 1; }                     /* sceCdBreak */
CROSS int sceCdRead(unsigned lsn, unsigned sectors, void *buffer, const void *mode)
{
    (void)mode;
    disc_read(lsn, sectors, buffer);
    return 1;
}

static unsigned stream;
void disc_keep(Keep *k) { KEEP(k, stream); }
typedef struct { unsigned lsn, size; char name[16]; unsigned char date[8]; unsigned flag; } CdFile;
CROSS int sceCdSearchFile(CdFile *file, const char *path)
{
    Moved record;
    return find(path, &file->lsn, &file->size, &record);
}
CROSS int sceCdStInit(unsigned size, unsigned banks, void *buffer) { (void)size; (void)banks; (void)buffer; return 1; }
CROSS int sceCdStStart(unsigned lsn, const void *mode) { (void)mode; stream = lsn; return 1; }
CROSS int sceCdStStop(void) { return 1; }
CROSS int sceCdStRead(unsigned sectors, void *buffer, unsigned mode, unsigned *error)
{
    (void)mode;
    disc_read(stream, sectors, buffer);
    stream += sectors;
    *error = 0;
    return sectors;
}

typedef struct { unsigned char stat, second, minute, hour, pad, day, month, year; } CdClock;
bool disc_fixed_clock;                  /* the game takes its random numbers from the date */
CROSS int sceCdReadClock(CdClock *c)
{
    SDL_Time now;
    SDL_DateTime t;
    if (disc_fixed_clock ? !SDL_TimeToDateTime(1067000000ll * SDL_NS_PER_SECOND, &t, false) :
        !SDL_GetCurrentTime(&now) || !SDL_TimeToDateTime(now, &t, true))
        return 0;
#define BCD(x) ((x) / 10 << 4 | (x) % 10)
    *c = (CdClock){0, BCD(t.second), BCD(t.minute), BCD(t.hour), 0, BCD(t.day), BCD(t.month), BCD(t.year % 100)};
    return 1;
}
