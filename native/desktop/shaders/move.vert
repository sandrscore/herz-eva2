#version 450
/* A corner of a primitive between two steps of the game (motion.h). At the end it is where prim.vert has it. */
layout(location = 0) in vec2 place;
layout(location = 1) in uint depth;
layout(location = 2) in uvec4 color;
layout(location = 3) in vec4 at;            /* s, t, q, fog */
layout(location = 4) in vec4 within;
layout(location = 5) in vec4 facing;
layout(location = 6) in uint lamps;
/* From here on, one step before. In the 3D world: */
layout(location = 7) in vec4 was;           /* place and depth times the distance, and the distance */
layout(location = 8) in vec4 was_at;        /* s and t: if it is flat, or else how much more, times the distance. Fog, and the distance now: 0 if flat, negative if it does not move */
layout(location = 9) in vec4 was_facing;    /* times the distance */
layout(location = 10) in uvec4 was_color;
layout(location = 0) noperspective out vec4 color_out;
layout(location = 1) noperspective out vec4 at_out;
layout(location = 2) flat out vec4 within_out;
layout(location = 3) noperspective out vec4 facing_out;
layout(location = 4) flat out uint lamps_out;
layout(set = 1, binding = 0) uniform Target { vec4 size, time; };   /* as in prim.vert. time: 0 to 1, scale */

void main()
{
    vec2 p = place;
    float z = float(depth), distance = was_at.w;
    color_out = vec4(color);
    at_out = at;
    facing_out = facing;
    if (distance > 0) {
        /* Evenly before the division by the distance, then divided again */
        vec4 h = mix(was, vec4(place, z, 1) * distance, time.x);
        float q = 1 / max(h.w, 0.02), change = q * distance;
        p = h.xy * q;
        z = clamp(h.z * q, 0, 16777215);
        if (abs(at.z * distance - 1) < 0.001)       /* s and t are divided too */
            at_out.xyz = at.xyz * change + vec3(was_at.xy * (1 - time.x) * q, 0);
        facing_out = vec4(mix(was_facing.xyz, facing.xyz * distance, time.x) * q, mix(was_facing.w, facing.w, time.x));
    } else if (distance == 0) {
        /* Flat pictures stay on whole pixels, or they would blur and shimmer. */
        p = floor(mix(was.xy, place, time.x) * time.y + 0.5) / time.y;
        at_out.xy = mix(was_at.xy, at.xy, time.x);
    }
    if (distance >= 0) {
        color_out = mix(vec4(was_color), vec4(color), time.x);
        at_out.w = mix(was_at.z, at.w, time.x);
    }
    vec2 to = (p + size.z + vec2(size.w, 0)) / size.xy * 2 - 1;
    gl_Position = vec4(to.x, -to.y, z / 4294967296.0, 1);
    within_out = within;
    lamps_out = lamps;
}
