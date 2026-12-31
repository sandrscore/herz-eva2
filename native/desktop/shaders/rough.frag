#version 450
/* Over most of a floor or a wall the light hardly changes from pixel to pixel. If the nearest places that light.frag has worked
 * out before are on the same surface and agree, this one is between them. All others are left to light.frag. */
layout(location = 0) out vec4 result;
layout(location = 1) out vec4 again;        /* the same, as smooth.frag goes from one picture to the other and back */
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 2, binding = 1) uniform sampler2D marks;
layout(set = 2, binding = 2) uniform sampler2D rough;
layout(set = 2, binding = 3) uniform sampler2D painted;
layout(set = 3, binding = 0) uniform State { ivec4 part; };    /* how many pixels across have one place in `rough`, 1 if the sun is as in
                                                                * the finished picture, the same for the ceiling,
                                                                * pixels to the neighbours */

float depth_at(ivec2 p) { return texelFetch(depths, clamp(p, ivec2(0), textureSize(depths, 0) - 1), 0).r * 4294967296.0; }

int mark_at(ivec2 p) { return int(texelFetch(marks, p, 0).a * 255 + 0.5); }

/* Over a flat surface the depth changes evenly. */
bool from_rough(ivec2 p, float z, int mark)
{
    ivec2 from = p - part.x / 2, low = ivec2(floor(vec2(from) / part.x)), q = low * part.x + part.x / 2, end = q + part.x;
    if (any(lessThan(low, ivec2(0))) || any(greaterThanEqual(end, textureSize(depths, 0))))
        return false;
    vec4 a = texelFetch(rough, low, 0), b = texelFetch(rough, low + ivec2(1, 0), 0);
    vec4 c = texelFetch(rough, low + ivec2(0, 1), 0), d = texelFetch(rough, low + 1, 0);
    vec2 f = vec2(p - q) / part.x;
    vec4 there = vec4(depth_at(q), depth_at(ivec2(end.x, q.y)), depth_at(ivec2(q.x, end.y)), depth_at(end));
    vec4 k = vec4((1 - f.x) * (1 - f.y), f.x * (1 - f.y), (1 - f.x) * f.y, f.x * f.y);
    if (abs(there.x + there.w - there.y - there.z) + abs(dot(there, k) - z) > z * 1e-4) {      /* an edge */
        float left = z - depth_at(p - ivec2(1, 0)), right = depth_at(p + ivec2(1, 0)) - z;
        float up = z - depth_at(p - ivec2(0, 1)), down = depth_at(p + ivec2(0, 1)) - z;
        vec2 slope = vec2(abs(left) < abs(right) ? left : right, abs(up) < abs(down) ? up : down);
        vec2 to = vec2(q - p), far = vec2(end - p);
        vec4 flat_on = z + slope.x * vec4(to.x, far.x, to.x, far.x) + slope.y * vec4(to.yy, far.yy);
        vec4 on = vec4(lessThan(abs(there - flat_on), vec4(z * 2e-4)));
        if (mark != 0)
            on *= vec4(equal(ivec4(mark_at(q), mark_at(ivec2(end.x, q.y)), mark_at(ivec2(q.x, end.y)), mark_at(end)), ivec4(mark)));
        if (dot(on, vec4(1)) < 2)
            return false;
        k = on * (k + 0.01), k /= dot(k, vec4(1));
        vec4 one = on.x > 0 ? a : on.y > 0 ? b : c;         /* the others do not count */
        a = on.x > 0 ? a : one, b = on.y > 0 ? b : one, c = on.z > 0 ? c : one, d = on.w > 0 ? d : one;
    }
    if (any(greaterThan((max(max(a, b), max(c, d)) - min(min(a, b), min(c, d))).rgb, vec3(2.5, 2.5, part.z != 0 ? 8 : 2.5) / 255)))
        return false;                       /* the ceiling is so weak and wide that more than this does not show */
    result = a * k.x + b * k.y + c * k.z + d * k.w;
    return true;
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    float z = depth_at(p);
    int mark = mark_at(p);
    result = again = vec4(1, 0, 0, 0);
    if (z <= 0 || z > 16777216 || mark == 255)             /* as in light.frag */
        return;
    if (!from_rough(p, z, mark))
        discard;
    if ((part.y != 0 && result.g > 0) || part.z != 0) {     /* the same as room_left there */
        /* Smoothed over, as it is there, or fine print fades */
        float weight = 0;
        for (int i = 0; i < 5; i++) {
            vec3 base = texelFetch(painted, clamp(p + part.w * ivec2(i == 1 ? 1 : i == 2 ? -1 : 0, i == 3 ? 1 : i == 4 ? -1 : 0), ivec2(0), textureSize(painted, 0) - 1), 0).rgb;
            weight += 0.2 - 0.2 * smoothstep(0.32, 1.0, max(base.r, max(base.g, base.b)));
        }
        result.gb *= mix(vec2(1), vec2(weight), notEqual(part.yz, ivec2(0)));
    }
    again = result;
}
