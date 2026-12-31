/* The arithmetic of span() in gs.c up to the blending, which the card does. */
layout(location = 0) noperspective in vec4 color_in;
layout(location = 1) noperspective in vec4 at;
layout(location = 2) flat in vec4 within;   /* least and greatest place in the texture */
layout(location = 3) noperspective in vec4 facing;  /* w: how strongly, normally 1 */
layout(location = 4) flat in uint which;    /* its model's lamps, or 0 */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
struct Lamps { vec4 to[3], color[3], ambient, middle; };    /* middle: between the first lamp and the camera.
                                                             * Its w: how strong the highlight is, negative for a small one, or 0 */
layout(std430, set = 2, binding = 1) readonly buffer All { Lamps lamps[]; };
layout(set = 3, binding = 0) uniform State {
    ivec4 size;         /* texture width and height, wrap modes */
    ivec4 region;       /* min u, max u, min v, max v */
    ivec4 test;         /* alpha test, reference, 1 to draw what fails it, blend mode */
    ivec4 texture_mode; /* textured, function, has alpha, linear */
    ivec4 fog;          /* color, on */
    ivec4 extra;        /* fixed alpha or -1, alpha of a drawn picture or -1, whether its black is clear, resolution */
    ivec4 wide;         /* margin at the left and right, HD glyph, size of HD artwork or 0, whether its alpha is the same everywhere */
};
bool drawn() { return extra.y >= 0 && extra.w > 1; }    /* reads a drawn picture, as large as this one */

// TEX0 and sprite bounds are always expressed in original pixels.
int artwork_scale() {
    return extra.y >= 0 ? 1 : wide.z > 0 ? wide.z : wide.y != 0 ? textureSize(image, 0).x / size.x : 1;
}

/* `scale` is a power of two for all artwork but the few that are 3 times as large. */
int wrap(int v, int mode, int low, int high, int n)
{
    int scale = artwork_scale();
    if (scale == 2 || scale == 4) {
        if (mode == 0) return v & (n * scale - 1);
        if (mode == 1) return clamp(v, 0, n * scale - 1);
        if (mode == 2) return clamp(v, low * scale, high * scale + scale - 1) & (n * scale - 1);
        return ((((v >> scale / 2) & low) | high) & (n - 1)) * scale + (v & (scale - 1));
    }
    if (scale > 1) {
        int cell = int(floor(float(v) / scale));
        int offset = v - cell * scale;
        if (mode == 1) return clamp(v, 0, n * scale - 1);
        if (mode == 2) return clamp(v, low * scale, high * scale + scale - 1) % (n * scale);
        return (mode == 0 ? cell & (n - 1) : ((cell & low) | high) & (n - 1)) * scale + offset;
    }
    scale = extra.w;
    if (drawn()) {
        if (mode == 1) return clamp(v, 0, n * scale - 1);
        if (mode == 2) return clamp(v, low * scale, high * scale + scale - 1);
        int cell = int(floor((float(v) + 0.5) / scale));
        return (mode == 0 ? cell & (n - 1) : ((cell & low) | high) & (n - 1)) * scale + v - cell * scale;
    }
    if (mode == 0) return v & (n - 1);
    if (mode == 1) return clamp(v, 0, n - 1);
    if (mode == 2) return clamp(v, low, high) & (n - 1);
    return ((v & low) | high) & (n - 1);
}

int column(int u)
{
    if (extra.y >= 0 && wide.x > 0)
        return clamp(u + wide.x * extra.w, 0, textureSize(image, 0).x - 1);
    u = wrap(u, size.z, region.x, region.y, size.x);
    return wide.z > 0 ? min(u, textureSize(image, 0).x - 1) : u;    /* The artwork ends where the picture does, before the texture's size. */
}

int row(int v)
{
    v = wrap(v, size.w, region.z, region.w, size.y);
    return wide.z > 0 ? min(v, textureSize(image, 0).y - 1) : v;
}

ivec4 at_texel(ivec2 p)
{
    ivec4 c = ivec4(texelFetch(image, p, 0) * 255 + 0.5);
    if (extra.y >= 0)
        c.a = extra.z != 0 && c.rgb == ivec3(0) ? 0 : extra.y;
    return c;
}

ivec4 texel(int u, int v) { return at_texel(ivec2(column(u), row(v))); }

