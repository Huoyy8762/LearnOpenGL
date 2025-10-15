#include "window.h"

#include <cstdint>
#include <iostream>
#include <string>

#include "camera.h"
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "model_loader.h"
#include "shader_loader.h"
#include "stb_image.h"  // stbi_set_flip_vertically_on_load

namespace {

constexpr glm::vec3 red{0.9f, 0.0f, 0.0f};
constexpr glm::vec3 green{0.2f, 0.7f, 0.2f};
constexpr glm::vec3 blue{0.1f, 0.3f, 0.9f};
constexpr glm::vec3 yellow{1.0f, 1.0f, 0.0f};
constexpr glm::vec3 white{1.0f, 1.0f, 1.0f};
constexpr glm::vec3 grey{0.8f, 0.8f, 0.8f};
constexpr glm::vec3 dark{0.0f, 0.0f, 0.0f};

constexpr glm::vec3 light_position{3.5f, 3.0f, 2.5f};

bool flash_light_on{false};      // 聚光灯开关
bool flash_light_is_set{false};  // 防止闪烁

Camera camera{};

void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }

void mouse_callback(GLFWwindow* window, double xpos, double ypos) { camera.ChangeDirection(xpos, ypos); }

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { camera.ChangeFov(yoffset); }

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
  // Move
  static float last_frame_time{0.0f};                            // 上一帧生成的时间
  float current_frame_time{static_cast<float>(glfwGetTime())};   // 当前帧生成的时间
  const float delta_time{current_frame_time - last_frame_time};  // 当前帧与上一帧的时间差
  last_frame_time = current_frame_time;

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    camera.Move(Camera::MoveDirection::Forward, delta_time);
  }
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    camera.Move(Camera::MoveDirection::Back, delta_time);
  }
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    camera.Move(Camera::MoveDirection::Left, delta_time);
  }
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    camera.Move(Camera::MoveDirection::Right, delta_time);
  }
  // if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
  //   camera.Roll(true, delta_time);
  // }
  // if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
  //   camera.Roll(false, delta_time);
  // }
  if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
    camera.ResetPosition();
    glfwSetCursorPos(window, default_mouse_pos_x, default_mouse_pos_y);
  }
  if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
    if (!flash_light_is_set) {
      flash_light_on = !flash_light_on;
      flash_light_is_set = true;
    }
  }
  if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE) {
    flash_light_is_set = false;
  }
}

}  // namespace

OpenGlWindow::OpenGlWindow(int32_t width, int32_t height, const std::string& title) {
  if (GLFW_FALSE == glfwInit()) {
    std::cout << "Failed to initialize GLFW." << std::endl;
    return;
  }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  window_ = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
  if (nullptr == window_) {
    std::cout << "Failed to create GLFW window." << std::endl;
    return;
  }
  glfwMakeContextCurrent(window_);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD." << std::endl;
    return;
  }
  glViewport(0, 0, width, height);
  glfwSetFramebufferSizeCallback(window_, framebuffer_size_callback);
  glfwSetCursorPosCallback(window_, mouse_callback);
  glfwSetScrollCallback(window_, scroll_callback);
  init_state_ = true;
}

OpenGlWindow::~OpenGlWindow() {
  glfwTerminate();
  std::cout << "GLFW terminated." << std::endl;
}

