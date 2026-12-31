#version 450
/* Evens out the grain along one axis, but not over edges. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 2, binding = 1) uniform sampler2D depths;
layout(set = 3, binding = 0) uniform Way {
    ivec4 way;          /* step, and how many pixels across have one place in the image. Resolution. */
};

float depth_at(ivec2 p) { return texelFetch(depths, min(p * way.z + way.z / 2, textureSize(depths, 0) - 1), 0).r; }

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
    result = sum;
}
