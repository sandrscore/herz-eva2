/* The player's folders (places.h) */
#include "places.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

static char *root;                      /* with a slash at the end */
static bool portable;

static bool there(const char *folder, const char *name)
{
    char *path = NULL;
    SDL_asprintf(&path, "%s%s", folder, name);
    const bool is = SDL_GetPathInfo(path, NULL);
    SDL_free(path);
    return is;
}

static bool copy_folder(const char *from, const char *to)
{
    int count = 0;
    char **names = SDL_CreateDirectory(to) ? SDL_GlobDirectory(from, NULL, 0, &count) : NULL;
    bool good = names;
    for (int pass = 0; pass < 2; pass++)                /* folders, then files */
        for (int i = 0; i < count && good; i++) {
            char *a = NULL, *b = NULL;
            SDL_PathInfo info;
            SDL_asprintf(&a, "%s/%s", from, names[i]), SDL_asprintf(&b, "%s/%s", to, names[i]);
            good = SDL_GetPathInfo(a, &info);
            if (good && (info.type == SDL_PATHTYPE_DIRECTORY) == !pass)
                good = pass ? SDL_CopyFile(a, b) : SDL_CreateDirectory(b);
            SDL_free(a), SDL_free(b);
        }
    SDL_free(names);
    return good;
}

/* Until version 0.9 the folder was called eva2-desktop. It gets the new name, so the saves keep their dates. A copy of the
 * saves and settings stays. If anything goes wrong the old folder is used as it is. */
static void move_old(void)
{
    static const char *const kept[] = {"saves", "settings"};
    if (there(root, "saves") || there(root, "settings"))
        return;
    size_t end = strlen(root) - 1;
    while (end && !strchr("/\\", root[end - 1]))
        end--;
    char *old = NULL, *copy = NULL;
    SDL_asprintf(&old, "%.*seva2-desktop", (int)end, root), SDL_asprintf(&copy, "%.*seva2-desktop-copy", (int)end, root);
    if (there(old, "/saves") || there(old, "/settings")) {
        bool good = SDL_CreateDirectory(copy);
        for (unsigned i = 0; i < SDL_arraysize(kept) && good; i++) {
            char *from = NULL, *to = NULL;
            SDL_asprintf(&from, "%s/%s", old, kept[i]), SDL_asprintf(&to, "%s/%s", copy, kept[i]);
            good = !SDL_GetPathInfo(from, NULL) || copy_folder(from, to);
            SDL_free(from), SDL_free(to);
        }
        char *new = SDL_strndup(root, strlen(root) - 1);
        SDL_RemovePath(new);                            /* only if it is empty */
        if (good && SDL_RenamePath(old, new)) {
            fprintf(stderr, "Your saves and settings are in %s now. A copy is in %s\n", root, copy);
        } else {
            fprintf(stderr, "%s could not be renamed and stays in use: %s\n", old, SDL_GetError());
            SDL_free(root), root = NULL;
            SDL_asprintf(&root, "%s/", old);
        }
        SDL_free(new);
    }
    SDL_free(old), SDL_free(copy);
}

static void find_root(void)
{
    const char *base = SDL_GetBasePath();
    if (base && there(base, "portable.txt")) {
        char *saves = NULL;
        SDL_asprintf(&saves, "%ssaves", base);
        portable = SDL_CreateDirectory(saves);
        if (!portable)
            fprintf(stderr, "%s cannot be written to, so your own folder is used: %s\n", base, SDL_GetError());
        SDL_free(saves);
    }
    root = portable ? SDL_strdup(base) : SDL_GetPrefPath(NULL, "herz");
    if (root && !portable)
        move_old();
}

char *place_of(const char *what)
{
    char *path = NULL;
    if (!root)
        find_root();
    if (!root || SDL_asprintf(&path, "%s%s", root, what) < 0)
        return NULL;
    const bool made = SDL_CreateDirectory(path);
    SDL_free(path), path = NULL;
    if (made)
        SDL_asprintf(&path, "%s%s/", root, what);
    return path;
}

bool places_portable(void) { return portable; }

char *place_of_program(void)
{
    const char *base = SDL_GetBasePath();
    char *path = NULL;
    if (!base)
        return NULL;
#ifdef _WIN32
    if (there(base, "uninstall.exe") && !there(base, "portable.txt"))
        SDL_asprintf(&path, "%sherz.exe", base);
#else   /* another AppImage that started this one leaves its own variables */
    const char *image = SDL_getenv("APPIMAGE"), *mounted = SDL_getenv("APPDIR");
    if (image && *image == '/' && mounted && *mounted && !strncmp(base, mounted, strlen(mounted)))
        path = SDL_strdup(image);
#endif
    return path;
}

char *place_of_unpacked(void)
{
    const char *base = SDL_GetBasePath();
    char *program = place_of_program(), *trial = NULL;
    /* What was only built has no licenses beside it. */
    bool good = !program && base && there(base, "licenses/HERZ.txt") && SDL_asprintf(&trial, "%supdate.try", base) > 0;
    good = good && SDL_SaveFile(trial, "", 0) && SDL_RemovePath(trial);
    SDL_free(program), SDL_free(trial);
    return good ? SDL_strdup(base) : NULL;
}
