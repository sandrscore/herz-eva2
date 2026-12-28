#version 450
/* A corner of a primitive, in PS2 pixels. */
layout(location = 0) in vec2 place;
layout(location = 1) in uint depth;
layout(location = 2) in uvec4 color;
layout(location = 3) in vec4 at;            /* s, t, q, fog */
layout(location = 4) in vec4 within;
layout(location = 5) in vec4 facing;
layout(location = 6) in uint lamps;
layout(location = 0) noperspective out vec4 color_out;
layout(location = 1) noperspective out vec4 at_out;
layout(location = 2) flat out vec4 within_out;
layout(location = 3) noperspective out vec4 facing_out;
layout(location = 4) flat out uint lamps_out;
layout(set = 1, binding = 0) uniform Target { vec4 size; };     /* width, height, 0.5 / scale, margin */

void main()
{
    /* The PS2 takes a pixel's value at its corner, the card at its middle. */
    vec2 to = (place + size.z + vec2(size.w, 0)) / size.xy * 2 - 1;
    gl_Position = vec4(to.x, -to.y, float(depth) / 4294967296.0, 1);
    color_out = vec4(color);
    at_out = at;
    within_out = within;
    facing_out = facing;
    lamps_out = lamps;
}
