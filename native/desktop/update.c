/* The updater (update.h). The internet is only used on a thread of its own. */
#include "update.h"
#include "http.h"
#include "mods.h"
#include "places.h"
#include "sha.h"
#include "unpack.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#define PROJECT "sandrscore/herz-eva2"
#define PAGE "https://github.com/" PROJECT "/releases/latest"
#define FILES "https://github.com/" PROJECT "/releases/download/"
#define NEWEST "https://api.github.com/repos/" PROJECT "/releases/latest"
enum { LARGEST_ANSWER = 4 << 20, LARGEST_FILE = 512 << 20 };

static SDL_AtomicInt state, percent, busy, stop;
static const char *server;              /* a test's */
static char version[32];                /* the new one. This and the file's are written before the state changes */
static struct { char address[1024], digest[65]; Sint64 size; } file;
static char *target;                    /* the AppImage, or where the installer or the archive goes. NULL: by hand */
static char *folder;                    /* a portable version's, which the archive replaces */
#ifdef _WIN32
static const char *const program = "herz.exe", *const portable_kind = "windows-x86_64.zip", *const other_kind = "windows-x86_64-setup.exe";
#else
static const char *const program = "herz", *const portable_kind = "linux-x86_64.tar.gz", *const other_kind = "linux-x86_64.AppImage";
#endif

UpdateState update_state(void) { return (UpdateState)SDL_GetAtomicInt(&state); }
const char *update_version(void) { return version; }
int update_percent(void) { return SDL_GetAtomicInt(&percent); }
bool update_by_hand(void) { return !target; }

/* A text of the answer, without its escapes: none of those used here has any but \/ */
static const char *text_of(const char *p, char *out, size_t room)
{
    size_t n = 0;
    for (p++; *p && *p != '"'; p++) {
        if (*p == '\\' && !*++p)
            break;
        if (n + 1 < room)
            out[n++] = *p;
    }
    out[n] = 0;
    return *p ? p + 1 : p;
}

/* GitHub's JSON for a release. Only the names at the top (level 1) and those of the files in "assets" (level 3) matter. */
static bool read_release(const char *p, const char *kind)
{
    char key[32] = "", list[32] = "", value[1024], tag[32] = "", wanted[96] = "";
    char name[128] = "", address[1024] = "", digest[80] = "";
    Sint64 size = 0;
    int level = 0, part[3], end = 0;
    bool found = false;
    /* Two passes: the version, whose place is not known, says which file is wanted. */
    for (int pass = 0; pass < 2; pass++) {
        level = 0, *key = *list = 0;
        for (const char *at = p; *at;) {
            if (*at == '"') {
                at = text_of(at, value, sizeof(value));
                at += strspn(at, " \t\r\n");
                if (*at == ':') {
                    SDL_strlcpy(key, value, sizeof(key));
                    at++;
                    continue;
                }
                if (level == 1 && !strcmp(key, "tag_name"))
                    SDL_strlcpy(tag, value, sizeof(tag));
                const bool asset = level == 3 && !strcmp(list, "assets");
                if (asset && !strcmp(key, "name"))
                    SDL_strlcpy(name, value, sizeof(name));
                if (asset && !strcmp(key, "browser_download_url"))
                    SDL_strlcpy(address, value, sizeof(address));
                if (asset && !strcmp(key, "digest"))
                    SDL_strlcpy(digest, value, sizeof(digest));
                *key = 0;
                continue;
            }
            if (*at == '{' || *at == '[') {
                if (level == 1)
                    SDL_strlcpy(list, key, sizeof(list));
                if (++level == 3)
                    *name = *address = *digest = 0, size = 0;
                *key = 0;
            } else if (*at == '}' || *at == ']') {
                if (level-- == 3 && pass && !found && !strcmp(name, wanted) && !strncmp(digest, "sha256:", 7) && strlen(digest) == 71 &&
                    size > 0 && size <= LARGEST_FILE && (server || !strncmp(address, FILES, strlen(FILES)))) {
                    SDL_strlcpy(file.address, address, sizeof(file.address)), SDL_strlcpy(file.digest, digest + 7, sizeof(file.digest));
                    file.size = size, found = true;
                }
            } else if (SDL_isdigit((Uint8)*at)) {
                char *after;
                const Sint64 number = SDL_strtoll(at, &after, 10);
                if (level == 3 && !strcmp(list, "assets") && !strcmp(key, "size"))
                    size = number;
                at = after, *key = 0;
                continue;
            }
            at++;
        }
        if (level || SDL_sscanf(tag, "v%d.%d.%d%n", &part[0], &part[1], &part[2], &end) != 3 || tag[end] || part[0] < 0 || part[1] < 0 || part[2] < 0)
            return false;
        SDL_snprintf(wanted, sizeof(wanted), "HERZ-%s-%s", tag + 1, kind);
    }
    SDL_strlcpy(version, tag + 1, sizeof(version));
    return found || !target;
}

