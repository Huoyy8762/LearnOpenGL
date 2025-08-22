#version 330 core
in vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture;

void main() {
    output_color = texture(texture, vert_tex_coord);
}