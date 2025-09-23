#version 330 core
in vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture;

void main() {
    vec4 tex_color = texture(texture, vert_tex_coord);
    if(tex_color.a < 0.1)
        discard;
    output_color = tex_color;
}