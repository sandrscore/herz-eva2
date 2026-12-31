#version 450
/* A stack of horizontal slices through the room. Each probe records skylight,
 * reflected sun and the two ceiling lights, independently of the camera. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D overhead;
layout(set = 2, binding = 1) uniform sampler2D sunshine;
layout(set = 3, binding = 0) uniform Room {
    mat4 above_to, sun_to;
    vec4 origin;               /* corner relative to eye, grid spacing */
    vec4 sun;                  /* direction, depth span */
    vec4 pane[8], wall[8];     /* z and y bounds, x and inward sign */
    vec4 lamp[2];              /* position, power */
    ivec4 count;               /* openings, columns per opening */
    vec4 view[5];              /* the planes around what the camera may see soon */
};

/* The height map includes furniture and people. Follow a segment above it,
 * allowing some clearance at both ends and softening shallow crossings. */
float visible(vec3 a, vec3 b)
{
    vec3 start = (above_to * vec4(a, 1)).xyz;
    vec3 step = (above_to * vec4(b - a, 0)).xyz / 12;
    float seen = 1;
    for (int j = 1; j < 12; j++) {
        vec3 p = start + j * step;
        if (any(lessThan(p.xy, vec2(0))) || any(greaterThanEqual(p.xy, vec2(1))))
            break;
        float d = texelFetch(overhead, ivec2(p.xy * 2048) + ivec2(2048), 0).r;
        seen = min(seen, 1 - smoothstep(0.015, 0.09, p.z - d));
        if (seen <= 0)
            break;
    }
    return seen;
}

void main()
{
    ivec2 pixel = ivec2(gl_FragCoord.xy);
    vec3 p = origin.xyz + (vec3(pixel.x, pixel.y / 64, pixel.y % 64) + 0.5) * origin.w;
    for (int i = 0; i < 5; i++)
        if (dot(view[i].xyz, p) + view[i].w < -1.7 * origin.w)      /* two cells are mixed on each axis */
            discard;
    result = vec4(0);
    for (int i = 0; i < count.x; i++) {
        vec2 span = pane[i].yw - pane[i].xz;
        float dx = (wall[i].x - p.x) * wall[i].y;
        if (dx <= 0)
            continue;
        /* Project each patch down the sun ray to the first real surface
         * in the sun's depth map. Wide openings use more columns, and small ones far away one. */
        vec2 aside = p.zy - clamp(p.zy, pane[i].xz, pane[i].yw);
        int cols = span.x < 2.5 && dx * dx + dot(aside, aside) > 9 ? 1 : count.y;
        float area = span.x * span.y / (2 * cols);
        for (int j = 0; j < 2 * cols; j++) {
            vec2 zy = pane[i].xz + span * ((vec2(j % cols, j / cols) + 0.5) / vec2(cols, 2));
            vec3 q = vec3(wall[i].x, zy.y, zy.x);
            float r2 = dot(q - p, q - p) + 0.4;
            float sky = area * dx / (r2 * sqrt(r2)) * visible(p, q);
            if (wall[i].z > 0) {
                result.r += sky * 0.6;
                continue;
            }
            result.r += sky;
            if (sun.w <= 0)
                continue;
            vec3 at = (sun_to * vec4(q, 1)).xyz;
            float depth = textureLod(sunshine, at.xy, 0).r;
            float travel = (depth - at.z) * sun.w;
            if (depth >= 1 || travel < 0.08)
                continue;                   /* frame, curtain or no hit */
            vec3 hit = q - sun.xyz * travel;
            vec3 to = p - hit;
            float dist2 = dot(to, to) + 0.6;
            /* Floor and table tops return light upwards, walls towards the window. */
            float facing = max(to.y, 0.35 * dot(to, sun.xyz));
            if (facing > 0)
                result.g += area * abs(sun.x) * facing / (dist2 * sqrt(dist2)) * visible(p, hit + sun.xyz * 0.12);
        }
    }
    for (int i = 0; i < 2; i++) {
        if (lamp[i].w <= 0)
            continue;
        vec3 to = lamp[i].xyz - p;
        float seen = 0;
        for (int j = 0; j < 4; j++) {
            vec3 corner = vec3((j & 1) - 0.5, 0, (j >> 1) - 0.5);
            seen += visible(p, lamp[i].xyz + corner * 0.65);
        }
        result[2 + i] = lamp[i].w * (0.15 + 0.85 * seen / 4) * 3.0 / (dot(to, to) + 1.8);
    }
}
