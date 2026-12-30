#ifndef EVA2_DESKTOP_UNPACK_H
#define EVA2_DESKTOP_UNPACK_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Puts the files of a portable version's .zip or .tar.gz (tools/release.py) in place of those in `folder`, also while the program
 * there runs: it is moved out of the way, not written to. Everything is unpacked before the first file is replaced, and if one cannot
 * be, the others come back. Only what the archive has is touched, and never portable.txt or the player's files.
 * work: a folder for this alone on the same disk. program: the archive must have it. Both folders end with a slash.
 * Until the first file is replaced, setting `stop` ends it. */
bool unpack_over(const char *archive, const char *folder, const char *work, const char *program, SDL_AtomicInt *stop);
/* A file, or a folder with all that is in it. True if it is gone */
bool unpack_remove(const char *path);

#endif
