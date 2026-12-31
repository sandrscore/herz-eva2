#version 450
/* Evens out the grain along one axis, but not over edges. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 2, binding = 1) uniform sampler2D depths;
layout(set = 3, binding = 0) uniform Way {
    ivec4 way;          /* step, and how many pixels across have one place in the image. Resolution. */
};

float depth_at(ivec2 p) { return texelFetch(depths, min(p * way.z + way.z / 2, textureSize(depths, 0) - 1), 0).r; }

void include_sample(inout vec4 sum, inout float weight, vec4 color, float difference, float slope, float z, int i, int reach)
{
    float k = max(0, 1 - abs(difference - slope * i) / (z * 0.01 + 1e-12)) * exp(-float(i * i) / float(reach * reach));
    sum += color * k;
    weight += k;
}

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy), step = way.xy, last = textureSize(image, 0) - 1;
    int reach = clamp(way.w + 1, 2, 5);
    /* Most of the picture has no grain. Keep the four samples from this test for the filter. */
    vec4 sum = texelFetch(image, p, 0);
    ivec2 left = max(p - step, ivec2(0)), right = min(p + step, last);
    vec4 a = texelFetch(image, left, 0), b = texelFetch(image, right, 0);
    vec4 c = texelFetch(image, max(p - step * reach, ivec2(0)), 0);
    vec4 d = texelFetch(image, min(p + step * reach, last), 0);
    vec4 low = min(sum, min(min(a, b), min(c, d))), high = max(sum, max(max(a, b), max(c, d)));
    if (any(greaterThanEqual(high - low, vec4(1.5 / 255)))) {
        /* Over a flat surface the depth changes evenly from pixel to pixel. */
        float z = depth_at(p), dl = depth_at(left) - z, dr = depth_at(right) - z;
        float slope = abs(dl) < abs(dr) ? -dl : dr, weight = 1;
        int first = max(-reach, step.x != 0 ? -p.x : -p.y);
        int end = min(reach, step.x != 0 ? last.x - p.x : last.y - p.y);
        if (first == -reach)
            include_sample(sum, weight, c, depth_at(p - step * reach) - z, slope, z, -reach, reach);
        for (int i = max(first, 1 - reach); i < -1; i++) {
            ivec2 q = p + step * i;
            include_sample(sum, weight, texelFetch(image, q, 0), depth_at(q) - z, slope, z, i, reach);
        }
        if (first < 0)
            include_sample(sum, weight, a, dl, slope, z, -1, reach);
        if (end > 0)
            include_sample(sum, weight, b, dr, slope, z, 1, reach);
        for (int i = 2; i <= min(end, reach - 1); i++) {
            ivec2 q = p + step * i;
            include_sample(sum, weight, texelFetch(image, q, 0), depth_at(q) - z, slope, z, i, reach);
        }
        if (end == reach)
            include_sample(sum, weight, d, depth_at(p + step * reach) - z, slope, z, reach, reach);
        sum /= weight;
    }
    result = sum;
}
