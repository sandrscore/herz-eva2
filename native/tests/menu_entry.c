/* The applications menu entry, in a folder of its own. SDL_GetBasePath is where this test is. */
#include "../desktop/menu_entry.c"
#undef NDEBUG
#include <assert.h>

bool settings_menu_entry;
int settings_in_menu;

static char *data;

static char *in(const char *name)
{
    char *path = NULL;
    SDL_asprintf(&path, "%s/%s", data, name);
    return path;
}

static void start(const char *image)
{
    is_in = settings_in_menu = settings_menu_entry = false, program = NULL;
    if (image)
        SDL_setenv_unsafe("APPIMAGE", image, 1), SDL_setenv_unsafe("APPDIR", SDL_GetBasePath(), 1);
    else
        SDL_unsetenv_unsafe("APPIMAGE"), SDL_unsetenv_unsafe("APPDIR");
    menu_entry_find(false, "PNG", 3);
}

static void set(int to) { settings_in_menu = to, menu_entry_sync(); }

static bool has(const char *line)
{
    char *file = in("applications/herz.desktop"), *text = SDL_LoadFile(file, NULL);
    const bool is = text && strstr(text, line);
    SDL_free(file), SDL_free(text);
    return is;
}

int main(int argc, char **argv)
{
    assert(argc == 2 && *argv[1] == '/');
    data = argv[1];
    SDL_setenv_unsafe("XDG_DATA_HOME", data, 1);
    char *file = in("applications/herz.desktop"), *icon = in("icons/hicolor/128x128/apps/herz.png"), *one = in("one.AppImage"), *two = in("two.AppImage");
    SDL_CreateDirectory(data), SDL_RemovePath(file), SDL_RemovePath(icon);
    assert(SDL_SaveFile(one, "", 0) && SDL_SaveFile(two, "", 0));

    start(NULL), assert(!settings_menu_entry);                      /* neither an AppImage nor portable */
    SDL_setenv_unsafe("APPIMAGE", one, 1), SDL_setenv_unsafe("APPDIR", "/tmp/.mount_other", 1);
    menu_entry_find(false, "PNG", 3), assert(!settings_menu_entry); /* started by another AppImage */

    start(one), assert(settings_menu_entry && !settings_in_menu && !SDL_GetPathInfo(file, NULL));
    set(1), assert(has("/one.AppImage\"\n") && has("\nX-HERZ-Path=/") && SDL_GetPathInfo(icon, NULL));
    start(one), assert(settings_in_menu);
    start(two), assert(settings_menu_entry && !settings_in_menu && has("/one.AppImage\"\n"));       /* the other one is still there */
    SDL_RemovePath(one);
    start(two), assert(settings_in_menu && has("/two.AppImage\"\n") && !has("one"));                /* it was replaced */
    set(0), assert(!SDL_GetPathInfo(file, NULL) && !SDL_GetPathInfo(icon, NULL));

    start("/a b/$x`\"\\100%.AppImage"), set(1);
    assert(has("\nExec=\"/a b/\\\\$x\\\\`\\\\\"\\\\\\\\100%%.AppImage\"\n"));
    set(0);

    assert(SDL_SaveFile(file, "[Desktop Entry]\nName=HERZ\n", 26));  /* from a package, say */
    start(two), assert(!settings_menu_entry);
    set(1), assert(!has("Exec") && has("Name=HERZ"));
    SDL_RemovePath(file), SDL_RemovePath(two);
    puts("Menu entry tests passed");
    return 0;
}
