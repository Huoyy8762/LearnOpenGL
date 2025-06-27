#include "window.h"

#include <cstdint>
#include <iostream>
#include <string>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "shader_loader.h"
#include "texture_loader.h"

namespace {

void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }

void processInput(GLFWwindow* window, float& rate) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    if (rate < 1.0) {
      rate += 0.001;
    }
  }
  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (0.0 < rate) {
      rate -= 0.001;
    }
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
    float vertices[] = {
    //---- 位置 ----       ---- 颜色 ----     - 纹理坐标 -
     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // 右上
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // 右下
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // 左下
    -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // 左上      
    };
    // clang-format on

    uint32_t indices[] = {0, 1, 3, 3, 1, 2};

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

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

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

    while (!glfwWindowShouldClose(window_)) {
      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);
      // keyboard input
      static float rate{0.5f};
      processInput(window_, rate);

      glBindVertexArray(VAO1);  // seeing as we only have a single VAO there's no need to bind it
                                // every time, but we'll do so to keep things a bit more organized
      glm::mat4 trans{1.0f};
      trans = glm::translate(trans, glm::vec3{0.5f, -0.5f, 0.0f});
      trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3{0.0f, 0.0f, 1.0f});
      const ShaderProgramHolder::UniformControl& uniform_ctrl{program.Active()};
      uniform_ctrl.SetUniform("texture1", 0);
      uniform_ctrl.SetUniform("texture2", 1);
      const int32_t uniform_transform_location{uniform_ctrl.GetUniform("transform")};
      if (-1 == uniform_transform_location) {
        std::cout << "No such uniform[transform]." << std::endl;
      } else {
        glUniformMatrix4fv(uniform_transform_location, 1, GL_FALSE, glm::value_ptr(trans));
      }
      uniform_ctrl.SetUniform("rate", rate);
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
      
      trans = glm::mat4{1.0f};
      trans = glm::translate(trans, glm::vec3{-0.5f, 0.5f, 0.0f});
      trans = glm::scale(trans,glm::vec3{glm::abs<float>(glm::sin(glfwGetTime()))});
      if (-1 == uniform_transform_location) {
        std::cout << "No such uniform[transform]." << std::endl;
      } else {
        glUniformMatrix4fv(uniform_transform_location, 1, GL_FALSE, glm::value_ptr(trans));
      }
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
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