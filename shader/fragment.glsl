#version 330 core
in  vec3 vert_color;
in  vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float rate;

void main()
{
    // output_color = texture(texture1, vert_tex_coord)* vec4(vert_color, 1.0);
    output_color = mix(texture(texture1, vert_tex_coord), texture(texture2, vert_tex_coord), rate);
}