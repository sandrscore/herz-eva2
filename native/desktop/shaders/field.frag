#version 450
/* A field, every other line of the picture, or the whole picture at once */
layout(location = 0) out vec4 result;
layout(set = 2, binding = 0) uniform sampler2D image;
layout(set = 3, binding = 0) uniform Field { ivec4 field; };    /* which one, scale, 1 for the whole, black pixels at the sides */

void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    int line = p.y / field.y;
    bool border = line < 2 || line >= 446;      /* the fields' first and last lines are black */
    if (field.z == 0) {
        if ((line & 1) != field.x)
            discard;
        border = false;
        p.y = (line >> 1) * field.y + p.y % field.y;
    }
    if (gl_FragCoord.x < field.w || gl_FragCoord.x > textureSize(image, 0).x - field.w)
        border = true;
    result = vec4(border ? vec3(0) : texelFetch(image, p, 0).rgb, 1);
}
