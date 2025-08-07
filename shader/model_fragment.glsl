#version 330 core

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;  // Kc
    float linear;    // Kl
    float quadratic; // Kq
};

struct FlashLight {
    bool on;
    vec3 position;
    vec3 direction;
    float cos_inner_cutoff; // 内切光角余弦值
    float cos_outer_cutoff; // 外切光角余弦值
    float constant;  // Kc
    float linear;    // Kl
    float quadratic; // Kq
};

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

in vec3 normal;              // 当前计算的片段的世界空间法向量
in vec3 fragment_coord;      // 当前计算的片段的世界空间坐标
in vec2 diffuse_tex_coord;   // 漫反射纹理坐标
out vec4 output_color;

uniform PointLight point_light;
uniform FlashLight flash_light;
uniform Material material;
uniform vec3 camera_coord;

void main() {
    // 标准化当前片段的法向量
    vec3 normal_vec = normalize(normal);
    // 计算环境光分量ambient
    vec3 ambient = point_light.ambient * vec3(texture(material.diffuse, diffuse_tex_coord));
    // 计算漫反射分量diffuse
    vec3 light_vec = normalize(point_light.position - fragment_coord);
    float diffuse_cos = max(dot(normal_vec, light_vec), 0.0);
    vec3 diffuse = point_light.diffuse * diffuse_cos * vec3(texture(material.diffuse, diffuse_tex_coord));
    // 计算镜面反射分量specular
    vec3 view_vec = normalize(camera_coord - fragment_coord);
    vec3 reflect_vec = reflect(-light_vec, normal_vec); // reflect函数要求第一个向量是从光源指向片段位置的向量
    float specular_cos = pow(max(dot(view_vec, reflect_vec), 0.0), material.shininess);
    vec3 specular = point_light.specular * (specular_cos * vec3(texture(material.specular, diffuse_tex_coord)));
    // 计算点光源衰减
    // Fatt = 1.0 / (Kc + Kl ∗ d + Kq ∗ d2) 光强衰减公式
    float plight_distance = length(point_light.position - fragment_coord);
    float plight_attenuation = 1.0 / (point_light.constant + point_light.linear * plight_distance + point_light.quadratic * (plight_distance * plight_distance));
    diffuse *= plight_attenuation;
    specular *= plight_attenuation;

    // 聚光分量
    if(flash_light.on) {
        // I=(θ−γ)/ϵ
        // ϵ(Epsilon)是内(ϕ)和外圆锥(γ)之间的余弦值差(ϵ=ϕ−γ)，最终的I值就是在当前片段聚光的强度
        float cos_theta = dot((normalize(flash_light.position - fragment_coord)), normalize(-flash_light.direction));
        float cos_epsilon = flash_light.cos_inner_cutoff - flash_light.cos_outer_cutoff;
        float flight_distance = length(flash_light.position - fragment_coord);
        // 计算聚光衰减
        float flight_attenuation = 1.0 / (flash_light.constant + flash_light.linear * flight_distance + flash_light.quadratic * (flight_distance * flight_distance));
        float flash = clamp((cos_theta - flash_light.cos_outer_cutoff) / cos_epsilon, 0.0, 1.0);
        diffuse += (vec3(texture(material.diffuse, diffuse_tex_coord)) * flash * flight_attenuation);
        specular += (vec3(texture(material.diffuse, diffuse_tex_coord)) * flash * flight_attenuation);
    }

    output_color = vec4((ambient + diffuse + specular), 1.0);
}