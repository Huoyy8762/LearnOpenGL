#version 330 core
in vec2 vert_tex_coord;

out vec4 output_color;

uniform sampler2D texture_channel;

// 反相
// 从屏幕纹理中取颜色值，然后用1.0减去它
// void main() {
//     vec3 color = texture(texture_channel, vert_tex_coord).rgb;
//     output_color = vec4((1.0 - color), 1.0);
// }

// 灰度
// 取所有的颜色分量，将它们平均化
// 人眼会对绿色更加敏感一些，而对蓝色不那么敏感，所以为了获取物理上更精确的效果，我们需要使用加权的(Weighted)通道
// void main() {
//     vec3 color = texture(texture_channel, vert_tex_coord).rgb;
//     float avg = 0.2126 * color.r + 0.7152 * color.g + 0.0722 * color.b;
//     output_color = vec4(vec3(avg), 1.0);
// }

/*
void main() {
    // 采样的像素点与当前像素点的距离(像素数)，增大采样距离会增大模糊程度
    // float sample_distacne = 2.0;
    // 获取纹理的宽度和高度并计算水平和垂直偏移量
    vec2 pixel_offset = 1.0 / vec2(textureSize(texture_channel, 0));
    // pixel_offset *= sample_distacne;
    vec2 offsets[9] = vec2[](
    // 9个方向的偏移量
    vec2(-pixel_offset.x, pixel_offset.y),  // 左上
    vec2(0.0, pixel_offset.y),              // 正上
    vec2(pixel_offset.x, pixel_offset.y),   // 右上
    vec2(-pixel_offset.x, 0.0),             // 左
    vec2(0.0, 0.0),                         // 中
    vec2(pixel_offset.x, 0.0),              // 右
    vec2(-pixel_offset.x, -pixel_offset.y), // 左下
    vec2(0.0, -pixel_offset.y),             // 正下
    vec2(pixel_offset.x, -pixel_offset.y)   // 右下
    );

    // 核(Kernel)或卷积矩阵(Convolution Matrix)
    // float kernel[9] = float[](
    // // 锐化(Sharpen)核
    // -1, -1, -1, //
    // -1, 9, -1,  //
    // -1, -1, -1  //
    // );

    float kernel[9] = float[](
    // 边缘检测(Edge-detection)核
    1, 1, 1,  //
    1, -8, 1, //
    1, 1, 1   //
    );

    // float kernel[9] = float[](
    // // 模糊(Blur)核
    // 1.0 / 16, 2.0 / 16, 1.0 / 16, //
    // 2.0 / 16, 4.0 / 16, 2.0 / 16, //
    // 1.0 / 16, 2.0 / 16, 1.0 / 16  //
    // );

    // 当前像素和周围像素的颜色值
    vec3 sample_tex[9];
    for(int i = 0; i < 9; i++) {
        sample_tex[i] = vec3(texture(texture_channel, vert_tex_coord.st + offsets[i]));
    }
    // 应用核到当前像素
    vec3 color = vec3(0.0);
    for(int i = 0; i < 9; i++) {
        color += sample_tex[i] * kernel[i];
    }
    output_color = vec4(color, 1.0);
}
*/

void main() {
    vec3 color = texture(texture_channel, vert_tex_coord).rgb;
    output_color = vec4(color, 1.0);
}