/* The game blurs the scene behind its menus by mixing shifted copies of it, each read between
 * its pixels. Here those are too small to hide the shift, so take in as much as they did. */
ivec4 blurred(vec2 place)
{
    vec3 sum = vec3(0);
    place.x += wide.x;
    for (int i = 0; i < 16; i++)
        sum += textureLod(image, (place + (vec2(i & 3, i >> 2) - 1.5) * 0.625) * extra.w / textureSize(image, 0), 0).rgb;
    ivec3 c = ivec3(sum / 16 * 255 + 0.5);
    return ivec4(c, extra.z != 0 && c == ivec3(0) ? 0 : extra.y);
}

/* The same as below with a quarter of the reads: each is the mean of four texels. Not where clear ones would lend their
 * color, or where only a part of the texture repeats. */
ivec4 averaged_fast(vec2 place, vec2 across, vec2 down, vec4 edges, int n)
{
    vec2 full = vec2(size.xy * artwork_scale()), all = vec2(textureSize(image, 0));
    vec4 sum = vec4(0);
    for (int i = 0; i < n * n; i++) {
        vec2 part = (vec2(i % n, i / n) + 0.5) / n - 0.5;
        vec2 p = clamp(place + across * part.x + down * part.y, edges.xy, edges.zw) / 16;
        p = mix(mod(p, full), clamp(p, vec2(0), full), equal(size.zw, ivec2(1)));
        sum += textureLod(image, p / all, 0);
    }
    return ivec4(sum / (n * n) * 255 + 0.5);
}

/* HD artwork drawn at less than its size, such as a face far away: the mean of the area under
 * this pixel. Single samples would skip lines and shimmer. */
ivec4 averaged(vec2 place, vec2 across, vec2 down, vec4 edges, int n)
{
    bool fades = extra.x < 0 && texture_mode.z != 0;    /* clear texels have no color to add */
    vec4 sum = vec4(0);
    float weight = 0;
    for (int i = 0; i < n * n; i++) {
        vec2 part = (vec2(i % n, i / n) + 0.5) / n - 0.5;
        ivec2 p = ivec2(floor(clamp(place + across * part.x + down * part.y, edges.xy, edges.zw) / 16));
        vec4 c = vec4(texel(p.x, p.y));
        float k = fades ? c.a + 0.001 : 1;
        sum += vec4(c.rgb * k, c.a);
        weight += k;
    }
    return ivec4(vec4(sum.rgb / weight, sum.a / (n * n)) + 0.5);
}

#ifndef WHOLE
bool passes(int alpha)
{
    switch (test.x) {
    case 0: return false;
    case 1: return true;
    case 2: return alpha < test.y;
    case 3: return alpha <= test.y;
    case 4: return alpha == test.y;
    case 5: return alpha >= test.y;
    case 6: return alpha > test.y;
    default: return alpha != test.y;
    }
}
#endif

