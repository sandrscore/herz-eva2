/* The updater against the server of update_server.py, which starts this with its address and a folder. */
#include "../desktop/update.c"
#undef NDEBUG
#include <assert.h>
#include <sys/wait.h>
#include <unistd.h>

static char *running, *unpacked;
char *place_of(const char *what) { (void)what; return NULL; }
char *place_of_program(void) { return running ? SDL_strdup(running) : NULL; }
char *place_of_unpacked(void) { return unpacked ? SDL_strdup(unpacked) : NULL; }

static const char *base;
static char address[300], *part;

static UpdateState wait_for(void)
{
    for (int i = 0; i < 1000 && SDL_GetAtomicInt(&busy); i++)
        SDL_Delay(10);
    assert(!SDL_GetAtomicInt(&busy));
    return update_state();
}

static UpdateState look(const char *what)
{
    snprintf(address, sizeof(address), "%s/%s", base, what);
    *version = 0, SDL_SetAtomicInt(&stop, 0), SDL_SetAtomicInt(&state, UPDATE_UNKNOWN);
    update_start(address, true);
    return wait_for();
}

static bool is(const char *path, const char *content)
{
    size_t size;
    char *data = SDL_LoadFile(path, &size);
    const bool same = data && size == strlen(content) && !memcmp(data, content, size);
    SDL_free(data);
    return same;
}

/* The program afterwards: whole, and nothing beside it */
static bool untouched(void) { return is(running, "old") && !SDL_GetPathInfo(part, NULL); }

static void refuses(const char *what)
{
    assert(look(what) == UPDATE_FOUND);
    update_go();
    assert(wait_for() == UPDATE_FAILED && untouched());
}

static void damaged(void)
{
    static char text[8192];
    size_t size;
    snprintf(address, sizeof(address), "%s/sample.json", SDL_getenv("FOLDER"));
    char *whole = SDL_LoadFile(address, &size);
    assert(whole && size < sizeof(text));
    server = NULL;                              /* only the project's own files count now */
    assert(read_release(whole, "linux-x86_64.AppImage") && !strcmp(version, "99.0.0"));
    assert(!strncmp(file.address, FILES, strlen(FILES)) && file.size == 13 && strlen(file.digest) == 64);
    char *at = strstr(whole, "https://github.com/sandrscore/herz-eva2/releases/download");
    assert(at), memcpy(at, "https://example.org/", 20);
    assert(!read_release(whole, "linux-x86_64.AppImage"));
    for (size_t n = 0; n <= size; n++)          /* cut off anywhere */
        memcpy(text, whole, n), text[n] = 0, read_release(text, "linux-x86_64.AppImage");
    Uint64 seed = 1;
    for (int i = 0; i < 20000; i++) {
        memcpy(text, whole, size + 1);
        for (int k = 0; k < 4; k++)
            text[SDL_rand_r(&seed, (Sint32)size)] = "\"\\{}[]:,0a\0"[SDL_rand_r(&seed, 11)];
        read_release(text, "linux-x86_64.AppImage");
    }
    SDL_free(whole);
}

static char *at(const char *name)
{
    static char path[4][600];
    static int k;
    snprintf(path[k = (k + 1) % 4], sizeof(*path), "%s%s", unpacked, name);
    return path[k];
}

static void put(const char *name, const char *content) { assert(SDL_SaveFile(at(name), content, strlen(content))); }

/* A portable version, whose folder update_server.py has made. It must be as it was, or all new. */
static bool folder_is(bool new)
{
    return is(at("herz"), new ? "a new program" : "old") && is(at("lib/libSDL3.so.0"), new ? "a new library" : "old") &&
        is(at("licenses/HERZ.txt"), new ? "new" : "old") && !SDL_GetPathInfo(at("licenses/more/new.txt"), NULL) == !new &&
        is(at("portable.txt"), "mine") && is(at("saves/save"), "mine") && is(at("mods/x.zip"), "mine") && !SDL_GetPathInfo(at("updates"), NULL);
}

