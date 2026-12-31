/* Finding mods, reading archives, the order and its file. mods_data.py makes the mods. */
#include "../desktop/mods.c"
#undef NDEBUG
#include <assert.h>

static Mod *called(const char *id)
{
    int i = find_id(mods, mods_count, id);
    return i < 0 ? NULL : mods[i];
}

static void archives(void)
{
    static Uint8 large[200000], small[300];
    for (Uint32 i = 0; i < 50000; i++)
        ((Uint32 *)large)[i] = i % 3 ? i * 2654435761u : i;
    size_t size;
    Mod *a = called("archive"), *f = called("folder"), *d = called("deeper"), *far = called("far");
    assert(a && a->archive && a->translation && !a->problem && !strcmp(a->name, "Archive") && !strcmp(a->author, "A é 😀 B") && !a->about);
    assert(f && !f->archive && !f->translation && !f->problem && strlen(f->about) == 300 && !strcmp(f->version, "1.0"));
    assert(d && !d->problem && !strcmp(d->inside, "deeper-1.2/") && far && !far->problem);
    static const struct { const char *id, *name; } same[] = {
        {"archive", "disc/event/f042.har"}, {"archive", "disc/GAME/PLAIN.BIN"}, {"far", "disc/GAME/FAR.BIN"}};
    for (unsigned i = 0; i < SDL_arraysize(same); i++) {
        void *data = mod_read(called(same[i].id), same[i].name, &size);
        assert(data && size == sizeof(large) && !memcmp(data, large, size));
        SDL_free(data);
        SDL_IOStream *s = mod_open(called(same[i].id), mod_file(called(same[i].id), same[i].name));
        assert(SDL_GetIOSize(s) == sizeof(large));
        for (Uint32 k = 0; k < 500; k++) {          /* here and there, and past the end */
            const Uint32 at = k * 40503u % sizeof(large), left = SDL_min(sizeof(small), sizeof(large) - at);
            assert(SDL_SeekIO(s, at, SDL_IO_SEEK_SET) == at && SDL_ReadIO(s, small, sizeof(small)) == left && !memcmp(small, large + at, left));
            assert(SDL_TellIO(s) == at + left);
        }
        assert(SDL_SeekIO(s, -4, SDL_IO_SEEK_END) == sizeof(large) - 4 && SDL_ReadIO(s, small, 4) == 4 && !memcmp(small, large + sizeof(large) - 4, 4));
        SDL_CloseIO(s);
    }
    char *text = mod_read(f, "disc/EVENT/F042.HAR", &size);
    assert(size == 15 && !strcmp(text, "from the folder"));
    text = mod_read(d, "disc/GAME/PLAIN.BIN", &size);
    assert(size == 6 && !strcmp(text, "deeper"));
    text = mod_read(a, "disc/GAME/EMPTY.BIN", &size);
    assert(text && !size && !mod_file(a, "disc/GAME/NONE.BIN") && !mod_read(a, "disc/GAME/NONE.BIN", &size));
}

