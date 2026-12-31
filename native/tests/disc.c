/* Files of the disc with mods in front of them: whole ones and changes, from a folder and from an image.
 * mods_data.py makes them. With a folder of game files, a folder of mods and one of the files that should
 * come out, it compares all of those instead. */
#include "../desktop/disc.c"
#undef main          /* platform.h: this one has no game */
#undef NDEBUG
#include <assert.h>
#include <setjmp.h>

static jmp_buf failed;
void platform_fail(const char *file, int line, const char *what) { longjmp(failed, 1); }
void keep(Keep *k, void *data, size_t size) {}

static bool is(const char *path, const void *data, size_t size)
{
    size_t got;
    char *is = disc_file(path, &got);
    const bool good = is && got == size && !memcmp(is, data, size);
    SDL_free(is);
    return good;
}

static const char image_path[] = "build/native/test-disc.iso";

/* The folder as an image: its sectors one after the other */
static void write_image(void)
{
    static char sector[SECTOR];
    SDL_IOStream *f = SDL_IOFromFile(image_path, "wb");
    const unsigned end = files[file_count - 1].lsn + files[file_count - 1].size / SECTOR + 1;
    for (unsigned lsn = 0; lsn < end; lsn++) {
        disc_read(lsn, 1, sector);
        if (lsn == 16)
            memcpy(sector + 1, "CD001", 5);     /* a folder needs no such mark */
        assert(SDL_WriteIO(f, sector, SECTOR) == SECTOR);
    }
    assert(SDL_CloseIO(f));
}

static void use_mods(const char *folder)
{
    mods_look_in(folder), mods_scan();
    const ModList list = mods_for_game(true);
    disc_replace(&list);
}

static void compare(char **argv)
{
    int n = 0, wrong = 0, large = 0;
    use_mods(argv[2]);
    assert(disc_open(argv[1]));
    char **names = SDL_GlobDirectory(argv[3], NULL, 0, &n);
    const Uint64 start = SDL_GetTicksNS();
    for (int i = 0; i < n; i++) {
        size_t size;
        char *path;
        SDL_asprintf(&path, "%s/%s", argv[3], names[i]);
        SDL_PathInfo info;
        if (SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE) {
            void *data = SDL_LoadFile(path, &size);
            large++;
            if (!is(names[i], data, size))
                wrong++, printf("%s is different\n", names[i]);
            SDL_free(data);
        }
        SDL_free(path);
    }
    printf("%d files, %d wrong, %.0f ms\n", large, wrong, (SDL_GetTicksNS() - start) / 1e6);
}

int main(int argc, char **argv)
{
    if (argc == 4) {
        compare(argv);
        return 0;
    }
    static char old[100000], new[90000];
    for (unsigned i = 0; i < sizeof(old); i++)          /* as in mods_data.py */
        old[i] = i * i >> 7;
    memcpy(new, old + 10000, sizeof(new)), memcpy(new + 500, "changed", 7), memcpy(new + 70000, old, 9000);
    assert(disc_open("build/native/test-disc"));
    assert(is("EVENT/A.HAR", old, sizeof(old)) && is("EVENT/E.HAR", "whole", 5));
    write_image();
    disc_close();
    use_mods("build/native/test-disc-mods");
    for (int image = 0; image < 2; image++) {
        assert(disc_open(image ? image_path : "build/native/test-disc"));
        assert(is("EVENT/A.HAR", new, sizeof(new)));    /* another size, from a compressed patch */
        assert(is("EVENT\\B.HAR;1", new, sizeof(new)));       /* and from one that is not */
        assert(is("EVENT/C.HAR", "all of it", 9));      /* the first mod counts, whatever it has */
        assert(is("EVENT/D.HAR", "all of it", 9));      /* and a whole file before changes in the same mod */
        assert(is("EVENT/E.HAR", "whole", 5));          /* the patch is for a file of another size */
        assert(is("EVENT/Z.HAR", "last", 4));
        if (!setjmp(failed)) {                          /* the right size, but other contents */
            is("EVENT/F.HAR", old, sizeof(old));
            assert(!"a patch for another file was used");
        }
        disc_close();
    }
    /* Damaged patches are refused or, where it does not matter, right. */
    size_t size;
    Uint8 *patch = SDL_LoadFile("build/native/test-disc.patch", &size), *copy = SDL_malloc(size);
    int refused = 0;
    assert(patch);
    for (Uint32 i = 0; i < 20000; i++) {
        memcpy(copy, patch, size);
        for (Uint32 k = 0; k <= i % 3; k++)
            copy[((i * 2654435761u + k * 40503u) >> 5) % size] ^= 1 << (i + k) % 8;
        char *out = change_apply(copy, i % 20 ? size : size * i / 20000, old, sizeof(old));
        assert(!out || !memcmp(out, new, sizeof(new)));
        refused += !out;
        SDL_free(out);
    }
    assert(refused > 19000 && !change_apply(patch, size, old, sizeof(old) - 1) && !change_apply(patch, size, new, sizeof(new)));
    puts("Disc tests passed");
    return 0;
}