typedef struct { char *data; size_t size; } Answer;

static bool take_answer(void *data, const void *bytes, size_t size)
{
    Answer *a = data;
    if (SDL_GetAtomicInt(&stop) || a->size + size > LARGEST_ANSWER)
        return false;
    memcpy(a->data + a->size, bytes ? bytes : "", size);
    a->size += size, a->data[a->size] = 0;
    return true;
}

static UpdateState check(void)
{
    Answer a = {SDL_calloc(1, LARGEST_ANSWER + 1), 0};
    UpdateState now = UPDATE_FAILED;
    const int status = a.data ? http_get(server ? server : NEWEST, 0, take_answer, &a) : 0;
    if (status == 404)                  /* no release at all */
        now = UPDATE_NEWEST;
    else if (status == 200 && read_release(a.data, folder ? portable_kind : other_kind))
        now = mods_newer(version, HERZ_VERSION) ? UPDATE_FOUND : UPDATE_NEWEST;
    SDL_free(a.data);
    return now;
}

typedef struct { SDL_IOStream *out; Sha sha; Sint64 size; } Download;

static bool take_file(void *data, const void *bytes, size_t size)
{
    Download *d = data;
    if (SDL_GetAtomicInt(&stop) || d->size + (Sint64)size > file.size)
        return false;
    if (size && SDL_WriteIO(d->out, bytes, size) != size)
        return false;
    if (size)
        sha_add(&d->sha, bytes, size);
    d->size += size;
    SDL_SetAtomicInt(&percent, (int)(d->size * 100 / file.size));
    return true;
}

static bool allow_to_run(const char *path, const char *like)
{
#ifndef _WIN32
    struct stat old;
    if (!folder)                        /* the AppImage */
        return !stat(like, &old) && !chmod(path, (old.st_mode & 0777) | 0100);
#endif
    return path && like;
}

/* What an update leaves. The program that was replaced or the installer may take a moment to end. */
static void clean(bool wait)
{
    static const char *const ours[] = {"updates/new", "updates/old", "updates/HERZ", "updates/HERZ.part"};
    for (int i = 0; i < 50 && !SDL_GetAtomicInt(&stop); i++) {
        bool gone = true;
        for (unsigned k = 0; folder && k < SDL_arraysize(ours); k++) {
            char *path = NULL;
            SDL_asprintf(&path, "%s%s", folder, ours[k]);
            gone &= unpack_remove(path);
            SDL_free(path);
        }
#ifdef _WIN32
        if (target && !folder)
            gone &= unpack_remove(target);
#endif
        if (gone || !wait)
            break;
        SDL_Delay(100);
    }
    if (folder) {                       /* only if it is empty */
        char *path = NULL;
        SDL_asprintf(&path, "%supdates", folder);
        SDL_RemovePath(path);
        SDL_free(path);
    }
}

/* False: the archive is fine, but its files cannot be put in place. Then the player has to. */
static bool replace(void)
{
    char *work = NULL;
    SDL_asprintf(&work, "%supdates/", folder);
    const bool good = unpack_over(target, folder, work, program, &stop);
    SDL_RemovePath(target);
    work[strlen(work) - 1] = 0;
    SDL_RemovePath(work);               /* only if it is empty */
    SDL_free(work);
    if (!good)
        SDL_free(target), target = NULL;
    return good;
}

