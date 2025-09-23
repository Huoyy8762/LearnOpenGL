#include "window.h"

#include <cstdint>
#include <iostream>
#include <string>

#include "camera.h"
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "shader_loader.h"
#include "texture_loader.h"

namespace {

float rotate_rate{0.0f};  // 模型转动角度

Camera camera{};

void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }

void mouse_callback(GLFWwindow* window, double xpos, double ypos) { camera.ChangeDirection(xpos, ypos); }

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { camera.ChangeFov(yoffset); }

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    if (rotate_rate < 360.0f) {
      rotate_rate += 0.05f;
    }
  }
  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (0.0f < rotate_rate) {
      rotate_rate -= 0.05f;
    }
  }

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
  if (init_state_) {
    ShaderLoader<ShaderType::Vertex> vshader{"../shader/vertex.glsl"};
    ShaderLoader<ShaderType::Fragment> fshader{"../shader/fragment.glsl"};
    ShaderLoader<ShaderType::Fragment> fshader_pure_clour{"../shader/fragment_pure_color.glsl"};

    ShaderProgramHolder program{};
    program.AddShader(vshader).AddShader(fshader);
    ShaderProgramHolder outline_shader{};
    outline_shader.AddShader(vshader).AddShader(fshader_pure_clour);

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    // clang-format off
    // float vertices[] = {
    // //---- 位置 ----       ---- 颜色 ----     - 纹理坐标 -
    //  0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // 右上
    //  0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // 右下
    // -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // 左下
    // -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // 左上      
    // };
    float vertices[]{
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    };

    uint32_t indices[]{
      0, 1, 2, 2, 3, 0,       // back
      4, 5, 6, 6, 7, 4,       // front
      8, 9, 10, 10, 11, 8,    // left
      12, 13, 14, 14, 15, 12, // right
      16, 17, 18, 18, 19, 16, // bottom
      20, 21, 22, 22, 23, 20, // top
    };
    
    float plane_vertices[]{
    // positions          // texture Coords (note we set these higher than 1 (together with GL_REPEAT as texture wrapping mode). this will cause the floor texture to repeat)
     5.0f, -0.5f,  5.0f,  1.0f, 0.0f,
    -5.0f, -0.5f,  5.0f,  0.0f, 0.0f,
    -5.0f, -0.5f, -5.0f,  0.0f, 1.0f,

     5.0f, -0.5f,  5.0f,  1.0f, 0.0f,
    -5.0f, -0.5f, -5.0f,  0.0f, 1.0f,
     5.0f, -0.5f, -5.0f,  1.0f, 1.0f								
    };
    // clang-format on

    uint32_t cube_vbo, cube_ebo, cube_vao;
    glGenBuffers(1, &cube_vbo);
    glGenBuffers(1, &cube_ebo);
    glGenVertexArrays(1, &cube_vao);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure
    // vertex attributes(s).
    glBindVertexArray(cube_vao);

    glBindBuffer(GL_ARRAY_BUFFER, cube_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cube_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // note that this is allowed, the call to glVertexAttribPointer registered cube_vbo as the vertex
    // attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but
    // this rarely happens. Modifying other VAOs requires a call to glBindVertexArray anyways so we
    // generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0);

    unsigned int plane_vao, plane_vbo;
    glGenVertexArrays(1, &plane_vao);
    glGenBuffers(1, &plane_vbo);
    glBindVertexArray(plane_vao);
    glBindBuffer(GL_ARRAY_BUFFER, plane_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(plane_vertices), plane_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    TextureLoader& tex_loader{TextureLoader::GlobalTextureLoader()};
    TextureControler ctrl_marble{tex_loader.Create2DTexture("marble", "../texture/marble.jpg")};
    TextureControler ctrl_metal{tex_loader.Create2DTexture("metal", "../texture/metal.png")};

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glEnable(GL_STENCIL_TEST);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    auto DrawCube = [cube_vao, &ctrl_marble](const glm::vec3& cube_position,
                                             const ShaderProgramHolder::UniformControl& un_ctrl) -> void {
      glBindVertexArray(cube_vao);
      ctrl_marble.Active();
      un_ctrl.SetUniform("texture", static_cast<int32_t>(ctrl_marble.belong_channel_));
      glm::mat4 model{1.0f};  // 模型矩阵
      model = glm::translate(model, cube_position);
      glUniformMatrix4fv(un_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      glBindVertexArray(0);
    };

    auto DrawFloor = [plane_vao, &ctrl_metal](const ShaderProgramHolder::UniformControl& un_ctrl) -> void {
      glBindVertexArray(plane_vao);
      ctrl_metal.Active();
      un_ctrl.SetUniform("texture", static_cast<int32_t>(ctrl_metal.belong_channel_));
      glUniformMatrix4fv(un_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4{1.0f}));
      glDrawArrays(GL_TRIANGLES, 0, 6);
      glBindVertexArray(0);
    };

    auto DrawCubeOutLine = [cube_vao](const glm::vec3& cube_position,
                                      const ShaderProgramHolder::UniformControl& un_ctrl) -> void {
      glBindVertexArray(cube_vao);
      glm::mat4 model{1.0f};  // 模型矩阵
      model = glm::translate(model, cube_position);
      model = glm::scale(model, glm::vec3{1.1f});
      glUniformMatrix4fv(un_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      glBindVertexArray(0);
    };

    while (!glfwWindowShouldClose(window_)) {
      glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
      // keyboard input
      processInput(window_);

      //----------Transform-------------------
      // 投影矩阵
      glm::mat4 projection{1.0f};
      projection = glm::perspective(glm::radians(camera.Fov()), static_cast<float>(windows_width / windows_height),
                                    0.1f, 100.0f);
      const ShaderProgramHolder::UniformControl& uniform_ctrl{program.Active()};
      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));
      const ShaderProgramHolder::UniformControl& outline_ctrl{outline_shader.Active()};
      glUniformMatrix4fv(outline_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(outline_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));

      constexpr glm::vec3 cube1_pos{-1.0f, 0.1f, -1.0f};
      constexpr glm::vec3 cube2_pos{2.0f, 0.1f, 0.0f};

      // 绘制第一个方块
      program.Active();
      // 绘制方块实体时永远通过模板测试
      // 因为设定了glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE); 深度测试(通过)将使得方块实体的片段模板值REPLACE为ref(1)
      glStencilFunc(GL_ALWAYS, 1, 0xFF);
      // 启用模板缓冲写入
      glStencilMask(0xFF);
      DrawCube(cube1_pos, uniform_ctrl);
      glStencilMask(0x00);
      // 绘制第一个方块的轮廓
      outline_shader.Active();
      // 绘制片段模板值不为1的部分
      glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
      DrawCubeOutLine(cube1_pos, outline_ctrl);

      // 绘制下一个方块前清除模板缓冲, 教程没说但实际这里要启用模板缓冲写入才能清除成功
      glStencilMask(0xFF);
      glClear(GL_STENCIL_BUFFER_BIT);

      // 绘制第二个方块
      program.Active();
      glStencilFunc(GL_ALWAYS, 1, 0xFF);
      glStencilMask(0xFF);
      DrawCube(cube2_pos, uniform_ctrl);
      glStencilMask(0x00);
      outline_shader.Active();
      glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
      DrawCubeOutLine(cube2_pos, outline_ctrl);

      // 绘制地板前清除模板缓冲，或者可以不清除模板缓冲，
      // 设定glStencilFunc(GL_ALWAYS, 1, 0xFF); 绘制地板时模板缓冲永远通过
      // 这样就必须在最后glStencilMask(0xFF); 保持保持模板缓冲写入是启用状态
      glStencilMask(0xFF);
      glClear(GL_STENCIL_BUFFER_BIT);
      // 绘制地板
      program.Active();
      glStencilFunc(GL_ALWAYS, 1, 0xFF);
      DrawFloor(uniform_ctrl);

      // 最后保持模板缓冲写入是启用状态
      // glStencilMask(0xFF);

      glfwPollEvents();
      glfwSwapBuffers(window_);
    }
    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &cube_vao);
    glDeleteBuffers(1, &cube_vbo);
    glDeleteBuffers(1, &cube_ebo);
    glDeleteVertexArrays(1, &plane_vao);
    glDeleteBuffers(1, &plane_vbo);
  }
}