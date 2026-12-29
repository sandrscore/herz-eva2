/* The saves, and the memory card library on top of them. Each scenario has a folder of its own with
 * the files as other tools export them (scenario 01/BISLPS-25299-01/BISLPS-25299-01 and so on).
 * The game's card in slot 1 is the folder of one scenario. Commands finish at once. */
#include "card.h"
#include "platform.h"
#include "desktop_saves.h"
#include <SDL3/SDL.h>
#include <stddef.h>
#include <string.h>
#ifdef _WIN32
#include <sys/utime.h>
#else
#include <utime.h>
#endif

/* sceMcTblGetDir */
typedef struct {
    unsigned char created[8], modified[8];
    unsigned size;
    unsigned short attributes, reserved;
    unsigned reserved2, application;
    char name[32];
} Entry;
_Static_assert(sizeof(Entry) == 64, "library layout");
_Static_assert(sizeof(SaveFile) == 80 && offsetof(SaveFile, time) == 72, "the same in the game's code");

enum { OPEN = 2, CLOSE, SEEK, READ, WRITE, FLUSH = 0xA, MKDIR, CHDIR, GETDIR, FILEINFO, DELETE, FORMAT,
       UNFORMAT, SPACE, RENAME, NO_ENTRY = -4, DENIED = -5, OTHER_SLOT = -10 };

#define SAVE "BISLPS-25299-"
#define SAVE_SIZE 0xACED8       /* the game state and the four files of its icon */
#define SCENARIO_AT 0x58726     /* the scenario's number in the game state */

static char *root, *card;       /* the folder of all saves, and the one of the scenario */
static char current[256];
static SDL_IOStream *open_files[4];
static int command, outcome;
static int folder_of;           /* the scenario of `card`, or 0 */
static Uint64 changed_at;       /* when the game last changed something */

static char *text(const char *format, ...)
{
    char *out = NULL;
    va_list list;
    va_start(list, format);
    SDL_vasprintf(&out, format, list);
    va_end(list);
    return out;
}

static char *save_path(int scenario, int number)
{
    return text("%s/scenario %02d/" SAVE "%02d", root, scenario, number);
}

static bool exists(const char *path) { return SDL_GetPathInfo(path, NULL); }

/* Gives a copy the date of the original. */
static void copy_time(const char *from, const char *to)
{
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(from, &info))
        return;
#ifdef _WIN32
    struct __utimbuf64 t = {SDL_NS_TO_SECONDS(info.modify_time), SDL_NS_TO_SECONDS(info.modify_time)};
    wchar_t *wide = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", to, strlen(to) + 1);
    if (wide)
        _wutime64(wide, &t);
    SDL_free(wide);
#else
    struct utimbuf t = {SDL_NS_TO_SECONDS(info.modify_time), SDL_NS_TO_SECONDS(info.modify_time)};
    utime(to, &t);
#endif
}

/* Copies a folder of files. One that is there is completed. */
static bool copy_folder(const char *from, const char *to)
{
    int count = 0;
    char **names = SDL_GlobDirectory(from, NULL, 0, &count);
    bool good = names && SDL_CreateDirectory(to);
    for (int i = 0; good && i < count; i++) {
        char *a = text("%s/%s", from, names[i]), *b = text("%s/%s", to, names[i]);
        SDL_PathInfo info;
        good = SDL_GetPathInfo(a, &info);
        if (good && info.type == SDL_PATHTYPE_DIRECTORY)
            good = SDL_CreateDirectory(b);
        else if (good && (good = SDL_CopyFile(a, b)))
            copy_time(a, b);
        SDL_free(a);
        SDL_free(b);
    }
    SDL_free(names);
    copy_time(from, to);
    return good;
}

