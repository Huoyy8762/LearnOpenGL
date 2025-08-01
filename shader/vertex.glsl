#version 330 core
layout (location = 0) in vec3 position; // 当前计算的顶点的局部空间坐标
layout (location = 2) in vec3 vertex_normal; // 当前计算的顶点的法向量(局部空间)

out vec3 normal; // 当前计算的顶点的观察空间法向量
out vec3 fragment_coord; // 当前计算的片段的观察空间坐标
out vec3 light_coord_view; // 光源的观察空间坐标

uniform vec3 light_coord; // 光源的世界空间坐标

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(position, 1.0);
    normal = mat3(transpose(inverse(view * model))) * vertex_normal;// 对模型不等比缩放时，需要使用法线矩阵去乘以法向量
    fragment_coord = vec3(view * model * vec4(position, 1.0));
    light_coord_view = vec3(view * vec4(light_coord, 1.0));
}