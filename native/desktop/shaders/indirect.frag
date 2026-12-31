#version 450
/* Interpolate the room's light on the world and its people before floor reflections. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D colors;
layout(set = 2, binding = 1) uniform sampler2D depths;
layout(set = 2, binding = 2) uniform sampler2D marks;
layout(set = 2, binding = 3) uniform sampler2D probes;
layout(set = 2, binding = 4) uniform sampler2D direct;
layout(set = 3, binding = 0) uniform View {
    mat4 back;
    vec4 view;                  /* scale, margin, direction to windows along x, daylight */
    vec4 origin;
    vec4 lamp[2];
    vec4 bounce;
    vec4 eye;                   /* world camera, x distance to balcony */
    vec4 pane[2];
    vec4 sun_dir;              /* direction, window wall relative to camera */
    vec4 mood;                 /* dawn, noon, sunset, map */
    vec4 glow[8];              /* two of: low corner and brightness (0: none), high corner and
                                * the frame's share, facing and frame, colour and reach */
};

vec4 sample_room(vec3 p)
{
    vec3 cell = clamp((p - origin.xyz) / origin.w - 0.5, vec3(0), vec3(63, 11, 63));
    vec2 uv = (cell.xz + 0.5) / vec2(64, 768);
    uv.y += floor(cell.y) / 12;
    return mix(textureLod(probes, uv, 0), textureLod(probes, uv + vec2(0, 1.0 / 12), 0), fract(cell.y));
}

/* The balcony and the ceiling lamps stay visible in polished surfaces even
 * when the camera cannot see them. Project the reflected view onto their planes. */
vec3 gloss(vec3 here, vec4 light)
{
    vec3 world = here + eye.xyz;
    bool glass = abs(world.y - 0.33) < 0.005 && world.x > 0.47 && world.x < 2 && world.z > -1.04 && world.z < 0.43;
    bool wood = abs(world.y - 0.7) < 0.005 && world.x > -4.87 && world.x < -3.03 && world.z > -1.25 && world.z < -0.3;
    bool floorboard = abs(world.y) < 0.005 && world.x > -8.1 && world.x < -1.75 && world.z > -2.62 && world.z < 3.76;
    if (!glass && !wood && !floorboard)
        return vec3(0);
    vec3 ray = normalize(here) * vec3(1, -1, 1);
    vec3 shine = vec3(0);
    if (glass && ray.x > 0.01) {
        float distance = (eye.w - here.x) / ray.x;
        vec2 at = here.zy + distance * ray.zy;
        float blur = 0.16 * distance;
        for (int i = 0; i < 2; i++) {
            vec2 edge = min(at - pane[i].xz, pane[i].yw - at);
            float frame = abs(at.x - (pane[i].x + pane[i].y) * 0.5) - 0.025;
            float opening = smoothstep(-blur, blur, min(edge.x, edge.y));
            opening *= mix(0.45, 1, smoothstep(-blur, blur, frame));
            shine += vec3(0.035, 0.043, 0.05) * opening * view.w;
        }
    }
    for (int i = 0; i < 2; i++) {
        vec3 to = lamp[i].xyz - here;
        float angle = max(0, dot(ray, to) * inversesqrt(max(0.01, dot(to, to))));
        float highlight = glass ? 0.22 * pow(angle, 10) : floorboard ? 0.65 * pow(angle, 18) : pow(angle, 12);
        shine += vec3(0.32, 0.24, 0.16) * (glass ? lamp[i].w : light[2 + i]) * highlight;
    }
    return shine;
}

/* More light on a surface, in the surface's own colour. Adding to each channel by itself lifts the weakest most, and
 * the whole room looks washed out. The light's colour only shows in what it adds. */
vec3 lighten(vec3 base, vec3 light)
{
    float peak = max(max(base.r, base.g), max(base.b, 0.0001)), much = dot(light, vec3(0.3, 0.59, 0.11));
    if (much <= 0)
        return base;
    float now = peak + (1 - peak) * (1 - exp(-peak * much));
    return min(base * now / peak * mix(vec3(1), light / much, 0.8 * (1 - peak / now)), vec3(1));
}

/* How much a lit fridge or drink machine shines at this place itself */
float shining(int i, vec3 here, vec3 n)
{
    if (any(lessThan(here, glow[i].xyz)) || any(greaterThan(here, glow[i + 1].xyz)))
        return 0;
    /* An open case has no frame. Its shelf edges are too thin to tell which way they face. */
    float deep = dot(here, glow[i + 2].xyz) - glow[i + 2].w;
    if (deep < -9)
        return glow[i].w;
    return glow[i].w * (abs(deep) < 0.008 ? glow[i + 1].w : 1) * smoothstep(0.3, 0.6, dot(n, glow[i + 2].xyz));     /* not the sides */
}

