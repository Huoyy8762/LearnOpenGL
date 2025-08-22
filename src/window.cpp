#include "window.h"

#include <cstdint>
#include <cstdio>  // sprintf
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
  ShaderLoader<ShaderType::Vertex> vshader{"../shader/vertex.glsl"};
  ShaderLoader<ShaderType::Fragment> mfshader{"../shader/model_fragment.glsl"};
  ShaderLoader<ShaderType::Fragment> lfshader{"../shader/light_fragment.glsl"};

  ShaderProgramHolder model_program{};
  model_program.AddShader(vshader).AddShader(mfshader);
  ShaderProgramHolder light_program{};
  light_program.AddShader(vshader).AddShader(lfshader);

  stbi_set_flip_vertically_on_load(true);

  // set up vertex data (and buffer(s)) and configure vertex attributes
  // ------------------------------------------------------------------
  // clang-format off
  float vertices[]{
  // ---- 位置 ----
  -0.5f, -0.5f, -0.5f,
   0.5f, -0.5f, -0.5f,
   0.5f,  0.5f, -0.5f,
  -0.5f,  0.5f, -0.5f,

  -0.5f, -0.5f,  0.5f,
   0.5f, -0.5f,  0.5f,
   0.5f,  0.5f,  0.5f,
  -0.5f,  0.5f,  0.5f,

  -0.5f, -0.5f,  0.5f,
  -0.5f,  0.5f,  0.5f,
  -0.5f,  0.5f, -0.5f,
  -0.5f, -0.5f, -0.5f,

   0.5f, -0.5f,  0.5f,
   0.5f,  0.5f,  0.5f,
   0.5f,  0.5f, -0.5f,
   0.5f, -0.5f, -0.5f,

  -0.5f, -0.5f,  0.5f,
   0.5f, -0.5f,  0.5f,
   0.5f, -0.5f, -0.5f,
  -0.5f, -0.5f, -0.5f,

  -0.5f,  0.5f,  0.5f,
   0.5f,  0.5f,  0.5f,
   0.5f,  0.5f, -0.5f,
  -0.5f,  0.5f, -0.5f,
  };

  uint32_t indices[]{
    0, 1, 2, 2, 3, 0,       // back
    4, 5, 6, 6, 7, 4,       // front
    8, 9, 10, 10, 11, 8,    // left
    12, 13, 14, 14, 15, 12, // right
    16, 17, 18, 18, 19, 16, // bottom
    20, 21, 22, 22, 23, 20, // top
  };
  // clang-format on

  // 导入模型
  Model bag{"../model/backpack/backpack.obj"};

  // 光源的VAO
  uint32_t light_vao, light_vbo, light_ebo;
  glGenVertexArrays(1, &light_vao);
  glGenBuffers(1, &light_vbo);
  glGenBuffers(1, &light_ebo);
  glBindVertexArray(light_vao);

  glBindBuffer(GL_ARRAY_BUFFER, light_vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, light_ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);

  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glEnable(GL_DEPTH_TEST);
  glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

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

    glfwPollEvents();
    glfwSwapBuffers(window_);
  }
  // optional: de-allocate all resources once they've outlived their purpose:
  // ------------------------------------------------------------------------
  glDeleteVertexArrays(1, &light_vao);
  glDeleteBuffers(1, &light_vbo);
  glDeleteBuffers(1, &light_ebo);
}