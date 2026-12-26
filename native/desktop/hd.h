#ifndef EVA2_DESKTOP_HD_H
#define EVA2_DESKTOP_HD_H

#include "gpu.h"

/* Optional artwork for the GPU. The original decoded texture stays in the GS cache. */
void hd_open(const char *path);
unsigned *hd_lookup(int width, int height, const unsigned *pixels, int *scale);

bool hd_fonts_enabled(void);
/* Match a single cell of a changing font sheet and point its vertices at the HD page. */
SDL_GPUTexture *hd_glyph(const unsigned *sheet, GpuVertex vertices[3]);

#endif
