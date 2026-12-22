/* Memory card in slot 1: a folder with the card's files, as other tools export
 * them (BISLPS-25299-01/BISLPS-25299-01 and so on). Commands finish at once. */
#include "card.h"
#include "platform.h"
#include <SDL3/SDL.h>
#include <string.h>

/* sceMcTblGetDir */
typedef struct {
    unsigned char created[8], modified[8];
    unsigned size;
    unsigned short attributes, reserved;
    unsigned reserved2, application;
    char name[32];
} Entry;
_Static_assert(sizeof(Entry) == 64, "library layout");

enum { OPEN = 2, CLOSE, SEEK, READ, WRITE, FLUSH = 0xA, MKDIR, CHDIR, GETDIR, FILEINFO, DELETE, FORMAT,
       UNFORMAT, SPACE, RENAME, NO_ENTRY = -4, DENIED = -5, OTHER_SLOT = -10 };

static char *root;
static char current[256];
static SDL_IOStream *open_files[4];
static int command, outcome;

bool card_open(const char *path)
{
    SDL_free(root);
    root = SDL_strdup(path);
    return SDL_CreateDirectory(path);
}

static int done(int which, int value)
{
    command = which;
    outcome = value;
    return 0;
}

/* The PC path of a card path. Free with SDL_free. */
static char *full(const char *name)
{
    char *path = NULL;
    if (strstr(name, ".."))
        name = "";
    SDL_asprintf(&path, "%s/%s%s%s", root, *name == '/' ? "" : current, *current && *name != '/' ? "/" : "",
                 name + (*name == '/'));
    return path;
}

CROSS int sceMcInit(void) { return 0; }
CROSS int func_001ADCB8(int port) { (void)port; return 1; }     /* sceMcGetSlotMax */

CROSS int sceMcSync(int mode, int *which, int *result)
{
    (void)mode;
    if (!command)
        return -1;
    if (which)
        *which = command;
    if (result)
        *result = outcome;
    command = 0;
    return 1;
}

CROSS int sceMcGetInfo(int port, int slot, int *type, int *space, int *format)
{
    static int known[2];
    bool here = port == 0 && slot == 0;
    if (type)
        *type = here ? 2 : 0;
    if (space)
        *space = here ? 7900 : 0;
    if (format)
        *format = here;
    int first = here && !known[0] ? -1 : 0;     /* -1: a formatted card was inserted */
    known[0] |= here;
    return done(1, here ? first : OTHER_SLOT);
}

CROSS int sceMcChdir(int port, int slot, const char *name, char *now)
{
    (void)slot;
    char *path = full(name);
    SDL_PathInfo info;
    int result = port ? OTHER_SLOT : SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY ? 0 : NO_ENTRY;
    if (!result) {
        size_t skip = strlen(root) + 1;
        SDL_strlcpy(current, strlen(path) > skip ? path + skip : "", sizeof(current));
        for (size_t n = strlen(current); n && current[n - 1] == '/'; n--)
            current[n - 1] = 0;
        if (now)
            SDL_snprintf(now, 256, "/%s", current);
    }
    SDL_free(path);
    return done(CHDIR, result);
}

CROSS int sceMcMkdir(int port, int slot, const char *name)
{
    (void)slot;
    char *path = full(name);
    int result = port ? OTHER_SLOT : SDL_GetPathInfo(path, NULL) ? NO_ENTRY : SDL_CreateDirectory(path) ? 0 : DENIED;
    SDL_free(path);
    return done(MKDIR, result);
}

CROSS int sceMcDelete(int port, int slot, const char *name)
{
    (void)slot;
    char *path = full(name);
    int result = port ? OTHER_SLOT : !SDL_GetPathInfo(path, NULL) ? NO_ENTRY : SDL_RemovePath(path) ? 0 : DENIED;
    SDL_free(path);
    return done(DELETE, result);
}

CROSS int sceMcRename(int port, int slot, const char *name, const char *to)
{
    (void)slot;
    char *from = full(name), *path = full(to);
    int result = port ? OTHER_SLOT : SDL_RenamePath(from, path) ? 0 : NO_ENTRY;
    SDL_free(from);
    SDL_free(path);
    return done(RENAME, result);
}

