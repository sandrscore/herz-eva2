#version 450
/* A corner of a giant as the camera sees it, and which way it faces */
layout(location = 0) in vec3 place;
layout(location = 1) in vec4 facing;
layout(location = 0) out vec3 facing_out;
layout(set = 1, binding = 0) uniform To { mat4 to; };
void main() { gl_Position = to * vec4(place, 1), facing_out = facing.xyz; }