static void order(void)
{
    const char *path = "build/native/test-mods.txt";
    /* New ones come first and are on. The bad ones are there too. */
    assert(mods_count == 9 && called("no-info.zip")->problem == MOD_NO_INFO && called("newer")->problem == MOD_NEWER &&
           called("not-a.zip")->problem == MOD_DAMAGED && called("json")->problem == MOD_DAMAGED);
    ModList all = mods_for_game(true), some = mods_for_game(false);
    assert(all.count == 4 && some.count == 3 && !mods_same(&all, &some));
    Mod *a = called("archive"), *f = called("folder");
    mods_move(find_id(mods, mods_count, "folder"), -100), mods_move(find_id(mods, mods_count, "archive"), 100);
    assert(mods[0] == f && mods[mods_count - 1] == a);
    a->on = false;
    ModList now = mods_for_game(true);
    assert(now.count == 3 && now.mod[0] == f && mods_same(&now, &now));
    assert(mods_save(path));
    /* A look at the same folder changes nothing, and mods stay the same ones. */
    mods_scan();
    assert(mods[0] == f && mods[mods_count - 1] == a && !a->on);
    /* From the file, with one that is not there: it keeps its place. */
    wanted_count = 0, mods_count = 0;
    assert(SDL_SaveFile(path, "deeper = on\r\ngone = off\nfar = off\nnonsense\n = \n", 48));
    mods_load(path), mods_scan();
    assert(mods_count == 9 && !strcmp(mods[7]->id, "deeper") && mods[7]->on && !strcmp(mods[8]->id, "far") && !mods[8]->on && mods[0]->on);
    mods_move(8, -8);
    assert(mods_save(path));
    char *text = SDL_LoadFile(path, NULL);
    assert(strstr(text, "far = off\n") == text && strstr(text, "deeper = on\ngone = off\n"));
    SDL_free(text), SDL_RemovePath(path);
    /* A changed mod is another one. The game may still use the old one. */
    Mod *before = called("folder");
    assert(SDL_SaveFile("build/native/test-mods/folder/disc/EVENT/f042.har", "changed", 7));
    mods_scan();
    assert(called("folder") != before && called("folder")->on == before->on);
    assert(SDL_SaveFile("build/native/test-mods/folder/disc/EVENT/f042.har", "from the folder", 15));
    /* Of two versions the newer one counts, whatever its name. */
    assert(!strcmp(called("twice")->version, "1.10.0") && strstr(called("twice")->path, "twice-1.zip"));
    /* --mod */
    Mod *given = mods_add("build/native/test-mods/twin");
    assert(given && mods[0] == given && !strcmp(given->id, "folder") && !mods_add("build/native/no-such-mod"));
}

/* A damaged archive may be refused, or give wrong bytes of the right size, but nothing worse. */
static void damaged(void)
{
    const char *path = "build/native/test-damaged.zip";
    size_t size, got;
    Uint8 *whole = SDL_LoadFile("build/native/test-archive.zip", &size), *copy = SDL_malloc(size);
    int fine = 0, refused = 0;
    assert(whole);
    for (Uint32 n = 0; n < 1500; n++) {
        memcpy(copy, whole, size);
        const size_t tail = SDL_min(size, 600);
        for (Uint32 k = 0; k <= n % 4; k++) {
            const Uint32 r = (n * 2654435761u + k * 40503u) >> 7;
            copy[n % 3 ? size - 1 - r % tail : r % size] = (n * 37 + k * 91) >> (n & 1);
        }
        assert(SDL_SaveFile(path, copy, n % 25 ? size : size * n / 1500));
        Mod *m = read_mod(path);
        for (int i = 0; i < m->file_count && !m->problem; i++) {
            SDL_IOStream *f = m->files[i].size < 1 << 26 ? mod_open(m, &m->files[i]) : NULL;
            void *data = f ? SDL_LoadFile_IO(f, &got, true) : NULL;
            assert(!data || got <= m->files[i].size);
            SDL_free(data);
        }
        m->problem ? refused++ : fine++;
        free_mod(m);
    }
    assert(fine > 100 && refused > 100);
    SDL_free(whole), SDL_free(copy), SDL_RemovePath(path);
    /* Texts of mod.json that end too early or make no sense */
    static const char *const bad[] = {"", "{", "{\"a", "{\"a\"", "{\"a\":", "{\"a\":\"", "{\"a\":\"\\", "{\"a\":\"\\u12", "{\"a\":[", "{\"a\":]", "[]", "{\"a\":1,,}",
                                      "{\"a\" 1}", "{\"format\":0}", "{\"id\":\"\\ud83d\\u\"}", "{\"a\":{\"b\":[1}"};
    assert(SDL_CreateDirectory("build/native/test-json"));
    for (unsigned i = 0; i < SDL_arraysize(bad); i++) {
        assert(SDL_SaveFile("build/native/test-json/mod.json", bad[i], strlen(bad[i])));
        Mod *m = read_mod("build/native/test-json");
        assert(m->problem == MOD_DAMAGED && !strcmp(m->name, "test-json"));
        free_mod(m);
    }
}

int main(int argc, char **argv)
{
    mods_look_in("build/native/no-such-folder"), mods_look_in("build/native/test-mods");
    mods_scan();
    archives();
    order();
    damaged();
    puts("Mod tests passed");
    return 0;
}