CROSS int sceMcOpen(int port, int slot, const char *name, int mode)
{
    (void)slot;
    char *path = full(name);
    int result = port ? OTHER_SLOT : DENIED;
    for (int i = 0; !port && i < 4; i++)
        if (!open_files[i]) {
            bool exists = SDL_GetPathInfo(path, NULL);
            open_files[i] = SDL_IOFromFile(path, !(mode & 2) ? "rb" : exists ? "r+b" : mode & 0x200 ? "w+b" : "r+b");
            result = open_files[i] ? i : NO_ENTRY;
            break;
        }
    SDL_free(path);
    return done(OPEN, result);
}

CROSS int sceMcClose(int fd)
{
    int result = SDL_CloseIO(open_files[fd]) ? 0 : DENIED;
    open_files[fd] = NULL;
    return done(CLOSE, result);
}

CROSS int sceMcSeek(int fd, int offset, int origin) { return done(SEEK, SDL_SeekIO(open_files[fd], offset, (SDL_IOWhence)origin)); }
CROSS int sceMcRead(int fd, void *out, int size) { return done(READ, SDL_ReadIO(open_files[fd], out, size)); }
CROSS int sceMcWrite(int fd, const void *data, int size) { return done(WRITE, SDL_WriteIO(open_files[fd], data, size)); }
CROSS int sceMcFlush(int fd) { return done(FLUSH, SDL_FlushIO(open_files[fd]) ? 0 : DENIED); }

/* The folder is the card, so these would delete the player's other saves. */
CROSS int sceMcFormat(int port, int slot) { (void)slot; return done(FORMAT, port ? OTHER_SLOT : 0); }
CROSS int sceMcUnformat(int port, int slot) { (void)slot; return done(UNFORMAT, port ? OTHER_SLOT : DENIED); }
CROSS int sceMcGetEntSpace(int port, int slot, const char *name) { (void)slot; (void)name; return done(SPACE, port ? OTHER_SLOT : 100); }
CROSS int sceMcSetFileInfo(int port, int slot, const char *name, const void *info, unsigned valid)
{
    (void)slot; (void)name; (void)info; (void)valid;
    return done(FILEINFO, port ? OTHER_SLOT : 0);
}

static void card_time(unsigned char *out, SDL_Time time)
{
    SDL_DateTime t;
    if (SDL_TimeToDateTime(time, &t, true)) {
        unsigned char v[8] = {0, t.second, t.minute, t.hour, t.day, t.month, t.year & 0xFF, t.year >> 8};
        memcpy(out, v, 8);
    }
}

CROSS int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int room, Entry *out)
{
    static char **names;
    static int count, next;
    static char *folder;
    if (port || slot)
        return done(GETDIR, OTHER_SLOT);
    if (!(mode & 1)) {                          /* 1 continues the last listing */
        char *path = full(name), *pattern = strrchr(path, '/');
        *pattern++ = 0;
        SDL_free(names);
        SDL_free(folder);
        folder = SDL_strdup(path);
        names = SDL_GlobDirectory(path, pattern, 0, &count);
        next = 0;
        SDL_free(path);
    }
    int n = 0;
    for (; names && next < count && n < room; next++) {
        char *path = NULL;
        SDL_PathInfo info;
        SDL_asprintf(&path, "%s/%s", folder, names[next]);
        if (!strchr(names[next], '/') && strlen(names[next]) < 32 && SDL_GetPathInfo(path, &info)) {
            Entry *e = &out[n++];
            memset(e, 0, sizeof(*e));
            card_time(e->created, info.create_time);
            card_time(e->modified, info.modify_time);
            e->size = info.type == SDL_PATHTYPE_DIRECTORY ? 0 : (unsigned)info.size;
            e->attributes = info.type == SDL_PATHTYPE_DIRECTORY ? 0x8427 : 0x8497;
            SDL_strlcpy(e->name, names[next], sizeof(e->name));
        }
        SDL_free(path);
    }
    return done(GETDIR, n);
}
