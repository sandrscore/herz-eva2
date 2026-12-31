#version 450
/* Where rough.frag has nothing for a place, and for fewer places before that:
 * how much lamp light reaches each place (red: 1 is all), how much sun (green), how much of what shines in the room (blue), and
 * how much sunlit air there is before it (alpha). In air there is only the last. */
layout(location = 0) out vec4 result;       /* smooth.frag makes the second one */
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 2, binding = 1) uniform sampler2D marks;     /* what it is, and for giants which way they face, from 0 to 1 */
layout(set = 2, binding = 2) uniform sampler2D shadows;
layout(set = 2, binding = 3) uniform sampler2D rough;     /* all this for fewer places, evened out */
layout(set = 2, binding = 4) uniform sampler2D sun_depths;
layout(set = 2, binding = 5) uniform sampler2D painted;
layout(set = 3, binding = 0) uniform State {
    mat4 back;          /* from PS2 pixels and depth to the world around the camera */
    vec4 view;          /* resolution, margin, pixels across for a metre at distance 1, people */
    mat4 person_to[16]; /* from the world to 0..1 in a tile of the shadows */
    vec4 lamp[16];      /* direction towards it, how solid the person is */
    vec4 size[16];      /* the tile in metres. 1: all giants, near and then all of them */
    vec4 tile[16];      /* its place in the shadows, and how large. How high the person's feet are. */
    ivec4 part;         /* how many pixels across have one place in `rough`, 1 to make that, Advanced, ceiling fixtures */
    mat4 sun_to;        /* from the world to 0..1 in what the sun sees */
    vec4 sun;           /* direction towards it, how many windows */
    vec4 sun_size;      /* what it sees, in metres. How much haze there is. */
    vec4 pane[8];       /* the windows: from and to on z, from and to on y */
    vec4 wall[8];       /* x of each. Store also carries daylight and pavement y. */
    mat4 above_to;      /* from the world to 0..1 in what a shining ceiling sees */
    vec4 above;         /* that in metres, and 1 if there is one */
    vec4 panel[3];      /* what shines: a corner and 1 if there is any, its two sides */
};
const int GIANT = 200, SHINES = 255;           /* marks */
const float TAU = 6.2831853, GOLDEN = 2.3999632;

int mark_at(ivec2 p) { return int(texelFetch(marks, p, 0).a * 255 + 0.5); }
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

/* The underside of a person blocks more of the room light near contact. Sample three
 * overlapping height ranges with progressively wider discs, all in metres. */
float lit_by(int i, vec3 here, vec3 n, float turn)
{
    vec3 at = (person_to[i] * vec4(here, 1)).xyz;
    if (any(lessThan(at.xy, vec2(0))) || any(greaterThan(at.xy, vec2(1))) || at.z < 0 || n.y <= 0)
        return 1;
    /* Leave held objects alone. */
    float held = smoothstep(0.74, 0.79, here.y - tile[i].w), much = smoothstep(0.1, 0.8, n.y) * (1 - held);
    if (much <= 0)
        return 1;
    float dark = 0;
    for (int j = 2; j >= 0; j--) {
        float radius = j == 0 ? 0.035 : j == 1 ? 0.115 : 0.34;
        bool any_there = false;
        for (int k = 0; k < 16; k++) {
            vec2 offset = spread(k, 16, turn) / size[i].xy;
            float d = shadow_depth(i, at.xy + offset * radius);
            if (d == 1)
                continue;
            any_there = true;
            float gap = (at.z + d - 1) * size[i].z;
            float low = smoothstep(0.035, 0.16, gap), high = smoothstep(0.16, 0.55, gap);
            float weight = j == 0 ? 1 - low : j == 1 ? low - high : high;
            dark += weight * smoothstep(-0.06, -0.01, gap) / (1 + 2.5 * max(gap, 0));
        }
        if (!any_there)
            break;                          /* nothing of the person is near */
    }
    return 1 - min(dark / 16, 1) * 0.85 * much * lamp[i].w;
}

/* The same for giants, who also shade themselves. What the game's own shading already turns away from the
 * lamp is left as it is. `round`: which way the place faces without the edges between polygons */
