#version 450
/* A field: every other line of the picture */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 3, binding = 0) uniform Field { ivec4 field; };

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    if ((p.y & 1) != field.x)
        discard;
    result = vec4(texelFetch(image, ivec2(p.x, p.y >> 1), 0).rgb, 1);
}
