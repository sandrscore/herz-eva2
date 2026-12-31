#version 450
/* For shapes that draw every pixel. Without the test the card can leave out hidden ones before their color is worked out. */
#define WHOLE
#include "prim.glsl"
