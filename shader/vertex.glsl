#version 330 core
layout(location = 0) in vec3 position;      // 当前计算的顶点的局部空间坐标
layout(location = 1) in vec3 vertex_normal; // 当前计算的顶点的局部空间法向量
layout(location = 2) in vec2 vertex_coord;  // 纹理坐标

out vec3 normal;            // 当前计算的片段的世界空间法向量
out vec3 fragment_coord;    // 当前计算的片段的世界空间坐标
out vec2 diffuse_tex_coord; // 纹理坐标

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(position, 1.0);
    normal = mat3(transpose(inverse(model))) * vertex_normal;// 对模型不等比缩放时，需要使用法线矩阵去乘以法向量
    fragment_coord = vec3(model * vec4(position, 1.0));
    diffuse_tex_coord = vertex_coord;
}