static void portable(void)
{
    static const char *const bad[] = {"above", "root", "drive", "no-program", "cut", "link"};
    struct stat about;
    assert(!chmod(at("herz"), 0755) && folder_is(false));
    for (unsigned i = 0; i < SDL_arraysize(bad); i++) {     /* the player has to do it */
        assert(look(bad[i]) == UPDATE_FOUND && !update_by_hand());
        update_go();
        assert(wait_for() == UPDATE_FOUND && update_by_hand() && folder_is(false));
    }
    assert(!SDL_GetPathInfo(at("../outside"), NULL));
    assert(SDL_RemovePath(at("licenses/HERZ.txt")) && SDL_RemovePath(at("licenses")));
    put("licenses", "a file");                              /* so one of the last files cannot be put in place, and the others go back */
    assert(look("tar") == UPDATE_FOUND);
    update_go();
    assert(wait_for() == UPDATE_FOUND && update_by_hand() && is(at("herz"), "old") && is(at("licenses"), "a file"));
    assert(SDL_RemovePath(at("licenses")) && SDL_CreateDirectory(at("licenses")));
    put("licenses/HERZ.txt", "old");
    assert(folder_is(false));
    for (int zip = 0; zip < 2; zip++) {
        assert(SDL_CreateDirectory(at("updates/old")));     /* from the last time */
        put("updates/old/herz", "older");
        assert(look(zip ? "zip" : "tar") == UPDATE_FOUND && !update_by_hand() && folder_is(false));
        update_go();
        assert(wait_for() == UPDATE_READY && !update_by_hand() && folder_is(true));
        assert(!stat(at("herz"), &about) && (zip || (about.st_mode & 0777) == 0755));
        put("herz", "old"), put("lib/libSDL3.so.0", "old"), put("licenses/HERZ.txt", "old");
        assert(SDL_RemovePath(at("licenses/more/new.txt")) && SDL_RemovePath(at("licenses/more")));
    }
    /* The new one starts in place of this program, with the same arguments. */
    put("herz", "#!/bin/sh\necho \"$*\" >\"$(dirname \"$0\")/started\"\n");
    assert(!chmod(at("herz"), 0755));
    const pid_t child = fork();
    if (!child)
        update_restart((char *[]){(char *)"herz", (char *)"a b", (char *)"--c", NULL}), _exit(1);
    int how;
    assert(waitpid(child, &how, 0) == child && !how && is(at("started"), "a b --c\n"));
}

int main(int argc, char **argv)
{
    assert(argc == 3);
    base = argv[1], SDL_setenv_unsafe("FOLDER", argv[2], 1);
    Sha s;
    char digest[65];
    sha_begin(&s), sha_add(&s, "abc", 3), sha_end(&s, digest);
    assert(!strcmp(digest, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    char all[300];
    for (int i = 0; i < 300; i++)
        all[i] = i;
    for (int n = 1; n < 300; n += 7) {          /* in pieces of any size */
        sha_begin(&s);
        for (int k = 0; k < 300; k += n)
            sha_add(&s, all + k, SDL_min(n, 300 - k));
        sha_end(&s, digest);
        assert(!strcmp(digest, "7728ae2f2c36e2aaafbe79ca14c87ae2f89e7c88c4390ecbbf82dce88706958d"));
    }
    assert(mods_newer("0.10.0", "0.9.9") && mods_newer("1.0.0", "0.99.99") && !mods_newer("0.9.0", "0.9.0") && !mods_newer("0.8.9", "0.9.0"));
    assert(mods_newer("1.0", NULL) && !mods_newer(NULL, "1.0") && !mods_newer("words", NULL));

    assert(look("newer") == UPDATE_FOUND && update_by_hand() && !strcmp(update_version(), "99.0.0"));   /* portable */
    SDL_asprintf(&running, "%s/HERZ.AppImage", argv[2]), SDL_asprintf(&part, "%s.part", running);
    assert(SDL_SaveFile(running, "old", 3) && !chmod(running, 0750));

    assert(look("same") == UPDATE_NEWEST && look("older") == UPDATE_NEWEST && look("nothing") == UPDATE_NEWEST);
    assert(look("broken") == UPDATE_FAILED && look("words") == UPDATE_FAILED && look("no-file") == UPDATE_FAILED && look("no-digest") == UPDATE_FAILED);
    refuses("wrong-digest"), refuses("too-long"), refuses("too-short"), refuses("cut-off"), refuses("missing");

    assert(look("slow") == UPDATE_FOUND);       /* the player quits during the download */
    update_go(), SDL_Delay(300);
    assert(update_state() == UPDATE_LOADING && update_percent() > 0 && update_percent() < 100);
    assert(update_finish(false) && untouched());

    assert(look("newer") == UPDATE_FOUND && !update_by_hand());
    update_go();
    assert(wait_for() == UPDATE_READY && is(running, "a new version") && !SDL_GetPathInfo(part, NULL));
    struct stat after;
    assert(!stat(running, &after) && (after.st_mode & 0777) == 0750);
    update_go();
    assert(update_state() == UPDATE_READY);

    assert(!chmod(argv[2], 0555) && look("newer") == UPDATE_FOUND);
    if (geteuid()) {                            /* a folder that cannot be written to */
        update_go();
        assert(wait_for() == UPDATE_FAILED && is(running, "a new version"));
    }
    chmod(argv[2], 0755);
    base = "http://127.0.0.1:9";                /* nobody there */
    assert(look("newer") == UPDATE_FAILED);
    damaged();
    SDL_free(running), running = NULL;
    SDL_asprintf(&unpacked, "%s/HERZ/", argv[2]), base = argv[1];
    portable();
    puts("Updater tests passed");
    return 0;
}
