/* The entry in the applications menu (menu_entry.h) */
#include "menu_entry.h"
#include "settings.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

#define OURS "\nX-HERZ-Path="       /* the program as it is, after everything else. Entries without it are not ours */

static char *program, *entry, *picture, *folder, *picture_folder;
static const void *png;
static size_t png_size;
static int is_in;

/* The AppImage's file, or the program in the portable folder. Another AppImage that started this one leaves its own variables. */
static char *find_program(bool portable)
{
    const char *base = SDL_GetBasePath(), *image = SDL_getenv("APPIMAGE"), *mounted = SDL_getenv("APPDIR");
    char *path = NULL;
    if (base && image && mounted && *mounted && !strncmp(base, mounted, strlen(mounted)))
        return *image == '/' ? SDL_strdup(image) : NULL;
    if (portable && SDL_asprintf(&path, "%sherz", base) > 0)
        return path;
    return NULL;
}

/* In quotes, as the Desktop Entry Specification wants it */
static char *quoted(const char *path)
{
    char *out = SDL_malloc(strlen(path) * 4 + 3), *to = out;
    if (!out)
        return NULL;
    *to++ = '"';
    for (const char *p = path; *p; p++) {
        if (*p == '\\')
            memcpy(to, "\\\\\\", 3), to += 3;
        else if (strchr("\"`$", *p))
            memcpy(to, "\\\\", 2), to += 2;
        else if (*p == '%')
            *to++ = '%';
        *to++ = *p;
    }
    memcpy(to, "\"", 2);
    return out;
}

static bool write_entry(void)
{
    char *text = NULL, *command = quoted(program);
    const int size = !command ? -1 : SDL_asprintf(&text,
        "[Desktop Entry]\nType=Application\nName=HERZ\nComment=An unofficial PC port of Shin Seiki Evangelion 2\n"
        "Exec=%s\nIcon=herz\nCategories=Game;\nStartupWMClass=herz\nTerminal=false" OURS "%s\n", command, program);
    const bool good = size > 0 && !strchr(program, '\n') && SDL_CreateDirectory(folder) && SDL_CreateDirectory(picture_folder)
        && SDL_SaveFile(picture, png, png_size) && SDL_SaveFile(entry, text, size);
    if (!good)
        fprintf(stderr, "The menu entry could not be made: %s\n", SDL_GetError());
    SDL_free(text), SDL_free(command);
    return good;
}

void menu_entry_find(bool portable, const void *icon, size_t size)
{
    const char *home = SDL_getenv("HOME"), *data = SDL_getenv("XDG_DATA_HOME");
    char *own = NULL;
    program = strcmp(SDL_GetPlatform(), "Linux") ? NULL : find_program(portable);
    if (!program || (!(data && *data == '/') && !home))
        return;
    if (data && *data == '/')
        own = SDL_strdup(data);
    else
        SDL_asprintf(&own, "%s/.local/share", home);
    SDL_asprintf(&folder, "%s/applications", own), SDL_asprintf(&entry, "%s/herz.desktop", folder);
    SDL_asprintf(&picture_folder, "%s/icons/hicolor/128x128/apps", own), SDL_asprintf(&picture, "%s/herz.png", picture_folder);
    SDL_free(own);
    png = icon, png_size = size;

    char *text = SDL_LoadFile(entry, NULL), *path = text ? strstr(text, OURS) : NULL;
    settings_menu_entry = !text || path;                /* somebody else's is left alone */
    if (path) {
        path += strlen(OURS);
        path[strcspn(path, "\n")] = 0;
        is_in = !strcmp(path, program);
        if (!is_in && !SDL_GetPathInfo(path, NULL))     /* the program was moved or replaced by a new version */
            is_in = write_entry();
    }
    settings_in_menu = is_in;
    SDL_free(text);
}

void menu_entry_sync(void)
{
    if (!settings_menu_entry || settings_in_menu == is_in)
        return;
    if (settings_in_menu ? write_entry() : SDL_RemovePath(entry) && SDL_RemovePath(picture))
        is_in = settings_in_menu;
    else
        settings_in_menu = is_in;
}
