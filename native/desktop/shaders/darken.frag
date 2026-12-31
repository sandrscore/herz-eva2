#version 450
/* What to multiply the picture by, from the light that reaches it */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D light;
layout(set = 3, binding = 0) uniform Colors {
    vec4 sun;           /* its colour, by how bright it is */
    vec4 panel;         /* the same for what shines in the room */
};

void main()
{
    vec3 here = texelFetch(light, ivec2(gl_FragCoord.xy), 0).rgb;
    /* Dark places keep a little of the room's own light, which is cooler than the lamps'. */
    vec3 lit = mix(vec3(0.44, 0.44, 0.5), vec3(1), here.r);
    lit += sun.rgb * here.g + panel.rgb * here.b;
    /* The picture times colour plus alpha: up to twice as bright */
    result.a = sun.r + panel.r > 0 ? clamp(min(lit.r, min(lit.g, lit.b)), 0, 1) : 0;
    result.rgb = lit - result.a;
}
