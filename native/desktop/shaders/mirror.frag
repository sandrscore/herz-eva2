#version 450
/* What a hard floor mirrors faintly, looked up in the picture itself. What the picture does not show is not there. */
layout(location = 0) out vec4 result;       /* times alpha */
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 2, binding = 1) uniform sampler2D colors;
layout(set = 3, binding = 0) uniform State {
    mat4 back;          /* from PS2 pixels and depth to the world around the camera */
    mat4 to;            /* from there to the picture, -1..1 with y up */
    vec4 view;          /* resolution, margin, the floor's height, how much it mirrors */
    vec4 hard;          /* where the hard floor is: from and to on x, from and to on z */
    vec4 soft[2];       /* mats on it */
    ivec4 part;         /* how many pixels across have one place here. Third: how bright the walls are beside the floor, of 100. */
};

float depth_at(ivec2 p) { return texelFetch(depths, clamp(p, ivec2(0), textureSize(depths, 0) - 1), 0).r * 4294967296.0; }
vec4 place(ivec2 p, float z)                /* and the distance */
{
    vec4 h = back * vec4(vec2(p) / view.x - vec2(view.y, 0), z, 1);
    return vec4(h.xyz, 1) / h.w;
}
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
float noise(vec2 p) { return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))); }

void main()
{
    ivec2 size = textureSize(depths, 0), p = min(ivec2(gl_FragCoord.xy) * part.x + part.x / 2, size - 1);
    float z = depth_at(p);
    result = vec4(0);
    if (z <= 0 || z > 16777216)
        return;
    vec4 here = place(p, z);
    if (!is_hard(here))
        return;
    vec3 way = normalize(here.xyz);
    /* Polished floors reflect a cone. Vary the ray across neighbouring pixels so
     * the smoothing pass keeps contact detail and diffuses distant shapes. */
    vec2 pixel = floor(gl_FragCoord.xy);
    float turn = noise(pixel), angle = 6.2831853 * noise(pixel.yx);
    float grazing = 1 - clamp(abs(way.y), 0, 1);
    float strong = view.w * mix(0.21, 0.9, pow(grazing, 2.5));
    way.y = -way.y;
    vec3 across = abs(way.y) > 0.999 ? vec3(1, 0, 0) : normalize(vec3(way.z, 0, -way.x));
    float radius = 0.095 * sqrt(noise(pixel * vec2(-1, 1)));
    way = normalize(way + radius * (cos(angle) * across + sin(angle) * cross(way, across)));
    if (way.y <= 0)
        return;
    const int COUNT = 48;
    const float REACH = 9;
    float last = 0;
    ivec2 at = ivec2(-1);
    float edge = 0;
    for (int i = 0; i < COUNT; i++) {
        float t = REACH * pow((i + turn) / COUNT, 1.6) + 0.01;
        vec4 h = to * vec4(here.xyz + way * t, 1);
        vec2 s = vec2(h.x / h.w + 1, 1 - h.y / h.w) / 2;
        if (h.w <= 0 || any(lessThan(s, vec2(0))) || any(greaterThan(s, vec2(1))))
            break;
        ivec2 q = ivec2(s * size);
        float there = depth_at(q), away = there <= 0 || there > 16777216 ? 1e9 : place(q, there).w;
        if (h.w > away + 0.01) {
            /* A foreground obstruction is not a hit. Keep looking along this ray. */
            if (h.w - away > 0.05 + (t - last) * 1.1) {
                last = t;
                continue;
            }
            float near = last, far = t, thick = 0.05 + (t - last) * 1.1;
            for (int k = 0; k < 5; k++) {
                float half_way = (near + far) / 2;
                vec4 m = to * vec4(here.xyz + way * half_way, 1);
                ivec2 c = ivec2(vec2(m.x / m.w + 1, 1 - m.y / m.w) / 2 * size);
                float d = depth_at(c), behind = d > 0 && d <= 16777216 ? m.w - place(c, d).w : 0;
                if (behind > 0.005 && behind < thick) far = half_way, at = c; else near = half_way;
            }
            if (at.x < 0)
                return;
            /* Fade uncertain crossings at silhouettes and all four screen edges. */
            float error = (to * vec4(here.xyz + way * far, 1)).w - place(at, depth_at(at)).w;
            if (error > 0.06)
                return;
            vec2 border = min(s, 1 - s);
            last = far;
            edge = smoothstep(0.0, 0.08, min(border.x, border.y)) * (1 - smoothstep(0.02, 0.06, error));
            break;
        }
        last = t;
    }
    if (at.x < 0)
        return;
    strong *= edge * (1 - smoothstep(0.0, REACH, last)) / (1 + 0.35 * last);
    /* The floor gives up only as much of its own light as an ordinary wall gives back. Else it gets duller as a whole. */
    result = vec4(texelFetch(colors, clamp(at, ivec2(0), size - 1), 0).rgb * strong, strong * part.z / 100.0);
}
