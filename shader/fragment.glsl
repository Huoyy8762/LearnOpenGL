#version 330 core
in  vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
    output_color = mix(texture(texture1, vert_tex_coord), texture(texture2, vert_tex_coord), 0.5);
}