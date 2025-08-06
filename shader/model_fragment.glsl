#version 330 core

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    // Fatt = 1.0 / (Kc + Kl ∗ d + Kq ∗ d2) 光强衰减公式
    float constant;  // Kc
    float linear;    // Kl
    float quadratic; // Kq
};

struct Material{
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

in vec3 normal;         // 当前计算的片段的世界空间法向量
in vec3 fragment_coord; // 当前计算的片段的世界空间坐标
in vec2 diffuse_tex_coord; // 漫反射纹理坐标
out vec4 output_color;

uniform Light light;
uniform Material material;
uniform vec3 camera_coord;

void main()
{
    vec3 normal_vec = normalize(normal);
    float distance = length(light.position - fragment_coord);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    // 计算环境光分量ambient
    vec3 ambient = light.ambient * vec3(texture(material.diffuse, diffuse_tex_coord));
    // 计算漫反射分量diffuse
    vec3 light_vec = normalize(light.position - fragment_coord);
    float diffuse_cos = max(dot(normal_vec, light_vec), 0.0);
    vec3 diffuse = light.diffuse * diffuse_cos *  vec3(texture(material.diffuse, diffuse_tex_coord));
    // 计算镜面反射分量specular
    vec3 view_vec = normalize(camera_coord - fragment_coord);
    vec3 reflect_vec = reflect(-light_vec, normal_vec); // reflect函数要求第一个向量是从光源指向片段位置的向量
    float specular_cos = pow(max(dot(view_vec, reflect_vec), 0.0), material.shininess);
    vec3 specular = light.specular * (specular_cos * vec3(texture(material.specular, diffuse_tex_coord)));

    output_color = vec4((ambient + (diffuse + specular) * attenuation), 1.0);
}