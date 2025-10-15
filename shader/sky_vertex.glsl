#version 330 core
layout(location = 0) in vec3 position;

out vec3 tex_coord; // 纹理坐标

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    tex_coord = position; // 片段着色器会根据位置向量到立方体贴图上采样
    vec4 pos = projection * view * model * vec4(position, 1.0);
    // z分量设定为w分量，接下来的透视除法会让z永远等于1.0，天空盒的片段将拥有最大深度值
    gl_Position = pos.xyww;
}