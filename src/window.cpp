#include "window.h"

#include <cstdint>
#include <iostream>
#include <map>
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

    ShaderProgramHolder program{};
    program.AddShader(vshader).AddShader(fshader);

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
    // top
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    // bottom
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
    // right
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    // left
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    // front
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    // back
    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f
    };

    uint32_t indices[]{
      0, 1, 2, 2, 3, 0,       // top
      4, 6, 5, 4, 7, 6,       // bottom
      8, 9, 10, 10, 11, 8,    // right
      12, 14, 13, 12, 15, 14, // left
      16, 17, 18, 18, 19, 16, // front
      20, 22, 21, 20, 23, 22  // back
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

    float transparent_vertices[]{
    // positions         // texture coords
    0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
    0.0f, -0.5f,  0.0f,  0.0f,  0.0f,
    1.0f, -0.5f,  0.0f,  1.0f,  0.0f,

    0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
    1.0f, -0.5f,  0.0f,  1.0f,  0.0f,
    1.0f,  0.5f,  0.0f,  1.0f,  1.0f
    };
    
    glm::vec3 vegetation[]{
      glm::vec3(-1.5f, 0.0f, -0.48f),
      glm::vec3(1.5f, 0.0f, 0.51f),
      glm::vec3(0.0f, 0.0f, 0.7f),
      glm::vec3(-0.3f, 0.0f, -2.3f),
      glm::vec3(0.5f, 0.0f, -0.6f)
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

    unsigned int transparent_vao, transparent_vbo;
    glGenVertexArrays(1, &transparent_vao);
    glGenBuffers(1, &transparent_vbo);
    glBindVertexArray(transparent_vao);
    glBindBuffer(GL_ARRAY_BUFFER, transparent_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(transparent_vertices), transparent_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    TextureLoader& tex_loader{TextureLoader::GlobalTextureLoader()};
    TextureControler ctrl_marble{tex_loader.Create2DTexture("marble", "../texture/marble.jpg")};
    TextureControler ctrl_metal{tex_loader.Create2DTexture("metal", "../texture/metal.png")};
    TextureControler ctrl_grass{tex_loader.Create2DTexture("grass", "../texture/grass.png")};
    TextureControler ctrl_window{tex_loader.Create2DTexture("window", "../texture/blending_transparent_window.png")};

    const ShaderProgramHolder::UniformControl& uniform_ctrl{program.Active()};

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_CULL_FACE);
    // 逆时针为正向三角形
    glFrontFace(GL_CCW);
    // 剔除背面
    glCullFace(GL_BACK);
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (!glfwWindowShouldClose(window_)) {
      glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      // keyboard input
      processInput(window_);

      //----------Transform-------------------
      // 投影矩阵
      glm::mat4 projection{1.0f};
      projection = glm::perspective(glm::radians(camera.Fov()), static_cast<float>(windows_width / windows_height),
                                    0.1f, 100.0f);

      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));

      // cubes
      glBindVertexArray(cube_vao);
      ctrl_marble.Active();
      uniform_ctrl.SetUniform("texture", static_cast<int32_t>(ctrl_marble.belong_channel_));
      glm::mat4 model{1.0f};  // 模型矩阵
      model = glm::translate(model, glm::vec3{-1.0f, 0.0f, -1.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      model = {1.0f};
      model = glm::translate(model, glm::vec3{2.0f, 0.0f, 0.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      glBindVertexArray(0);
      // // floor
      // glBindVertexArray(plane_vao);
      // ctrl_metal.Active();
      // uniform_ctrl.SetUniform("texture", static_cast<int32_t>(ctrl_metal.belong_channel_));
      // glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4{1.0f}));
      // glDrawArrays(GL_TRIANGLES, 0, 6);
      // glBindVertexArray(0);

      // // windows
      // glBindVertexArray(transparent_vao);
      // ctrl_window.Active();
      // uniform_ctrl.SetUniform("texture", static_cast<int32_t>(ctrl_window.belong_channel_));
      // // 对距离摄像机不同的窗户由远倒近绘制
      // std::map<float, uint16_t> windows_distance_order{};
      // for (uint16_t index{0U}; index < (sizeof(vegetation) / sizeof(glm::vec3)); ++index) {
      //   windows_distance_order.insert(std::make_pair(glm::length(camera.Position() - vegetation[index]), index));
      // }
      // for (auto iter{windows_distance_order.rbegin()}; iter != windows_distance_order.rend(); ++iter) {
      //   glm::mat4 model{1.0f};
      //   model = glm::translate(model, vegetation[iter->second]);
      //   glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      //   glDrawArrays(GL_TRIANGLES, 0, 6);
      // }
      // glBindVertexArray(0);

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
    glDeleteVertexArrays(1, &transparent_vao);
    glDeleteBuffers(1, &transparent_vbo);
  }
}