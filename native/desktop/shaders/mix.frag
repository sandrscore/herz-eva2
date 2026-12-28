#version 450
/* Part of the way from one picture to another of the same size */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D first;
layout(set = 2, binding = 1) uniform sampler2D second;
layout(set = 3, binding = 0) uniform Mix { vec4 part; };

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    result = mix(texelFetch(first, p, 0), texelFetch(second, p, 0), part.x);
}
