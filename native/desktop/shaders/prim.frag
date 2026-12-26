#version 450
/* The arithmetic of span() in gs.c up to the blending, which the card does. */
layout(location = 0) noperspective in vec4 color_in;
layout(location = 1) noperspective in vec4 at;
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 3, binding = 0) uniform State {
    ivec4 size;         /* texture width and height, wrap modes */
    ivec4 region;       /* min u, max u, min v, max v */
    ivec4 test;         /* alpha test, reference, 1 to draw what fails it, blend mode */
    ivec4 texture_mode; /* textured, function, has alpha, linear */
    ivec4 fog;          /* color, on */
    ivec4 extra;        /* fixed alpha or -1, alpha of a drawn picture or -1, whether its black is clear */
};

int wrap(int v, int mode, int low, int high, int n)
{
    if (mode == 0) return v & (n - 1);
    if (mode == 1) return clamp(v, 0, n - 1);
    if (mode == 2) return clamp(v, low, high) & (n - 1);
    return ((v & low) | high) & (n - 1);
}

ivec4 texel(int u, int v)
{
    ivec2 p = ivec2(wrap(u, size.z, region.x, region.y, size.x), wrap(v, size.w, region.z, region.w, size.y));
    ivec4 c = ivec4(texelFetch(image, p, 0) * 255 + 0.5);
    if (extra.y >= 0)
        c.a = extra.z != 0 && c.rgb == ivec3(0) ? 0 : extra.y;
    return c;
}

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

void main()
{
    ivec4 color = ivec4(color_in + 0.01);
    if (texture_mode.x != 0) {
        ivec2 p = ivec2(floor(at.xy / at.z + 0.02));
        ivec4 tex;
        if (texture_mode.w != 0) {
            p -= 8;
            ivec2 f = p & 15;
            p >>= 4;
            ivec4 a = texel(p.x, p.y), b = texel(p.x + 1, p.y), c = texel(p.x, p.y + 1), d = texel(p.x + 1, p.y + 1);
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
    if (passes(color.a) == (test.z != 0))
        discard;
    if (fog.w != 0) {
        int f = clamp(int(at.w), 0, 255);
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
