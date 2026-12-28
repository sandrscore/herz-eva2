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
    ivec4 part;         /* how many pixels across have one place here */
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
    float strong = view.w * mix(0.3, 1.0, pow(1 - abs(way.y), 1.5)), turn = noise(floor(gl_FragCoord.xy));
    way.y = -way.y;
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
            if (h.w - away > 0.1 + (t - last) * 1.1)       /* behind something: this is not what it hides */
                { last = t; continue; }
            float near = last, far = t;
            for (int k = 0; k < 5; k++) {
                float half_way = (near + far) / 2;
                vec4 m = to * vec4(here.xyz + way * half_way, 1);
                ivec2 c = ivec2(vec2(m.x / m.w + 1, 1 - m.y / m.w) / 2 * size);
                float d = depth_at(c);
                if (d > 0 && d <= 16777216 && m.w > place(c, d).w + 0.005) far = half_way, at = c; else near = half_way;
            }
            if (at.x < 0)
                at = q;
            last = far;
            edge = smoothstep(0.0, 0.08, min(s.x, min(1 - s.x, s.y)));
            break;
        }
        last = t, at = ivec2(-1);
        if (i == COUNT - 1)                 /* the far wall or the window */
            at = q, edge = smoothstep(0.0, 0.08, min(s.x, min(1 - s.x, s.y))) * 0.8;
    }
    if (at.x < 0)
        return;
    strong *= edge * (1 - 0.6 * smoothstep(0.0, REACH, last));
    result = vec4(texelFetch(colors, clamp(at, ivec2(0), size - 1), 0).rgb * strong, strong);
}
