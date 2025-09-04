#version 330 core
in vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture;

void main() {
    output_color = texture(texture, vert_tex_coord);
    // 内建gl_FragCoord向量的z值包含了那个特定片段的深度值
    // output_color = vec4(vec3(gl_FragCoord.z), 1.0f);
}