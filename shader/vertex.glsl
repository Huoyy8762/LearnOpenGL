#version 330 core
layout (location = 0) in  vec3 position;
layout (location = 1) in  vec3 input_color;
layout (location = 2) in  vec2 input_tex_coord;


out vec3 vert_color;
out vec2 vert_tex_coord;

uniform mat4 transform;

void main()
{
    gl_Position = transform * vec4(position, 1.0);
    vert_color = input_color;
    vert_tex_coord = input_tex_coord;
}