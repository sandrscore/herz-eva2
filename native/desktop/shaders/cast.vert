#version 450
/* A corner of a person, as a lamp or the camera sees it */
layout(location = 0) in vec3 place;
layout(set = 1, binding = 0) uniform To { mat4 to; };
void main() { gl_Position = to * vec4(place, 1); }