/* What its front sends to a place in the room. Shelves block what is further than its reach. */
vec3 shine_from(int i, vec3 here, vec3 n, bool person)
{
    vec3 low = glow[i].xyz, high = glow[i + 1].xyz, face = glow[i + 2].xyz;
    vec3 front = mix(low, high, step(0, face)), size = (high - low) * (1 - abs(face));
    if (dot(here - front, face) <= 0)
        return vec3(0);
    vec3 nearest = clamp(here, low, high) - here;
    float away = length(nearest), fade = 1 - smoothstep(0.45, 1, away / glow[i + 3].w);
    if (fade <= 0)
        return vec3(0);
    int count = away > 1.2 ? 5 : 10;
    float sum = 0, area = max(size.x, size.z) * size.y / (2 * count);
    for (int k = 0; k < 2 * count; k++) {
        vec3 part = vec3((k / 2 + 0.5) / count, (k % 2 + 0.5) / 2, (k / 2 + 0.5) / count);
        vec3 to = mix(low + size * part, front, abs(face)) - here;
        float far = dot(to, to), side = max(dot(n, to) / sqrt(far), 0);
        sum += (person ? mix(side, 0.5, 0.5) : side) * max(-dot(face, to), 0) / (sqrt(far) * (far + 0.15));
    }
    return glow[i + 3].rgb * min(sum * area / 3.1415927, 1) * fade;
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    result = texelFetch(colors, p, 0);
    float z = texelFetch(depths, p, 0).r * 4294967296.0;
    float mark = texelFetch(marks, p, 0).a * 255;
    vec4 h = back * vec4(vec2(p) / view.x - vec2(view.y, 0), z, 1);
    vec3 here = h.xyz / h.w;
    vec3 normal = cross(dFdx(here), dFdy(here));
    if (z <= 0 || z > 16777216 || mark > 16.5 || dot(normal, normal) < 1e-18)
        return;
    float inside = (sun_dir.w - here.x) * view.z;
    int map = int(mood.w);
    vec4 beams = texelFetch(direct, p, 0);
    vec3 painted = result.rgb * mix(vec3(0.44, 0.44, 0.5), vec3(1), beams.r);
    /* Keep contact and sun shadows outside the store. Fade the indoor
     * contribution across the threshold as people pass through the door. */
    if (inside < -0.15) {
        if (map == 23)
            result.rgb = painted;
        return;
    }
    vec3 n = normalize(normal);
    if (dot(n, here) > 0)
        n = -n;
    bool person = mark > 0.5;
    /* Sample just outside surfaces. Large differences across the low-poly
     * faces of characters would fight the game's own smooth shading. */
    vec4 light = map == 26 ? vec4(0) : sample_room(here + n * (person ? 0.19 : 0.09));
    float day = view.w, lamps = max(lamp[0].w, lamp[1].w);
    float sun = beams.g * day;
    float key = lamps > 0 ? beams.b : 0;
    float side = dot(n, vec3(view.z * 0.94, 0.34, 0));
    float sky = light.r * (person ? 0.58 + 0.22 * side : 0.30 + 0.70 * max(side, 0));

    /* Use the game's fades, including indoor scenes whose palette is fixed.
     * Colour the added light, leaving most of the hue in the painted surface. */
    vec3 world = here + eye.xyz;
    /* The apartment's midday warmth is already painted into the surfaces.
     * Ease the blue out of both shade and sky as the game's day channel rises. */
    float midday = map >= 1 && map <= 7 ? mood.y : 0;
    /* The bedrooms already get warmer light from their wood panelling. */
    if (map == 3 || map == 5 || map == 6)
        midday *= 0.55;
    vec3 white = vec3(1) + mood.x * vec3(-0.19, -0.06, 0.12) + mood.z * vec3(0.2, -0.13, -0.46);
    vec3 tint = white + midday * vec3(0.07, 0, -0.12);
    /* Withdraw less ambient light at the far end of a room. */
    float reach = 0;
    for (int i = 0; i < 2; i++) {
        vec2 offset = lamp[i].xz - here.xz;
        reach = max(reach, lamp[i].w * (1 - smoothstep(4, 32, dot(offset, offset))));
    }
    if (map == 9 || map == 14 || map == 15)
        tint = vec3(0.73, 1.04, 1.1);
    if (map == 11)
        tint = vec3(1.15, 1.02, 0.79);
    if (map == 19 || map == 20)
        tint *= vec3(0.78, 0.99, 0.94);
    if (map == 23)
        tint = vec3(0.96, 0.98, 1.08);
    bool office = map == 10 || map == 12 || map == 27;
    if (office) {
        key = beams.b;
        reach = 0.72;
        tint = mix(vec3(0.64, 1, 1.12), white, day);
    }
    float electric = map <= 7 ? lamp[0].w : 0;
    vec3 shade = mix(vec3(1), mix(vec3(0.91, 0.93, 0.96), vec3(0.93), midday), day);
    shade *= mix(vec3(1), vec3(0.74), reach);
    /* Lamp light at home is warm, and the game has painted that. Take a little of it evenly. */
    shade = mix(shade, vec3(0.8, 0.79, 0.765), electric);
    if (person)
        shade = mix(shade, vec3(1), 0.34);
    vec3 skylight = mix(vec3(0.41, 0.48, 0.57), vec3(0.49, 0.47, 0.42), midday);
    vec3 fill = sky * mix(vec3(0.07, 0.16, 0.35), white * skylight, day);
    fill += light.g * bounce.rgb * (person ? 0.95 : 1.12 - 0.55 * n.y);
    fill += (light.b + light.a) * mix(tint * 0.31, vec3(0.28, 0.255, 0.215), electric);
    vec3 beam = key * mix(tint * 1.32, vec3(1.2, 1.13, 0.97), electric);
    beam += beams.g * bounce.rgb * vec3(1.5, 1.85, 2.1);

    /* The unlit apartment and classroom retain the game's night exposure.
     * Let a little sky reach the window reveals and Rei's curtain. */
    float dark = max(0, 1 - day - lamps);
    fill += dark * sky * vec3(0.18, 0.34, 0.52);
    if (map == 19 || map == 20) {
        vec3 to = lamp[0].xyz - here;
        if (map == 19)
            to = vec3(1, 1.55, 2.2) - world;
        fill += dark * vec3(0.34, 0.7, 1.1) * max(dot(n, to), 0) / (1 + dot(to, to));
    }
    /* Fridges, drink machines and the kitchen doorway. */
    float lit = 0;
    for (int i = 0; i < 8; i += 4)
        if (glow[i].w > 0) {
            fill += shine_from(i, here, n, person);
            lit = person ? 0 : max(lit, shining(i, here, n));
        }
    if (map == 1 && world.x > -1.75 && world.x < 1.5) {
        vec3 to = vec3(-1.75, 1.2, -0.6) - world;
        fill += vec3(1, 0.72, 0.42) * dark * (1 - smoothstep(0, 1.5, world.x)) * max(dot(n, to), 0) / (0.4 + dot(to, to));
    }
    /* The cage spans tens of metres. Locate spill by the catwalk and pool
     * heights instead of extrapolating room-sized probes across it. */
    if (map == 26) {
        float deck = 1 - smoothstep(0, 6, abs(world.y - 9.7));
        shade = vec3(1);                    /* the game's own light is dim enough */
        fill = vec3(0.17, 0.32, 0.22) * deck * (0.65 + 0.35 * n.y);
        /* The pool's red stays low: higher up it takes the green out of the walls. */
        fill += vec3(0.3, 0.05, 0.03) * (1 - smoothstep(-2.17, 0.5, world.y)) * (1 - max(n.y, 0));
    }
    /* What is painted bright has its light already. Dimmed, white turns grey. */
    shade = mix(shade, vec3(1), smoothstep(0.45, 0.95, max(painted.r, max(painted.g, painted.b))));
    vec3 base = min(painted, vec3(1)) * mix(shade, vec3(1), min(max(max(sun, key), lit), 1));
    fill += lit;
    vec3 edge = vec3(0);
    if (person) {
        beam *= 0.55;
        /* A grazing ray catches the edge of hair and clothing facing the sun. */
        float rim = pow(1 - clamp(dot(n, normalize(-here)), 0, 1), 3);
        edge = sun * max(dot(n, sun_dir.xyz), 0) * rim * vec3(0.32, 0.22, 0.11);
    }
    result.rgb = lighten(base, fill + beam);
    result.rgb += (1 - result.rgb) * (1 - exp(-edge));
    /* Sunlit air scatters more light towards the viewer looking into the sun. */
    float forward = max(dot(normalize(here), sun_dir.xyz), 0);
    result.rgb += beams.a * forward * forward * bounce.rgb * 0.22 * (1 - result.rgb);
    if (map == 23)
        result.rgb = mix(painted, result.rgb, smoothstep(-0.15, 0.35, inside));
    if (!person && pane[0].y > pane[0].x && n.y > 0.95)
        result.rgb += gloss(here, light * electric) * (1 - result.rgb);
}