float giants_by(int i, vec3 here, vec3 n, vec3 round, float turn, bool own)
{
    float facing = dot(round, lamp[i].xyz);
    if (facing <= 0)
        return 1;
    vec3 at = (person_to[i] * vec4(here, 1)).xyz;
    vec2 edge = 0.15 / size[i].xy;
    if (any(lessThan(at.xy, edge)) || any(greaterThan(at.xy, 1 - edge)))
        at = (person_to[++i] * vec4(here, 1)).xyz;      /* not in the near one */
    if (any(lessThan(at.xy, vec2(0))) || any(greaterThan(at.xy, vec2(1))) || at.z < 0)
        return 1;
    float texel = max(size[i].x, size[i].y) / tile[i].z, deep = size[i].z;
    at = (person_to[i] * vec4(here + round * (0.02 + texel * 1.5), 1)).xyz;
    /* A flat polygon can be turned away where the round shape it stands for is not. The far side of the same part is
     * then in the way, which is no shadow. */
    float gap = 0.02 + texel + (own ? smoothstep(0.25, 0.0, dot(n, lamp[i].xyz)) : 0), sum = 0, found = 0;
    for (int k = 0; k < 16; k++) {
        float apart = (at.z - shadow_depth(i, at.xy + spread(k, 16, turn) * 0.12 / size[i].xy)) * deep;
        if (apart > gap)
            sum += apart, found++;
    }
    if (found == 0)
        return 1;
    if (found == 16)
        return 1 - smoothstep(0.0, own ? 0.35 : 0.15, facing);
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
    ivec2 low = ivec2(floor(at)), last = textureSize(rough, 0) - 1;
    vec2 f = at - low;
    float sum = 0, all = 0;
    for (int i = 0; i < 4; i++) {
        ivec2 c = ivec2(i & 1, i >> 1), q = clamp(low + c, ivec2(0), last), p = min(q * part.x + part.x / 2, textureSize(depths, 0) - 1);
        float z = depth_at(p), k = 1e-4;
        if (z > 0 && z <= 16777216)
            k += max(0, 1 - abs(dot(place(p, z).xyz - here.xyz, n)) / (0.01 + 0.004 * here.w));
        k *= (c.x == 1 ? f.x : 1 - f.x) * (c.y == 1 ? f.y : 1 - f.y) + 0.01;
        sum += texelFetch(rough, q, 0).a * k, all += k;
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
float sun_visibility(vec3 here, vec3 n, float turn)
{
    const float GAP = 0.02;
    vec3 at = (sun_to * vec4(here + n * 0.02, 1)).xyz;
    if (any(lessThan(at, vec3(0))) || any(greaterThan(at, vec3(1))))
        return 1;
    float sum = 0, found = 0, light = 0;
    for (int k = 0; k < 12; k++) {
        float apart = (at.z - sun_depth(at.xy + spread(k, 12, turn) * 0.07 / sun_size.xy)) * sun_size.z;
        if (apart > GAP)
            sum += apart, found++;
    }
    if (found == 12)                        /* all of it is hidden, and what follows looks no further out */
        return 0;
    float soft = found > 0 ? clamp(sum / found * 0.014, 0.006, 0.07) : 0.006;
    int count = found > 0 ? 24 : 8;         /* with nothing near, only thin things are left to be found */
    for (int k = 0; k < count; k++)
        light += (at.z - sun_depth(at.xy + spread(k, count, turn) * soft / sun_size.xy)) * sun_size.z > GAP ? 0 : 1.0 / count;
    return light;
}

/* What a shining ceiling can see of a place. It is wide, so its shadows are only sharp right under something. */
float below(vec3 here, vec3 n, float turn)
{
    vec3 at = (above_to * vec4(here + n * 0.05, 1)).xyz;
    if (any(lessThan(at.xy, vec2(0))) || any(greaterThan(at.xy, vec2(1))))
        return 0;                           /* not in the room */
    const float SIDE = 2048, GAP = 0.03;
    const int SEARCH = 12, FINE = 16;
    float sum = 0, found = 0, light = 0;
    for (int pass = 0; pass < 2; pass++) {
        float wide = pass == 0 ? 0.45 : clamp(sum / max(found, 1) * 0.55, 0.03, 0.45);
        int count = pass == 0 ? SEARCH : FINE;
        for (int k = 0; k < count; k++) {
            vec2 q = clamp(at.xy + spread(k, count, turn) * wide / above.xy, vec2(0), vec2(0.9999));
            float apart = (at.z - texelFetch(shadows, ivec2(q * SIDE) + ivec2(0, SIDE), 0).r) * above.z;
            if (pass == 0 && apart > GAP)
                sum += apart, found++;
            if (pass == 1)
                light += apart > GAP ? 0 : 1.0 / FINE;
        }
        if (found == 0)
            return 1;
        if (found == SEARCH)
            return 0;
    }
    return light;
}

/* How much of what this place sees is the panel. People are many small flat faces: it is more even on them. */
float shone_on(vec3 here, vec3 n, float turn, bool person)
{
    vec3 out_of = normalize(cross(panel[1].xyz, panel[2].xyz));
    float away = dot(here - panel[0].xyz, out_of);
    if (away <= 0)
        return 0;
    int count = away > 1.5 ? 4 : 6;         /* 1% apart from there */
    float sum = 0, area = length(panel[1].xyz) * length(panel[2].xyz) / (count * count);
    for (int y = 0; y < count; y++) {
        vec3 row = panel[2].xyz * ((y + 0.5) / count);
        for (int x = 0; x < count; x++) {
            vec3 to = panel[0].xyz + panel[1].xyz * ((x + 0.5) / count) + row - here;
            float far = dot(to, to), side = max(dot(n, to) / sqrt(far), 0);
            sum += (person ? mix(side, 0.5, 0.7) : side) * max(-dot(out_of, to) / sqrt(far), 0) / (far + 0.2);
        }
    }
    sum = min(sum * area / 3.1415927, 1);
    return above.w > 0 && sum > 0 ? sum * below(here, n, turn) : sum;
}

/* The ceiling light projects x and z into a square four times the drop.
 * Compare in metres. For a sloping receiver, intersect each ray with its
 * tangent plane so the wide filter does not shadow the surface itself. */
float lamp_blocker(int i, vec2 slope, vec3 n, float plane)
{
    vec2 uv = 0.5 + 0.25 * slope;
    ivec2 pixel = clamp(ivec2(uv * 1024), ivec2(0), ivec2(1023));
    float depth = texelFetch(shadows, pixel + ivec2(i * 1024, 2048), 0).r;
    float receiver = plane / max(n.y - dot(n.xz, slope), 0.001);
    return receiver - 0.12 / max(1 - depth, 0.00001);
}

float fixture(int i, vec3 here, vec3 n, float turn, bool person)
{
    vec3 to = panel[i].xyz - here;
    if (panel[i].w == 0 || to.y <= 0.12)
        return 0;
    float plane = dot(n, to), distance2 = dot(to, to);
    float facing = max(0, plane * inversesqrt(distance2));
    float power = panel[i].w * smoothstep(0.12, 0.56, to.y) * 4.5 / (2.6 + distance2);
    if (person)
        return power * (0.35 + 0.38 * facing);
    if (plane <= 0)
        return 0;
    vec2 slope = -to.xz / to.y;
    /* The game paints leaf silhouettes and wall shadows into its textures.
     * Only resolve sharp shadows on upward facing surfaces. Fade towards
     * grazing angles where the projection runs out of resolution. */
    float cone = 1 - smoothstep(0.6, 1.95, length(slope));
    float strength = power * facing * (0.38 + 0.62 * cone);
    float sharp = smoothstep(0.2, 0.8, n.y) * cone;
    if (sharp <= 0)
        return strength;
    float gap = 0, count = 0;
    for (int k = 0; k < 12; k++) {
        float d = lamp_blocker(i, slope + spread(k, 12, turn) * 0.11, n, plane);
        if (d > 0.028)
            gap += d, count++;
    }
    float shade = count == 12 ? 1 : 0;
    if (count > 0 && count < 12) {
        gap /= count;
        float radius = clamp(0.17 * gap / max(to.y - gap, 0.15) / to.y, 0.008, 0.16);
        for (int k = 0; k < 24; k++)
            shade += lamp_blocker(i, slope + spread(k, 24, turn) * radius, n, plane) > 0.028 ? 1.0 / 24 : 0;
    }
    return strength * (1 - shade * sharp);
}

/* Leaves of the way the part where a value that changes evenly along it is between two others. */
void clip(inout vec2 way, float start, float change, float low, float high)
{
    if (abs(change) < 1e-6) {
        if (start <= low || start >= high)
            way = vec2(2, -1);
        return;
    }
    vec2 at = (vec2(low, high) - start) / change;
    way = vec2(max(way.x, min(at.x, at.y)), min(way.y, max(at.x, at.y)));
}

/* Dust in the air shows where the sun comes in. The way there, in metres, of 4. */
float haze(vec3 here, float turn)
{
    if (sun.w == 0 || sun_size.w == 0)
        return 0;
    const int COUNT = 20;
    float far = min(length(here), 14), sum = 0;
    vec3 way = normalize(here) * far;
    /* Most of the way, or all, is not in the light of any window. */
    vec2 lit = vec2(2, -1);
    for (int i = 0; i < int(sun.w); i++) {
        vec2 in_it = vec2(0, 1);
        float start = wall[i].x / sun.x, change = -way.x / sun.x;
        clip(in_it, start, change, 0, 1e9);
        clip(in_it, sun.z * start, way.z + sun.z * change, pane[i].x, pane[i].y);
        clip(in_it, sun.y * start, way.y + sun.y * change, pane[i].z, pane[i].w);
        if (in_it.x < in_it.y)
            lit = vec2(min(lit.x, in_it.x), max(lit.y, in_it.y));
    }
    ivec2 from = clamp(ivec2(floor(lit * COUNT - turn)) + ivec2(0, 1), ivec2(0), ivec2(COUNT - 1));
    if (lit.x > lit.y)
        return 0;
    for (int k = from.x; k <= from.y; k++) {
        vec3 p = way * ((k + turn) / COUNT);
        if (window(p)) {
            vec3 at = (sun_to * vec4(p, 1)).xyz;
            sum += at.z - sun_depth(at.xy) > 0 ? 0 : 1;
        }
    }
    return min(sum * far / COUNT / 4, 1);
}

/* Leave room for the painted highlights. Use one weight for all channels to keep the light's hue. */
float room_left(ivec2 p)
{
    vec3 base = texelFetch(painted, p, 0).rgb;
    return 1 - smoothstep(0.32, 1.0, max(base.r, max(base.g, base.b)));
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
    if (sun.w > 0) {
        float side = dot(n, sun.xyz);
        if (side > 0 && window(here.xyz))
            result.g = sun_visibility(here.xyz, n, turn) * smoothstep(0.0, 0.45, side);
        /* Outside the shop the sun is painted in. Only subtract the part
         * that a passer-by blocks, leaving the person and the glass alone. */
        if (wall[0].y > 0 && here.x > wall[0].x && mark == 0 && n.y > 0.8 && abs(here.y - wall[0].z) < 0.04)
            result.r = 1 - 0.62 * wall[0].y * (1 - sun_visibility(here.xyz, n, turn));
    }
    float weight = 1;
    if (part.y == 0 && ((part.w == 0 && panel[0].w > 0) || (part.z == 0 && result.g > 0)))
        weight = room_left(p);
    if (part.z == 0)
        result.g *= weight;
    if (part.w != 0) {
        bool person = mark > 0 && mark <= 16;
        result.b = fixture(0, here.xyz, n, turn, person) + fixture(1, here.xyz, n, turn, person);
    } else if (panel[0].w > 0 && weight > 0)
        result.b = shone_on(here.xyz, n, turn, mark > 0 && mark <= 16) * weight;
    for (int i = 0; i < int(view.w); i++) {
        if (size[i].w > 0) {
            vec3 round = mark == GIANT ? texelFetch(marks, p, 0).rgb : vec3(0);
            round = round == vec3(0) ? n : round * 2 - 1;
            result.r = min(result.r, giants_by(i, here.xyz, n, round, turn, mark == GIANT));
            break;                          /* the next is for the same */
        }
        if (i + 1 != mark)
            result.r = min(result.r, lit_by(i, here.xyz, n, turn));
    }
}