void main()
{
    ivec4 color = ivec4(color_in + 0.01);
    /* The vertex programs add up the lamps' light at the corners only, so every polygon has its own even shade. This
     * is the same sum for every pixel. */
    vec3 n = facing.xyz / max(length(facing.xyz), 1e-9) * facing.w;
    if (which != 0) {
        vec3 light = lamps[which].ambient.rgb;
        for (int i = 0; i < 3; i++)
            light += lamps[which].color[i].rgb * max(dot(n, lamps[which].to[i].xyz), 0);
        color.rgb = ivec3(min(color_in.rgb * light, 255) + 0.01);
    }
    if (texture_mode.x != 0) {
        vec2 place = at.xy / at.z;
        vec2 across = dFdx(place) * artwork_scale(), down = dFdy(place) * artwork_scale();
        vec4 edges = within;
        float area = max(length(across), length(down)) / 16;    /* texels of the artwork per pixel */
        if (drawn())
            place *= extra.w;
        else if (wide.y != 0) {
            // The letter boundaries are edges. Sample the centres of the
            // output pixels even when text is squeezed horizontally.
            place += 0.5 * (dFdx(place) + dFdy(place));
            place = clamp(place, within.xy, within.zw) * artwork_scale();
        } else if (artwork_scale() > 1) {
            // A 1:1 sprite's bounds are the centres of its first and last PS2
            // texels. Centre the new samples around each of those and use the
            // full HD cell, keeping the filter inside its half-texel inset.
            int scale = artwork_scale();
            vec2 step16 = (dFdx(place) + dFdy(place)) * extra.w;
            bvec2 aligned = lessThan(abs(abs(step16) - 16.0), vec2(0.02));
            vec2 pad = vec2(0.0);
            for (int axis = 0; axis < 2; axis++) {
                if (aligned[axis] && mod(within[axis], 16.0) == 8.0 && mod(within[axis+2], 16.0) == 8.0) {
                    place[axis] -= sign(step16[axis]) * (8.0 - 8.0 / extra.w);
                    pad[axis] = 8.0 - 8.0 / scale;
                }
            }
            edges = vec4(within.xy - pad, within.zw + pad) * scale;
            place = clamp(place * scale, edges.xy, edges.zw);
        } else
            place = clamp(place, within.xy, within.zw);
        ivec2 p = ivec2(floor(place + 0.02));
        ivec4 tex;
        if (texture_mode.w != 0 && drawn()) {
            tex = blurred(at.xy / at.z / 16);
        } else if (area > 1.5 && artwork_scale() > 1 && wide.y == 0) {
            bool fades = extra.x < 0 && texture_mode.z != 0;
            if ((!fades || wide.w != 0) && size.z < 2 && size.w < 2)
                tex = averaged_fast(place, across, down, edges, area > 4 ? 4 : 2);
            else
                tex = averaged(place, across, down, edges, int(clamp(ceil(area), 2, 4)));
        } else if (texture_mode.w != 0) {
            p -= 8;
            ivec2 f = p & 15;
            p >>= 4;
            ivec4 near = ivec4(column(p.x), row(p.y), column(p.x + 1), row(p.y + 1));
            ivec4 a = at_texel(near.xy), b = at_texel(near.zy), c = at_texel(near.xw), d = at_texel(near.zw);
            /* The PS2 reads most 2D pictures exactly on their pixels, so the color of clear ones
             * does not show. Between them it would, as a rim. */
            if (extra.w > 1 && test.w != 0 && extra.x < 0 && texture_mode.z != 0) {
                ivec4 on = ivec4(a.a, b.a, c.a, d.a);
                if (on != ivec4(0) && any(equal(on, ivec4(0)))) {
                    vec4 part = vec4(greaterThan(on, ivec4(0))) * (vec4(16 - f.x, f.x, 16 - f.x, f.x) * vec4(16 - f.yy, f.yy) + 0.001);
                    ivec3 color = ivec3((a.rgb * part.x + b.rgb * part.y + c.rgb * part.z + d.rgb * part.w) / dot(part, vec4(1)) + 0.5);
                    a.rgb = b.rgb = c.rgb = d.rgb = color;
                }
            }
            a += (b - a) * f.x >> 4;
            c += (d - c) * f.x >> 4;
            tex = a + ((c - a) * f.y >> 4);
        } else {
            tex = texel(p.x >> 4, p.y >> 4);
        }
        ivec4 mixed = texture_mode.y == 1 ? tex : tex * color >> 7;
        int alpha = texture_mode.y == 0 ? mixed.a : tex.a;
        if (texture_mode.y >= 2) {
            mixed += color.a;
            if (texture_mode.y == 2)
                alpha = tex.a + color.a;
        }
        color = clamp(ivec4(mixed.rgb, texture_mode.z != 0 ? alpha : color.a), 0, 255);
    }
#ifndef WHOLE
    if (passes(color.a) == (test.z != 0))
        discard;
#endif
    if (fog.w != 0) {
        float clear = at.w;
        if (which != 0) {
            float strength = lamps[which].middle.w;
            float d = max(dot(n, lamps[which].middle.xyz), 0);
            clear *= 1 - min(abs(strength) * pow(d, strength < 0 ? 32 : 16), 1);
        }
        int f = clamp(int(clear), 0, 255);
        color.rgb = color.rgb * f + fog.rgb * (256 - f) >> 8;
    }
    /* The PS2 rounds down after blending, the card to the nearest. A little less than a half,
     * or the card's own small errors would turn exact results into the next lower ones. */
    float k = float(extra.x >= 0 ? extra.x : color.a) / 128;
    vec3 c = vec3(color.rgb);
    if (test.w == 1)
        c = c * k - (k < 1 ? 0.42 : 0);
    else if (test.w == 2)
        c = floor(c * k);
    else if (test.w == 3)
        c = ceil(c * k);
    result = vec4(c / 255, k);
}
