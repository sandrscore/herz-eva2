/* Getting mods from the server of discover_server.py, which starts this with its address and a mods folder. */
#include "../desktop/discover.c"
#undef NDEBUG
#include <assert.h>

static const char *folder;

static bool there(const char *name)
{
    char path[600];
    snprintf(path, sizeof(path), "%s%s", folder, name);
    return SDL_GetPathInfo(path, NULL);
}

static int called(const char *id)
{
    for (int i = 0; i < offers_count; i++)
        if (!strcmp(offers[i].id, id))
            return i;
    return -1;
}

/* As the game does, until nothing goes on any more. How many mods have come */
static int run(void)
{
    int come = 0;
    for (int i = 0; i < 3000; i++) {
        if (discover_poll())
            mods_scan(), come++;
        if (!SDL_GetAtomicInt(&busy) && !asking && loading < 0 && !ask)
            return come;
        SDL_Delay(5);
    }
    assert(!"this takes too long");
    return 0;
}

static OfferState get(const char *id)
{
    const int i = called(id);
    assert(i >= 0 && discover_choose(i));
    const int come = run();
    assert(come == (discover_offer(i) == OFFER_INSTALLED));
    return discover_offer(i);
}

static void damaged(void)
{
    char path[600];
    size_t size;
    snprintf(path, sizeof(path), "%ssample.json", folder);
    char *whole = SDL_LoadFile(path, &size), *text = SDL_malloc(size + 1);
    server = NULL;
    assert(whole && read_list(whole) && fresh_count == 10);
    char *at = strstr(whole, "https://example.org/parts");
    assert(at), memcpy(at, "http://e.example.org/", 21);        /* only https */
    assert(read_list(whole) && fresh_count == 9);
    for (size_t n = 0; n <= size; n += 1 + n / 300)             /* cut off anywhere */
        memcpy(text, whole, n), text[n] = 0, assert(!read_list(text) || n == size);
    Uint64 seed = 1;
    for (int i = 0; i < 5000; i++) {
        memcpy(text, whole, size + 1);
        for (int k = 0; k < 4; k++)
            text[SDL_rand_r(&seed, (Sint32)size)] = "\"\\{}[]:,0a\0"[SDL_rand_r(&seed, 11)];
        read_list(text);
    }
    SDL_free(whole), SDL_free(text);
}

int main(int argc, char **argv)
{
    char address[300];
    assert(argc == 3);
    folder = argv[2];
    snprintf(address, sizeof(address), "%s/words", argv[1]);
    assert(there("gone-before.zip"));
    discover_start(address, folder);
    assert(!there("gone-before.zip") && !there("gone-before.zip.replaced") && there("old-1.9.0.zip"));
    mods_look_in(folder), mods_scan();
    assert(mods_count == 1 && discover_list() == LIST_NOTHING && !run());       /* nothing is asked by itself */
    discover_look();
    assert(discover_list() == LIST_ASKING && !run() && discover_list() == LIST_FAILED && !offers_count);
    snprintf(address, sizeof(address), "%s/index.json", argv[1]);
    discover_look(), run();
    assert(discover_list() == LIST_THERE && offers_count == 10 && offers[1].parts == 3 && strlen(offers[1].about) > 80);
    assert(discover_offer(called("newer")) == OFFER_TOO_NEW && !discover_choose(called("newer")));
    assert(discover_offer(called("old")) == OFFER_UPDATE && discover_offer(called("whole")) == OFFER_NEW);

    assert(get("whole") == OFFER_INSTALLED && there("whole-1.0.0.zip") && !there("whole-1.0.0.zip.part") && !discover_choose(called("whole")));
    assert(get("parts") == OFFER_INSTALLED);
    size_t size;
    void *data = mod_read(installed("parts"), "disc/GAME/X.BIN", &size);
    assert(data && size == 300000);
    SDL_free(data);
    assert(get("drops") == OFFER_INSTALLED);                    /* goes on after each lost connection */
    assert(get("wrong") == OFFER_WRONG && !there("wrong-1.0.0.zip") && !there("wrong-1.0.0.zip.part"));
    assert(get("short") == OFFER_NO_ANSWER && get("gone") == OFFER_NO_ANSWER && !there("short-1.0.0.zip"));
    assert(get("stuck") == OFFER_NO_ANSWER && !there("stuck-1.0.0.zip.part"));      /* a server that cannot go on in the middle: from the start */
    assert(get("stuck") == OFFER_INSTALLED);

    /* The old one stays until the next start, as the game may use it. */
    assert(get("old") == OFFER_INSTALLED && there("old-1.9.0.zip") && there("old-1.9.0.zip.replaced") && !strcmp(installed("old")->version, "1.10.0"));
    discover_start(address, folder), mods_scan();
    assert(!there("old-1.9.0.zip") && !there("old-1.9.0.zip.replaced") && there("old-1.10.0.zip") && discover_offer(called("old")) == OFFER_INSTALLED);

    /* Two at once, one after the other, and stopped. What has come stays for the next time. */
    const int slow = called("slow");
    assert(discover_choose(slow) && !discover_poll());
    assert(discover_offer(slow) == OFFER_LOADING);
    assert(discover_choose(called("wrong")) && discover_offer(called("wrong")) == OFFER_WAITING && discover_choose(called("wrong")));
    for (int i = 0; i < 400 && discover_percent() < 20; i++)
        SDL_Delay(5);
    assert(discover_percent() >= 20 && discover_choose(slow));
    run();
    assert(discover_offer(slow) == OFFER_NEW && there("slow-1.0.0.zip.part") && !there("slow-1.0.0.zip"));
    assert(discover_choose(slow) && !discover_poll());
    SDL_Delay(100);
    assert(discover_percent() >= 20 && discover_finish());      /* the player quits */
    run();
    assert(there("slow-1.0.0.zip.part") && get("slow") == OFFER_INSTALLED && !there("slow-1.0.0.zip.part"));

    /* A folder that cannot be written to, and nobody there. The list that was there stays. */
    mods_folder = "/proc/none/";
    assert(discover_choose(called("wrong")));
    run();
    assert(discover_offer(called("wrong")) == OFFER_NO_ROOM);
    server = "http://127.0.0.1:9/x", list_state = LIST_FAILED;
    discover_look(), run();
    assert(discover_list() == LIST_THERE && offers_count == 10);
    damaged();
    puts("Discover tests passed");
    return 0;
}
