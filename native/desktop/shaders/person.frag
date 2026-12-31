#version 450
/* Marks the pixels where this person is what the picture shows. The number goes into alpha. */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 3, binding = 0) uniform Which { vec4 number; };

void main()
{
    float there = texelFetch(depths, ivec2(gl_FragCoord.xy), 0).r;
    if (abs(there - gl_FragCoord.z) > there * 0.006)
        discard;
    result = vec4(0, 0, 0, number.x);
}
