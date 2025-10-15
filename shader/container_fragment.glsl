#version 330 core
out vec4 output_color;

in vec2 tex_coord;

uniform sampler2D skybox;

void main() {
    output_color = texture(skybox, tex_coord);
}