void OpenGlWindow::Run() {
  if (!init_state_) {
    std::cout << "Window init failed." << std::endl;
    return;
  }
  // ShaderLoader<ShaderType::Vertex> vshader{"../shader/vertex.glsl"};
  // ShaderLoader<ShaderType::Fragment> mfshader{"../shader/model_fragment.glsl"};
  // ShaderLoader<ShaderType::Fragment> lfshader{"../shader/light_fragment.glsl"};

  // ShaderProgramHolder model_program{};
  // model_program.AddShader(vshader).AddShader(mfshader);
  // ShaderProgramHolder light_program{};
  // light_program.AddShader(vshader).AddShader(lfshader);

  ShaderLoader<ShaderType::Vertex> sky_vshader{"../shader/sky_vertex.glsl"};
  ShaderLoader<ShaderType::Fragment> sky_fshader{"../shader/sky_fragment.glsl"};
  ShaderLoader<ShaderType::Vertex> container_vshader{"../shader/container_vertex.glsl"};
  ShaderLoader<ShaderType::Fragment> container_fshader{"../shader/container_fragment.glsl"};
  ShaderProgramHolder sky_program{};
  sky_program.AddShader(sky_vshader).AddShader(sky_fshader);
  ShaderProgramHolder container_program{};
  container_program.AddShader(container_vshader).AddShader(container_fshader);

  // stbi_set_flip_vertically_on_load(true);

  // set up vertex data (and buffer(s)) and configure vertex attributes
  // ------------------------------------------------------------------
  // clang-format off
  float vertices[]{
  // top
  -1.0f,  1.0f,  1.0f,  0.0f, 0.0f,
   1.0f,  1.0f,  1.0f,  1.0f, 0.0f,
   1.0f,  1.0f, -1.0f,  1.0f, 1.0f,
  -1.0f,  1.0f, -1.0f,  0.0f, 1.0f,
  // bottom
  -1.0f, -1.0f,  1.0f,  1.0f, 0.0f,
   1.0f, -1.0f,  1.0f,  0.0f, 0.0f,
   1.0f, -1.0f, -1.0f,  0.0f, 1.0f,
  -1.0f, -1.0f, -1.0f,  1.0f, 1.0f,
  // right
   1.0f, -1.0f,  1.0f,  0.0f, 0.0f,
   1.0f, -1.0f, -1.0f,  1.0f, 0.0f,
   1.0f,  1.0f, -1.0f,  1.0f, 1.0f,
   1.0f,  1.0f,  1.0f,  0.0f, 1.0f,
  // left
  -1.0f, -1.0f,  1.0f,  1.0f, 0.0f,
  -1.0f, -1.0f, -1.0f,  0.0f, 0.0f,
  -1.0f,  1.0f, -1.0f,  0.0f, 1.0f,
  -1.0f,  1.0f,  1.0f,  1.0f, 1.0f,
  // front
  -1.0f, -1.0f,  1.0f,  0.0f, 0.0f,
   1.0f, -1.0f,  1.0f,  1.0f, 0.0f,
   1.0f,  1.0f,  1.0f,  1.0f, 1.0f,
  -1.0f,  1.0f,  1.0f,  0.0f, 1.0f,
  // back
  -1.0f, -1.0f, -1.0f,  1.0f, 0.0f,
   1.0f, -1.0f, -1.0f,  0.0f, 0.0f,
   1.0f,  1.0f, -1.0f,  0.0f, 1.0f,
  -1.0f,  1.0f, -1.0f,  1.0f, 1.0f
  };

  uint32_t indices[]{
    0, 1, 2, 2, 3, 0,       // top
    4, 6, 5, 4, 7, 6,       // bottom
    8, 9, 10, 10, 11, 8,    // right
    12, 14, 13, 12, 15, 14, // left
    16, 17, 18, 18, 19, 16, // front
    20, 22, 21, 20, 23, 22  // back
  };
  // clang-format on

  // 导入模型
  // Model bag{"../model/backpack/backpack.obj"};

  // 导入天空盒纹理到一个立方体贴图
  // 先创建立方体贴图
  uint32_t sky_texture{};
  glGenTextures(1, &sky_texture);
  glBindTexture(GL_TEXTURE_CUBE_MAP, sky_texture);
  // 导入六个面的贴图
  auto LoadTexturesOfCube = [](GLenum face, const char* texture_path) {
    int32_t tex_width{};
    int32_t tex_height{};
    int32_t tex_color_channels{};
    uint8_t* data{stbi_load(texture_path, &tex_width, &tex_height, &tex_color_channels, 0)};
    if (nullptr != data) {
      glTexImage2D(face, 0, GL_RGB, tex_width, tex_height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
      stbi_image_free(data);
      std::cout << "Load texture[" << texture_path << "] OK." << std::endl;
    } else {
      std::cout << "Load texture[" << texture_path << "] failed." << std::endl;
    }
  };
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_POSITIVE_X, "../texture/skybox/right.jpg");
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, "../texture/skybox/left.jpg");
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, "../texture/skybox/top.jpg");
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, "../texture/skybox/bottom.jpg");
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, "../texture/skybox/front.jpg");
  LoadTexturesOfCube(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, "../texture/skybox/back.jpg");

  // 导入箱子纹理到一个2D贴图
  uint32_t container_texture{};
  glGenTextures(1, &container_texture);
  glBindTexture(GL_TEXTURE_2D, container_texture);
  int32_t width{};
  int32_t height{};
  int32_t color_channels{};
  uint8_t* data{stbi_load("../texture/container.jpg", &width, &height, &color_channels, 0)};
  if (nullptr != data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    std::cout << "Load texture[../texture/container.jpg] OK." << std::endl;
  } else {
    std::cout << "Load texture[../texture/container.jpg] failed." << std::endl;
  }

  // 天空盒/箱子的VAO
  uint32_t cube_vao, cube_vbo, cube_ebo;
  glGenVertexArrays(1, &cube_vao);
  glGenBuffers(1, &cube_vbo);
  glGenBuffers(1, &cube_ebo);
  glBindVertexArray(cube_vao);
  glBindBuffer(GL_ARRAY_BUFFER, cube_vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cube_ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glBindVertexArray(0);

  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glEnable(GL_DEPTH_TEST);
  // 深度测试函数改为相等也通过，天空盒的深度会和远平面相同(1.0)
  glDepthFunc(GL_LEQUAL);
  glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  /*
  {  // 初始化 uniform (常量)
    ShaderProgramHolder::UniformControl uniform_ctrl{model_program.Active()};
    // 定向光
    uniform_ctrl.SetUniform("directional_light.direction", -0.2f, -1.0f, -0.3f);  // 方向
    uniform_ctrl.SetUniform("directional_light.ambient", 0.25f, 0.25f, 0.25f);    // 环境光
    uniform_ctrl.SetUniform("directional_light.diffuse", 0.3f, 0.3f, 0.3f);       // 漫反射
    uniform_ctrl.SetUniform("directional_light.specular", 0.5f, 0.5f, 0.5f);      // 镜面反射
    // 点光源
    uniform_ctrl.SetUniform("point_light.position", light_position);      // 位置
    uniform_ctrl.SetUniform("point_light.ambient", 0.05f, 0.05f, 0.05f);  // 环境光
    uniform_ctrl.SetUniform("point_light.diffuse", white * 0.7f);         // 漫反射
    uniform_ctrl.SetUniform("point_light.specular", white);               // 镜面反射
    uniform_ctrl.SetUniform("point_light.constant", 1.0f);                // 衰减系数1
    uniform_ctrl.SetUniform("point_light.linear", 0.09f);                 // 衰减系数2
    uniform_ctrl.SetUniform("point_light.quadratic", 0.032f);             // 衰减系数3
    // 聚光
    uniform_ctrl.SetUniform("flash_light.cos_inner_cutoff", glm::cos(glm::radians(10.5f)));  // 内切光角余弦值
    uniform_ctrl.SetUniform("flash_light.cos_outer_cutoff", glm::cos(glm::radians(13.5f)));  // 外切光角余弦值
    uniform_ctrl.SetUniform("flash_light.constant", 1.0f);                                   // 衰减系数1
    uniform_ctrl.SetUniform("flash_light.linear", 0.045f);                                   // 衰减系数2
    uniform_ctrl.SetUniform("flash_light.quadratic", 0.0075f);                               // 衰减系数3
    // 材质
    uniform_ctrl.SetUniform("material.shininess", 64.0f);  // 反光度
  }
  */

  while (!glfwWindowShouldClose(window_)) {
    constexpr glm::vec3 background_color{dark};
    glClearColor(background_color.x, background_color.y, background_color.z, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // keyboard input
    processInput(window_);

    // 投影矩阵
    glm::mat4 projection{1.0f};
    projection =
        glm::perspective(glm::radians(camera.Fov()), static_cast<float>(windows_width / windows_height), 0.1f, 100.0f);

    /*
    const glm::vec3 camera_position{camera.Position()};
    const glm::vec3 camera_front{camera.Front()};
    {  // 绘制模型
      ShaderProgramHolder::UniformControl uniform_ctrl{model_program.Active()};
      // 摄像机位置
      uniform_ctrl.SetUniform("camera_coord", camera_position.x, camera_position.y, camera_position.z);
      // 聚光
      uniform_ctrl.SetUniform("flash_light.on", flash_light_on);
      uniform_ctrl.SetUniform("flash_light.position", camera_position.x, camera_position.y, camera_position.z);
      uniform_ctrl.SetUniform("flash_light.direction", camera_front.x, camera_front.y, camera_front.z);

      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));
      glm::mat4 model{1.0f};  // 模型矩阵
      // model = glm::scale(model, glm::vec3(0.8f));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      bag.Draw(uniform_ctrl);
    }
    // const float current_time{static_cast<float>(glfwGetTime())};
    // constexpr float radius{1.5f};
    // glm::vec3 light_position{glm::cos(current_time) * radius, 1.0f, glm::sin(current_time) * radius};
    // const glm::vec3 light_color{glm::abs(glm::sin(current_time * 2.0f)), glm::abs(glm::sin(current_time * 0.7f)),
    //                             glm::abs(glm::sin(current_time * 1.3f))};
    // const glm::vec3 ambient_color{light_color * glm::vec3{0.1f}};
    // const glm::vec3 diffuse_color{light_color * glm::vec3{0.5f}};

    {  // 绘制光源
      glBindVertexArray(light_vao);

      ShaderProgramHolder::UniformControl uniform_ctrl{light_program.Active()};
      uniform_ctrl.SetUniform("light_color", white);

      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));

      glm::mat4 model{1.0f};  // 模型矩阵
      model = glm::translate(model, light_position);
      model = glm::scale(model, glm::vec3(0.2f));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

      glBindVertexArray(0);
    }
    */

    glBindVertexArray(cube_vao);
    {
      ShaderProgramHolder::UniformControl uniform_ctrl{container_program.Active()};
      glBindTexture(GL_TEXTURE_2D, container_texture);
      glm::mat4 view{camera.LookAt()};
      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(view));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));
      glm::mat4 model{1.0f};
      // 箱子在天空盒内，初始缩小到模型大小的一半
      model = glm::scale(model, glm::vec3{0.5f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }
    {
      ShaderProgramHolder::UniformControl uniform_ctrl{sky_program.Active()};
      glBindTexture(GL_TEXTURE_CUBE_MAP, sky_texture);
      // 去掉view的平移分量，使摄像机永远在天空盒中央
      glm::mat4 view{glm::mat3{camera.LookAt()}};
      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(view));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));
      // 简单场景下天空盒无需缩放
      glm::mat4 model{1.0f};
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }
    glBindVertexArray(0);

    glfwPollEvents();
    glfwSwapBuffers(window_);
  }
  // optional: de-allocate all resources once they've outlived their purpose:
  // ------------------------------------------------------------------------
  glDeleteVertexArrays(1, &cube_vao);
  glDeleteBuffers(1, &cube_vbo);
  glDeleteBuffers(1, &cube_ebo);
}