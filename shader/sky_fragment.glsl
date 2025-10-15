#version 330 core
out vec4 output_color;

in vec3 tex_coord;

uniform samplerCube skybox;

void main() {
    output_color = texture(skybox, tex_coord);
}