#version 330 core
in vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture_channel;

void main() {
    vec3 col = texture(texture_channel, vert_tex_coord).rgb;
    output_color = vec4(col, 1.0);
}