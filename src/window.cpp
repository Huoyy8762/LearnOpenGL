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
    
    glm::vec3 cube_positions[]{
      glm::vec3( 0.0f,  0.0f,  0.0f), 
      glm::vec3( 2.0f,  5.0f, -15.0f), 
      glm::vec3(-1.5f, -2.2f, -2.5f),  
      glm::vec3(-3.8f, -2.0f, -12.3f),  
      glm::vec3( 2.4f, -0.4f, -3.5f),  
      glm::vec3(-1.7f,  3.0f, -7.5f),  
      glm::vec3( 1.3f, -2.0f, -2.5f),  
      glm::vec3( 1.5f,  2.0f, -2.5f), 
      glm::vec3( 1.5f,  0.2f, -1.5f), 
      glm::vec3(-1.3f,  1.0f, -1.5f)  
    };
    // clang-format on

    uint32_t VBO, EBO1, VAO1;
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO1);
    glGenVertexArrays(1, &VAO1);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure
    // vertex attributes(s).
    glBindVertexArray(VAO1);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex
    // attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    TextureLoader& tex_loader{TextureLoader::GlobalTextureLoader()};
    TextureControler ctrl_container{tex_loader.Create2DTexture("container", "../texture/container.jpg")};
    // ctrl_container.SetWrapSolution(GL_CLAMP_TO_EDGE,GL_CLAMP_TO_EDGE);
    // ctrl_container.SetFilterSolution(GL_LINEAR,GL_LINEAR);
    TextureControler ctrl_awesome{tex_loader.Create2DTexture("awesomeface", "../texture/awesomeface.png")};
    // ctrl_awesome.SetWrapSolution(GL_REPEAT,GL_REPEAT);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but
    // this rarely happens. Modifying other VAOs requires a call to glBindVertexArray anyways so we
    // generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0);

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (!glfwWindowShouldClose(window_)) {
      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      // keyboard input
      processInput(window_);

      glBindVertexArray(VAO1);  // seeing as we only have a single VAO there's no need to bind it
                                // every time, but we'll do so to keep things a bit more organized

      //----------Transform-------------------
      // 投影矩阵
      glm::mat4 projection{1.0f};
      projection = glm::perspective(glm::radians(camera.Fov()), static_cast<float>(windows_width / windows_height),
                                    0.1f, 100.0f);

      const ShaderProgramHolder::UniformControl& uniform_ctrl{program.Active()};
      uniform_ctrl.SetUniform("texture1", 0);
      uniform_ctrl.SetUniform("texture2", 1);

      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));

      for (uint32_t index{0U}; index < 10; ++index) {
        glm::mat4 model{1.0f};  // 模型矩阵
        model = glm::translate(model, cube_positions[index]);
        model = glm::rotate(model, glm::radians(rotate_rate), glm::vec3(1.0f, 1.0f, 1.0f));
        glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 48, GL_UNSIGNED_INT, 0);
      }
      glBindVertexArray(0);

      glfwPollEvents();
      glfwSwapBuffers(window_);
    }
    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO1);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO1);
  }
}