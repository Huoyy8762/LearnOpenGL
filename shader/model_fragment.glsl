#version 330 core
in vec3 normal; // 世界空间法向量
in vec3 fragment_coord; // 当前计算的片段的世界空间坐标
out vec4 output_color;

uniform vec3 model_color;
uniform vec3 camera_coord;
uniform vec3 light_color;
uniform vec3 light_coord;

const float ambient_strength = 0.4; // 环境光强度
const float specular_strength = 0.5; // 镜面反射强度
const float shininess = 64; // 反光度

void main()
{
    vec3 normal_vec = normalize(normal);
    // 计算漫反射分量diffuse
    vec3 light_vec = normalize(light_coord - fragment_coord);
    float diffuse = max(dot(normal_vec, light_vec), 0.0);
    // 计算镜面反射分量specular
    vec3 view_vec = normalize(camera_coord - fragment_coord);
    vec3 reflect_vec = reflect(-light_vec, normal_vec); // reflect函数要求第一个向量是从光源指向片段位置的向量
    float specular = specular_strength * pow(max(dot(view_vec, reflect_vec), 0.0), shininess);

    output_color = vec4((ambient_strength + diffuse + specular) * light_color * model_color, 1.0);
}