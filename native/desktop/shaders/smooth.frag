#version 450
/* Evens out the grain along one axis, but not over edges. The second time it gives what to
 * multiply the picture by. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 2, binding = 1) uniform sampler2D depths;
layout(set = 3, binding = 0) uniform Way {
    ivec4 way;          /* step, 1 for the last time, resolution */
    ivec4 part;         /* how many pixels across have one place in the image */
    vec4 sun;           /* its colour, by how bright it is */
    vec4 panel;         /* the same for what shines in the room */
};

float depth_at(ivec2 p) { return texelFetch(depths, min(p * part.x + part.x / 2, textureSize(depths, 0) - 1), 0).r; }

/* Most of the picture has no grain. True if the nearest and the furthest place on both sides are like this one. */
bool even(ivec2 p, ivec2 step, ivec2 last, int reach, vec4 here)
{
    vec4 low = here, high = here;
    for (int i = 0; i < 4; i++) {
        vec4 there = texelFetch(image, clamp(p + step * (i < 2 ? 1 : reach) * (i % 2 * 2 - 1), ivec2(0), last), 0);
        low = min(low, there), high = max(high, there);
    }
    return all(lessThan(high - low, vec4(1.5 / 255)));
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy), step = way.xy, last = textureSize(image, 0) - 1;
    vec4 sum = texelFetch(image, p, 0);
    int reach = clamp(way.w + 1, 2, 5);
    if (!even(p, step, last, reach, sum)) {
        float z = depth_at(p);
        /* Over a flat surface the depth changes evenly from pixel to pixel. */
        float a = z - depth_at(clamp(p - step, ivec2(0), last)), b = depth_at(clamp(p + step, ivec2(0), last)) - z;
        float slope = abs(a) < abs(b) ? a : b, weight = 1;
        for (int i = -reach; i <= reach; i++) {
            ivec2 q = p + step * i;
            if (i == 0 || any(lessThan(q, ivec2(0))) || any(greaterThan(q, last)))
                continue;
            float k = max(0, 1 - abs(depth_at(q) - z - slope * i) / (z * 0.01 + 1e-12)) * exp(-float(i * i) / float(reach * reach));
            sum += texelFetch(image, q, 0) * k;
            weight += k;
        }
        sum /= weight;
    }
    if (way.z == 0) {
        result = sum;
        return;
    }
    /* Dark places keep a little of the room's own light, which is cooler than the lamps'. */
    vec3 lit = mix(vec3(0.44, 0.44, 0.5), vec3(1), sum.r);
    lit += sun.rgb * sum.g + panel.rgb * sum.b;
    /* The picture times colour plus alpha: up to twice as bright */
    result.a = sun.r + panel.r > 0 ? clamp(min(lit.r, min(lit.g, lit.b)), 0, 1) : 0;
    result.rgb = lit - result.a;
}
