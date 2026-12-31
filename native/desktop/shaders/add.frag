#version 450
/* Puts what the floor mirrors and the sunlit air over the picture, or both together into another one. */
layout(location = 0) out vec4 result;       /* times alpha */
layout(set = 2, binding = 0) uniform sampler2D light;
layout(set = 2, binding = 1) uniform sampler2D depths;
layout(set = 2, binding = 2) uniform sampler2D mirror;
layout(set = 2, binding = 3) uniform sampler2D before;
layout(set = 3, binding = 0) uniform State {
    mat4 back;          /* these are as in mirror.frag */
    mat4 to;
    vec4 view;
    vec4 hard;
    vec4 soft[2];
    ivec4 part;         /* how many pixels across have one place in the mirror. 1: there is one. Last, 1: with the picture */
    vec4 haze;          /* the colour of sunlit air */
};

/* The hard floor. What lies on it, like paper, is a few millimetres higher. */
bool is_hard(vec4 here)
{
    if (abs(here.y - view.z) > 0.0025 + 0.0004 * here.w || any(lessThan(here.xz, hard.xz)) || any(greaterThan(here.xz, hard.yw)))
        return false;
    for (int i = 0; i < 2; i++)
        if (all(greaterThan(here.xz, soft[i].xz)) && all(lessThan(here.xz, soft[i].yw)))
            return false;
    return true;
}

void look_down()
{
    ivec2 p = ivec2(gl_FragCoord.xy), last = textureSize(depths, 0) - 1;
    result = vec4(haze.rgb * texelFetch(light, p, 0).a, 0);
    float z = texelFetch(depths, p, 0).r, sure = 0;
    vec4 h = back * vec4(vec2(p) / view.x - vec2(view.y, 0), z * 4294967296.0, 1);
    if (part.y == 0 || z <= 0 || !is_hard(vec4(h.xyz, 1) / h.w))        /* the smoothing takes it a little over the edges */
        return;
    vec2 at = (gl_FragCoord.xy - 0.5 - part.x / 2) / part.x;
    ivec2 low = ivec2(floor(at)), end = textureSize(mirror, 0) - 1;
    vec2 f = at - low;
    vec4 sum = vec4(0);
    for (int i = 0; i < 4; i++) {           /* only from the same surface: the floor, not a leg on it */
        ivec2 c = ivec2(i & 1, i >> 1), q = clamp(low + c, ivec2(0), end);
        float there = texelFetch(depths, min(q * part.x + part.x / 2, last), 0).r;
        float k = max(0, 1 - abs(there - z) / (z * 0.01 + 1e-12)) * (c.x == 1 ? f.x : 1 - f.x) * (c.y == 1 ? f.y : 1 - f.y);
        sum += texelFetch(mirror, q, 0) * k, sure += k;
    }
    if (sure > 0.001)
        result += sum / max(sure, 0.25);
}

void main()
{
    look_down();
    if (part.w != 0) {
        vec4 there = texelFetch(before, ivec2(gl_FragCoord.xy), 0);
        result = vec4(result.rgb + there.rgb * (1 - result.a), there.a);
    }
}
