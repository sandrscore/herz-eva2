#version 450
/* How much lamp light reaches each place (red: 1 is all), how much sun (green), and how much sunlit air there is before
 * it (alpha). In air there is only the last. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 2, binding = 1) uniform sampler2D marks;
layout(set = 2, binding = 2) uniform sampler2D shadows;
layout(set = 2, binding = 3) uniform sampler2D air;
layout(set = 2, binding = 4) uniform sampler2D sun_depths;
layout(set = 3, binding = 0) uniform State {
    mat4 back;          /* from PS2 pixels and depth to the world around the camera */
    vec4 view;          /* resolution, margin, pixels across for a metre at distance 1, people */
    mat4 person_to[16]; /* from the world to 0..1 in a tile of the shadows */
    vec4 lamp[16];      /* direction towards it, how solid the person is */
    vec4 size[16];      /* the tile in metres. 1: all giants, near and then all of them */
    vec4 tile[16];      /* its place in the shadows, and how large */
    ivec4 part;         /* how many pixels across have one place in air, and 1 to make that */
    mat4 sun_to;        /* from the world to 0..1 in what the sun sees */
    vec4 sun;           /* direction towards it, how many windows */
    vec4 sun_size;      /* what it sees, in metres. How much haze there is. */
    vec4 pane[8];       /* the windows: from and to on z, from and to on y */
    vec4 wall[8];       /* x of each */
};
const int GIANT = 200, SHINES = 255;           /* marks */
const float TAU = 6.2831853, GOLDEN = 2.3999632;

int mark_at(ivec2 p) { return int(texelFetch(marks, p, 0).r * 255 + 0.5); }
float depth_at(ivec2 p) { return texelFetch(depths, clamp(p, ivec2(0), textureSize(depths, 0) - 1), 0).r * 4294967296.0; }

vec4 place(ivec2 p, float z)                /* and the distance */
{
    vec4 h = back * vec4((vec2(p) + 0.5 - 0.5) / view.x - vec2(view.y, 0), z, 1);
    return vec4(h.xyz, 1) / h.w;
}

/* The nearer neighbour on each axis is on the same surface. */
vec3 facing(ivec2 p, float z, vec3 here)
{
    vec3 side[2];
    for (int i = 0; i < 2; i++) {
        ivec2 step = i == 0 ? ivec2(1, 0) : ivec2(0, 1);
        float a = depth_at(p - step), b = depth_at(p + step);
        side[i] = abs(a - z) < abs(b - z) ? here - place(p - step, a).xyz : place(p + step, b).xyz - here;
    }
    vec3 n = normalize(cross(side[0], side[1]));
    return dot(n, here) > 0 ? -n : n;
}

float noise(vec2 p) { return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))); }

float shadow_depth(int i, vec2 at)
{
    return texelFetch(shadows, ivec2(tile[i].xy) + clamp(ivec2(at * tile[i].z), ivec2(0), ivec2(tile[i].z - 1)), 0).r;
}

vec2 spread(int k, int count, float turn)   /* evenly over a disc */
{
    float angle = turn * TAU + k * GOLDEN;
    return vec2(cos(angle), sin(angle)) * sqrt((k + 0.5) / count);
}

/* A lamp has a size, so a shadow is sharp at the feet and soft further from what casts it. The room
 * throws light back from everywhere, so there is also a wide faint one that keeps feet on the floor. */
float lit_by(int i, vec3 here, vec3 n, float turn)
{
    vec3 at = (person_to[i] * vec4(here, 1)).xyz;
    if (any(lessThan(at.xy, vec2(0))) || any(greaterThan(at.xy, vec2(1))) || at.z < 0)
        return 1;
    const float GAP = 0.02, WIDE = 0.35;    /* metres */
    float sum = 0, close = 0, found = 0, deep = size[i].z;
    for (int k = 0; k < 24; k++) {
        vec2 by = spread(k, 24, turn) * WIDE;
        float d = shadow_depth(i, at.xy + by / size[i].xy), apart = (at.z - d) * deep;
        if (d == 1 || apart <= GAP)
            continue;
        found++;
        if (k < 8)                          /* these are within 0.2 */
            sum += apart, close++;
    }
    if (found == 0)
        return 1;
    float apart = close > 0 ? sum / close : 1, soft = clamp(apart * 0.07, 0.006, 0.1), dark = 0;
    for (int k = 0; close > 0 && k < 24; k++) {
        float d = shadow_depth(i, at.xy + spread(k, 24, turn) * soft / size[i].xy);
        dark += d < 1 && (at.z - d) * deep > GAP ? 1.0 / 24 : 0;
    }
    dark = max(dark, 0) * 0.7 + min(found / 24 * 1.4, 1) * 0.45;
    dark *= smoothstep(0.0, 0.3, dot(n, lamp[i].xyz)) * (1 - smoothstep(1.5, 3.5, apart)) * lamp[i].w;
    return 1 - min(dark, 1);
}

/* The same for giants, who also shade themselves. What the game's own shading already turns away from the
 * lamp is left as it is. */
