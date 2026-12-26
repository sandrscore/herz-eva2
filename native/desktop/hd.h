#ifndef EVA2_DESKTOP_HD_H
#define EVA2_DESKTOP_HD_H

/* Optional artwork for the GPU. The original decoded texture stays in the GS cache. */
void hd_open(const char *path);
unsigned *hd_lookup(int width, int height, const unsigned *pixels, int *scale);

#endif