static int by_name(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

/* Moves a save from the folder of all saves to the end of its scenario's list. One without a
 * readable scenario goes to the first, where it shows as broken. */
static bool sort_save(const char *name)
{
    char *from = text("%s/%s", root, name);
    int count = 0, scenario = 1;
    char **inside = SDL_GlobDirectory(from, SAVE "??", 0, &count);
    char *file = count ? text("%s/%s", from, inside[0]) : NULL;
    SDL_IOStream *in = file ? SDL_IOFromFile(file, "rb") : NULL;
    unsigned char n;
    if (in && SDL_SeekIO(in, SCENARIO_AT, SDL_IO_SEEK_SET) == SCENARIO_AT && SDL_ReadIO(in, &n, 1) == 1 &&
        n >= 1 && n <= SAVE_SCENARIOS)
        scenario = n;
    if (in)
        SDL_CloseIO(in);

    int last = 0, gap = 0;
    for (int i = 1; i <= SAVE_FILES; i++) {
        char *to = save_path(scenario, i);
        if (exists(to))
            last = i;
        else if (!gap)
            gap = i;
        SDL_free(to);
    }
    int number = last < SAVE_FILES ? last + 1 : gap;
    bool good = false;
    if (number) {
        /* The file has its folder's name. If only its name gets changed, the next start goes on from there. */
        char *folder = text("%s/scenario %02d", root, scenario), *renamed = text("%s/" SAVE "%02d", from, number);
        char *to = save_path(scenario, number);
        good = SDL_CreateDirectory(folder) && (!file || !strcmp(file, renamed) || SDL_RenamePath(file, renamed)) &&
               SDL_RenamePath(from, to);
        SDL_free(folder);
        SDL_free(renamed);
        SDL_free(to);
    }
    SDL_free(file);
    SDL_free(inside);
    SDL_free(from);
    return good;
}

/* Saves that are not in a scenario's folder are from before there were any, or were put there by
 * the player. The first time, "backup" gets a copy of them all. */
static bool sort_saves(void)
{
    int count = 0;
    char **names = SDL_GlobDirectory(root, SAVE "??", 0, &count);
    bool good = true;
    if (count) {
        char *backup = text("%s/backup", root), *part = text("%s/backup.part", root);
        SDL_qsort(names, count, sizeof(*names), by_name);
        if (!exists(backup)) {
            for (int i = 0; good && i < count; i++) {
                char *from = text("%s/%s", root, names[i]), *to = text("%s/%s", part, names[i]);
                good = copy_folder(from, to);
                SDL_free(from);
                SDL_free(to);
            }
            good = good && SDL_RenamePath(part, backup);
        }
        for (int i = 0; good && i < count; i++)
            if (!sort_save(names[i]))
                SDL_Log("%s could not be moved to its scenario: %s", names[i], SDL_GetError());
        SDL_free(backup);
        SDL_free(part);
    }
    SDL_free(names);
    return good;
}

const char *card_open(const char *path)
{
    SDL_free(root);
    SDL_free(card);
    root = SDL_strdup(path);
    card = SDL_strdup(path);
    if (!SDL_CreateDirectory(path))
        return "The save folder could not be opened.";
    return sort_saves() ? NULL : "The saves could not be copied to a backup. Is the disk full?";
}

CROSS void desktop_save_folder(int scenario)
{
    SDL_free(card);
    card = scenario ? text("%s/scenario %02d", root, scenario) : SDL_strdup(root);
    folder_of = scenario;
    current[0] = 0;
}

/* A save consists of several files, which the game writes one after the other. */
bool card_busy(void)
{
    for (int i = 0; i < 4; i++)
        if (open_files[i])
            return true;
    return changed_at && SDL_GetTicks() - changed_at < 500;
}

void card_keep(Keep *k)
{
    int folder = folder_of;
    char now[sizeof(current)];
    SDL_strlcpy(now, current, sizeof(now));
    KEEP(k, command), KEEP(k, outcome), KEEP(k, folder), KEEP(k, now);
    if (folder != folder_of)
        desktop_save_folder(folder);
    SDL_strlcpy(current, now, sizeof(current));
}

CROSS int desktop_saves(int scenario, SaveFile *files)
{
    int good = 0;
    char *folder = text("%s/scenario %02d", root, scenario);
    memset(files, 0, SAVE_FILES * sizeof(*files));
    for (int i = 0; i < SAVE_FILES && exists(folder); i++) {
        SaveFile *f = &files[i];
        char *path = save_path(scenario, i + 1), *file = text("%s/" SAVE "%02d", path, i + 1);
        SDL_PathInfo info;
        if (SDL_GetPathInfo(path, &info)) {
            int count = 0;
            Sint64 size = 0;
            char **names = SDL_GlobDirectory(path, NULL, 0, &count);
            for (int k = 0; k < count; k++) {
                char *one = text("%s/%s", path, names[k]);
                if (SDL_GetPathInfo(one, &info))
                    size += info.size;
                SDL_free(one);
            }
            SDL_free(names);
            SDL_IOStream *in = SDL_IOFromFile(file, "rb");
            bool read = in && SDL_ReadIO(in, &f->info, sizeof(f->info)) == sizeof(f->info);
            if (in)
                SDL_CloseIO(in);
            f->state = read && size == SAVE_SIZE && f->info.magic == 0x20030729 ? SAVE_GOOD : SAVE_BROKEN;
            if (SDL_GetPathInfo(file, &info))
                f->time = info.modify_time;
            good += f->state == SAVE_GOOD;
        }
        SDL_free(path);
        SDL_free(file);
    }
    SDL_free(folder);
    return good;
}

static int done(int which, int value)
{
    if (which == MKDIR || which == DELETE || which == RENAME || which == WRITE)
        changed_at = SDL_GetTicks();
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
    SDL_asprintf(&path, "%s/%s%s%s", card, *name == '/' ? "" : current, *current && *name != '/' ? "/" : "",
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
    bool here = port == 0 && slot == 0;
    if (type)
        *type = here ? 2 : 0;
    if (space)
        *space = here ? 7900 : 0;
    if (format)
        *format = here;
    return done(1, here ? 0 : OTHER_SLOT);     /* the same card as before */
}

CROSS int sceMcChdir(int port, int slot, const char *name, char *now)
{
    (void)slot;
    char *path = full(name);
    SDL_PathInfo info;
    int result = port ? OTHER_SLOT : SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY ? 0 : NO_ENTRY;
    if (!result) {
        size_t skip = strlen(card) + 1;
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