float giants_by(int i, vec3 here, vec3 n, float turn, bool own)
{
    float facing = dot(n, lamp[i].xyz);
    if (facing <= 0)
        return 1;
    vec3 at = (person_to[i] * vec4(here, 1)).xyz;
    vec2 edge = 0.15 / size[i].xy;
    if (any(lessThan(at.xy, edge)) || any(greaterThan(at.xy, 1 - edge)))
        at = (person_to[++i] * vec4(here, 1)).xyz;      /* not in the near one */
    if (any(lessThan(at.xy, vec2(0))) || any(greaterThan(at.xy, vec2(1))) || at.z < 0)
        return 1;
    float texel = max(size[i].x, size[i].y) / tile[i].z, deep = size[i].z;
    at = (person_to[i] * vec4(here + n * (0.02 + texel * 1.5), 1)).xyz;
    float gap = 0.02 + texel, sum = 0, found = 0;
    for (int k = 0; k < 16; k++) {
        float apart = (at.z - shadow_depth(i, at.xy + spread(k, 16, turn) * 0.12 / size[i].xy)) * deep;
        if (apart > gap)
            sum += apart, found++;
    }
    if (found == 0)
        return 1;
    float soft = clamp(sum / found * 0.025, texel * 1.5, 0.14), dark = 0;
    for (int k = 0; k < 24; k++)
        dark += (at.z - shadow_depth(i, at.xy + spread(k, 24, turn) * soft / size[i].xy)) * deep > gap ? 1.0 / 24 : 0;
    return 1 - dark * smoothstep(0.0, own ? 0.35 : 0.15, facing);
}

/* The sunlit air is soft, so a sharp picture has it for fewer places. This takes it from the nearest ones on the
 * same surface. */
float air_near(vec4 here, vec3 n)
{
    vec2 at = (gl_FragCoord.xy - 0.5 - part.x / 2) / part.x;
    ivec2 low = ivec2(floor(at)), last = textureSize(air, 0) - 1;
    vec2 f = at - low;
    float sum = 0, all = 0;
    for (int i = 0; i < 4; i++) {
        ivec2 c = ivec2(i & 1, i >> 1), q = clamp(low + c, ivec2(0), last), p = min(q * part.x + part.x / 2, textureSize(depths, 0) - 1);
        float z = depth_at(p), k = 1e-4;
        if (z > 0 && z <= 16777216)
            k += max(0, 1 - abs(dot(place(p, z).xyz - here.xyz, n)) / (0.01 + 0.004 * here.w));
        k *= (c.x == 1 ? f.x : 1 - f.x) * (c.y == 1 ? f.y : 1 - f.y) + 0.01;
        sum += texelFetch(air, q, 0).a * k, all += k;
    }
    return sum / all;
}

/* Whether the way from here to the sun goes out through a window */
bool window(vec3 here)
{
    for (int i = 0; i < int(sun.w); i++) {
        float away = (wall[i].x - here.x) / sun.x;
        vec2 at = here.zy + sun.zy * away;
        if (away > 0 && at.x > pane[i].x && at.x < pane[i].y && at.y > pane[i].z && at.y < pane[i].w)
            return true;
    }
    return false;
}

float sun_depth(vec2 at) { return texelFetch(sun_depths, clamp(ivec2(at * textureSize(sun_depths, 0)), ivec2(0), textureSize(sun_depths, 0) - 1), 0).r; }

/* The sun has a size too: what the window frame leaves is softer than the shadow of a desk. */
float sunlit(vec3 here, vec3 n, float turn)
{
    float side = dot(n, sun.xyz);
    if (side <= 0 || !window(here))
        return 0;
    const float GAP = 0.02;
    vec3 at = (sun_to * vec4(here + n * 0.02, 1)).xyz;
    float sum = 0, found = 0, light = 0;
    for (int k = 0; k < 12; k++) {
        float apart = (at.z - sun_depth(at.xy + spread(k, 12, turn) * 0.07 / sun_size.xy)) * sun_size.z;
        if (apart > GAP)
            sum += apart, found++;
    }
    float soft = found > 0 ? clamp(sum / found * 0.014, 0.006, 0.07) : 0.006;
    for (int k = 0; k < 24; k++)
        light += (at.z - sun_depth(at.xy + spread(k, 24, turn) * soft / sun_size.xy)) * sun_size.z > GAP ? 0 : 1.0 / 24;
    return light * smoothstep(0.0, 0.45, side);
}

/* Dust in the air shows where the sun comes in. The way there, in metres, of 4. */
float haze(vec3 here, float turn)
{
    if (sun.w == 0 || sun_size.w == 0)
        return 0;
    const int COUNT = 20;
    float far = min(length(here), 14), sum = 0;
    vec3 way = normalize(here) * far;
    for (int k = 0; k < COUNT; k++) {
        vec3 p = way * ((k + turn) / COUNT);
        if (window(p)) {
            vec3 at = (sun_to * vec4(p, 1)).xyz;
            sum += at.z - sun_depth(at.xy) > 0 ? 0 : 1;
        }
    }
    return min(sum * far / COUNT / 4, 1);
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    if (part.y == 1)
        p = min(p * part.x + part.x / 2, textureSize(depths, 0) - 1);
    float z = depth_at(p);
    int mark = mark_at(p);
    result = vec4(1, 0, 0, 0);
    if (z <= 0 || z > 16777216 || mark == SHINES)          /* nothing, something flat, or something that shines */
        return;
    vec4 here = place(p, z);
    vec3 n = facing(p, z, here.xyz);
    float turn = noise(floor(gl_FragCoord.xy));
    if (sun.w > 0)
        result.a = part.x > 1 && part.y == 0 ? air_near(here, n) : haze(here.xyz, turn);
    if (part.y == 1)
        return;
    if (sun.w > 0)
        result.g = sunlit(here.xyz, n, turn);
    for (int i = 0; i < int(view.w); i++) {
        if (size[i].w > 0) {
            result.r = min(result.r, giants_by(i, here.xyz, n, turn, mark == GIANT));
            break;                          /* the next is for the same */
        }
        if (i + 1 != mark)
            result.r = min(result.r, lit_by(i, here.xyz, n, turn));
    }
}
