#version 450
/* Marks the giants as in person.frag, with the way they face, as round as the game shades them and not flat by polygon. */
layout(location = 0) out vec4 result;
layout(location = 0) in vec3 facing;
layout(set = 2, binding = 0) uniform sampler2D depths;
layout(set = 3, binding = 0) uniform Which { vec4 number; };

void main()
{
    float there = texelFetch(depths, ivec2(gl_FragCoord.xy), 0).r;
    if (abs(there - gl_FragCoord.z) > there * 0.006)
        discard;
    result = vec4(dot(facing, facing) < 1e-6 ? vec3(0) : normalize(facing) * 0.5 + 0.5, number.x);
}