/* Beside the old file first. That one is only replaced by a complete and right one. */
static UpdateState download(void)
{
    Download d = {0};
    char *part = NULL, digest[65] = "";
    SDL_asprintf(&part, "%s.part", target);
    if (folder) {
        char *own = NULL;
        clean(false);
        SDL_asprintf(&own, "%supdates", folder);
        SDL_CreateDirectory(own);
        SDL_free(own);
    }
    sha_begin(&d.sha);
    d.out = part ? SDL_IOFromFile(part, "wb") : NULL;
    bool good = d.out && http_get(file.address, 0, take_file, &d) == 200;
    if (d.out)
        good = SDL_CloseIO(d.out) && good;
    sha_end(&d.sha, digest);
    good = good && d.size == file.size && !SDL_strcasecmp(digest, file.digest) && allow_to_run(part, target) && SDL_RenamePath(part, target);
    if (!good) {
        fprintf(stderr, "The new version could not be downloaded\n");
        SDL_RemovePath(part);
        clean(false);
    }
    SDL_free(part);
    if (good && folder && !replace())
        return UPDATE_FOUND;
    return good ? UPDATE_READY : UPDATE_FAILED;
}

typedef enum { CLEAN, CHECK, LOAD } Job;

static int SDLCALL work(void *data)
{
    const Job job = (Job)(intptr_t)data;
    if (job != LOAD)
        clean(true);
    if (job != CLEAN)
        SDL_SetAtomicInt(&state, job == LOAD ? download() : check());
    SDL_SetAtomicInt(&busy, 0);
    return 0;
}

static void begin(Job job)
{
    if (!SDL_CompareAndSwapAtomicInt(&busy, 0, 1))
        return;
    SDL_SetAtomicInt(&percent, 0);
    if (job != CLEAN)
        SDL_SetAtomicInt(&state, job == LOAD ? UPDATE_LOADING : UPDATE_CHECKING);
    SDL_Thread *thread = SDL_CreateThread(work, "update", (void *)(intptr_t)job);
    if (thread)
        SDL_DetachThread(thread);
    else
        SDL_SetAtomicInt(&state, UPDATE_FAILED), SDL_SetAtomicInt(&busy, 0);
}

void update_start(const char *test_server, bool check_now)
{
    server = test_server;
    target = place_of_program();
    folder = target ? NULL : place_of_unpacked();
#ifdef _WIN32
    if (target) {
        char *own = place_of("updates");
        SDL_free(target), target = NULL;
        if (own)
            SDL_asprintf(&target, "%sHERZ-setup.exe", own);
        SDL_free(own);
    }
#endif
    if (folder)
        SDL_asprintf(&target, "%supdates/HERZ", folder);
    begin(check_now ? CHECK : CLEAN);
}

void update_go(void)
{
    switch (update_state()) {
    case UPDATE_FOUND:
        if (target)
            begin(LOAD);
        else
            SDL_OpenURL(PAGE);
        break;
    case UPDATE_UNKNOWN: case UPDATE_NEWEST: case UPDATE_FAILED: begin(CHECK); break;
    default: break;
    }
}

bool update_finish(bool restart)
{
    SDL_SetAtomicInt(&stop, 1);
    for (int i = 0; i < 200 && SDL_GetAtomicInt(&busy); i++)
        SDL_Delay(10);
#ifdef _WIN32
    if (update_state() == UPDATE_READY && !folder) {        /* it waits until this program has ended */
        SDL_Process *installer = SDL_CreateProcess((const char *[]){target, "/S", restart ? "/RESTART" : NULL, NULL}, false);
        if (!installer)
            fprintf(stderr, "The installer could not be started: %s\n", SDL_GetError());
        SDL_DestroyProcess(installer);
    }
#endif
    (void)restart;
    return !SDL_GetAtomicInt(&busy);
}

void update_restart(char **arguments)
{
#ifdef _WIN32
    (void)arguments;
    wchar_t path[1024];
    STARTUPINFOW how = {.cb = sizeof(how)};
    PROCESS_INFORMATION made;
    if (!folder || !MultiByteToWideChar(CP_UTF8, 0, folder, -1, path, SDL_arraysize(path) - 16))
        return;
    wcscat(path, L"herz.exe");
    if (CreateProcessW(path, GetCommandLineW(), NULL, NULL, FALSE, 0, NULL, NULL, &how, &made))
        CloseHandle(made.hThread), CloseHandle(made.hProcess);
#else
    char *path = NULL;
    if (folder)
        SDL_asprintf(&path, "%s%s", folder, program);
    for (int i = 3; i < 1024; i++)      /* the old AppImage stays open as long as anyone has its files */
        fcntl(i, F_SETFD, FD_CLOEXEC);
    fflush(NULL);
    execv(path ? path : target, arguments);
    perror("The new version could not be started");
#endif
}
