/* The updater against the server of update_server.py, which starts this with its address and a folder. */
#include "../desktop/update.c"
#undef NDEBUG
#include <assert.h>
#include <unistd.h>

static char *program;
char *place_of(const char *what) { (void)what; return NULL; }
char *place_of_program(void) { return program ? SDL_strdup(program) : NULL; }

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
static bool untouched(void) { return is(program, "old") && !SDL_GetPathInfo(part, NULL); }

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

int main(int argc, char **argv)
{
    assert(argc == 3);
    base = argv[1], SDL_setenv_unsafe("FOLDER", argv[2], 1);
    Sha s;
    char digest[65];
    sha_begin(&s), sha_add(&s, "abc", 3), sha_end(&s, digest);
    assert(!strcmp(digest, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    assert(newer("0.10.0", "0.9.9") && newer("1.0.0", "0.99.99") && !newer("0.9.0", "0.9.0") && !newer("0.8.9", "0.9.0"));

    assert(look("newer") == UPDATE_FOUND && update_by_hand() && !strcmp(update_version(), "99.0.0"));   /* portable */
    SDL_asprintf(&program, "%s/HERZ.AppImage", argv[2]), SDL_asprintf(&part, "%s.part", program);
    assert(SDL_SaveFile(program, "old", 3) && !chmod(program, 0750));

    assert(look("same") == UPDATE_NEWEST && look("older") == UPDATE_NEWEST && look("nothing") == UPDATE_NEWEST);
    assert(look("broken") == UPDATE_FAILED && look("words") == UPDATE_FAILED && look("no-file") == UPDATE_FAILED && look("no-digest") == UPDATE_FAILED);
    refuses("wrong-digest"), refuses("too-long"), refuses("too-short"), refuses("cut-off"), refuses("missing");

    assert(look("slow") == UPDATE_FOUND);       /* the player quits during the download */
    update_go(), SDL_Delay(300);
    assert(update_state() == UPDATE_LOADING && update_percent() > 0 && update_percent() < 100);
    assert(update_finish() && untouched());

    assert(look("newer") == UPDATE_FOUND && !update_by_hand());
    update_go();
    assert(wait_for() == UPDATE_READY && is(program, "a new version") && !SDL_GetPathInfo(part, NULL));
    struct stat after;
    assert(!stat(program, &after) && (after.st_mode & 0777) == 0750);
    update_go();
    assert(update_state() == UPDATE_READY);

    assert(!chmod(argv[2], 0555) && look("newer") == UPDATE_FOUND);
    if (geteuid()) {                            /* a folder that cannot be written to */
        update_go();
        assert(wait_for() == UPDATE_FAILED && is(program, "a new version"));
    }
    chmod(argv[2], 0755);
    base = "http://127.0.0.1:9";                /* nobody there */
    assert(look("newer") == UPDATE_FAILED);
    damaged();
    puts("Updater tests passed");
    return 0;
}
