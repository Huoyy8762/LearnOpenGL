#version 330 core

out vec4 output_color;

uniform vec3 model_color;
uniform vec3 light_color;

void main()
{
    output_color = vec4(light_color * model_color, 1.0);
}