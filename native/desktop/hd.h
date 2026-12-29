#ifndef EVA2_DESKTOP_HD_H
#define EVA2_DESKTOP_HD_H

#include "gpu.h"

/* Optional artwork for the GPU. The original decoded texture stays in the GS cache. */
void hd_open(const char *path);
/* The picture at the top left of this texture that has artwork, or NULL. It may be smaller. */
typedef struct HdPicture { unsigned w, h, scale; unsigned char low, high; } HdPicture;    /* the least and greatest alpha of its artwork, once loaded */
HdPicture *hd_find(int width, int height, const unsigned *pixels);
/* Its artwork, w * scale by h * scale, or NULL. Loaded if it is not on the card. NULL while switched off. */
SDL_GPUTexture *hd_artwork(HdPicture *picture);
/* Between the originals and the pack, letters too, from the next picture on. Any thread. False without a pack. */
bool hd_switch(void);
void hd_use(bool on);                   /* the same, to one of them */
bool hd_pack(void);                     /* there is one */
bool hd_on(void);                       /* what the player wants, if there is a pack. Any thread. */
/* Call after gpu_submit. Frees what was not used for longest if there is too much. */
void hd_trim(void);

bool hd_fonts_enabled(void);
/* Match a single cell of a changing font sheet and point its vertices at the HD page. */
SDL_GPUTexture *hd_glyph(const unsigned *sheet, GpuVertex vertices[3]);

#endif
