#ifndef EVA2_DESKTOP_MODS_H
#define EVA2_DESKTOP_MODS_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* A mod is a folder or a .zip archive with mod.json and any of
 *   disc/DIR/NAME      files to use in place of the disc's, or NAME.patch with what is different (change.h)
 *   textures.hd        a texture pack (hd.h)
 *   eva2.elf.patch, eva2.strings, eva2.runtime     changes to the program's data and texts (patches.h)
 * notes/MODS.md describes it for authors. An archive is read where it is, never unpacked. */
typedef struct { char *name; Uint64 at, packed, size; Uint32 checksum; bool deflated; } ModFile;     /* at: of its header in the archive, or a folder's time stamp */
typedef enum { MOD_FINE, MOD_NO_INFO, MOD_DAMAGED, MOD_NEWER, MOD_MISFIT } ModProblem;
typedef struct Mod {
    char *path, *id, *name, *version, *author, *about;
    bool archive;
    bool translation;                   /* used only while the text language is not Japanese */
    bool on;                            /* the player wants it */
    ModProblem problem;                 /* it is not used if there is one */
    ModFile *files;
    int file_count;
    char *inside;                       /* the folder in the archive that has everything, or "" */
    struct HdPack *textures;            /* set by game.c */
} Mod;

/* The mods that are there, in the player's order. Where two change the same thing the one that comes first counts.
 * A Mod stays in memory for good, as the running game may use one that has been changed or removed since. */
enum { MODS_MOST = 100, MODS_FORMAT = 2 };      /* the newest "format" of mod.json that is understood */
extern Mod *mods[MODS_MOST];
extern int mods_count;

typedef struct { Mod *mod[MODS_MOST]; int count; } ModList;

void mods_look_in(const char *folder);  /* also from now on. The folder may be missing. */
Mod *mods_add(const char *path);        /* one more, first in the list. NULL if it is not there */
void mods_scan(void);                   /* looks again. New mods are on and come first */
void mods_move(int from, int by);
/* The order and what is on, kept in a text file */
void mods_load(const char *path);
bool mods_save(const char *path);
/* What the game itself is to use, textures not included */
ModList mods_for_game(bool translations);
bool mods_newer(const char *a, const char *b);  /* is version a, as "1.2.3", newer than b? Either may be NULL */
bool mods_same(const ModList *a, const ModList *b);

const ModFile *mod_file(const Mod *mod, const char *name);     /* capitals do not matter. NULL if it has none */
/* The files of the .zip at m->path, for any archive that is to be read with mod_open. False if it is damaged */
bool mod_list_archive(Mod *m);
SDL_IOStream *mod_open(const Mod *mod, const ModFile *file);
SDL_IOStream *mod_memory(void *data, size_t size);     /* a stream that frees its memory (SDL_malloc) at the end */
void *mod_read(const Mod *mod, const char *name, size_t *size);        /* all of it, for SDL_free */

#endif
