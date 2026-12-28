#version 450
/* Which way the giants face, as round as the game shades them and not flat by polygon, where they are what the picture shows. */
layout(location = 0) out vec4 result;
layout(location = 0) in vec3 facing;
layout(set = 2, binding = 0) uniform sampler2D depths;

void main()
{
    float there = texelFetch(depths, ivec2(gl_FragCoord.xy), 0).r;
    if (abs(there - gl_FragCoord.z) > there * 0.006 || dot(facing, facing) < 1e-6)
        discard;
    result = vec4(normalize(facing), 1);
}
