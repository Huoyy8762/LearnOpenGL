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
  if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
    static bool line_mode{false};
    static float last_change{0.0f};
    if ((current_frame_time - last_change) > 0.3f) {
      if (line_mode) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        line_mode = false;
      } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        line_mode = true;
      }
      last_change = current_frame_time;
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
    ShaderLoader<ShaderType::Vertex> vshader_framebuffer{"../shader/vertex_for_framebuffer.glsl"};
    ShaderLoader<ShaderType::Fragment> fshader{"../shader/fragment.glsl"};
    ShaderLoader<ShaderType::Fragment> fshader_framebuffer{"../shader/fragment_for_framebuffer.glsl"};

    ShaderProgramHolder program1{};
    program1.AddShader(vshader).AddShader(fshader);
    ShaderProgramHolder program2{};
    program2.AddShader(vshader_framebuffer).AddShader(fshader_framebuffer);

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

    float quad_vertices[]{
    // positions  // texture coords
    -0.4f,  1.0f,  0.0f,  1.0f,
    -0.4f,  0.4f,  0.0f,  0.0f,
     0.4f,  0.4f,  1.0f,  0.0f,

    -0.4f,  1.0f,  0.0f,  1.0f,
     0.4f,  0.4f,  1.0f,  0.0f,
     0.4f,  1.0f,  1.0f,  1.0f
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

    uint32_t plane_vao, plane_vbo;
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

    uint32_t quad_vao, quad_vbo;
    glGenVertexArrays(1, &quad_vao);
    glGenBuffers(1, &quad_vbo);
    glBindVertexArray(quad_vao);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    uint32_t fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    // 生成纹理
    // 颜色附件纹理将被分配到纹理单元3
    constexpr int32_t tex_color_buffer_channel{3};
    // 纹理可读可写，所有的渲染指令将会写入到这个纹理中
    uint32_t tex_color_buffer;
    glGenTextures(1, &tex_color_buffer);
    glBindTexture(GL_TEXTURE_2D, tex_color_buffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windows_width, windows_height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    // 注意，核在对屏幕纹理的边缘进行采样的时候，由于还会对中心像素周围的8个像素进行采样，其实会取到纹理之外的像素。
    // 由于环绕方式默认是GL_REPEAT，所以在没有设置的情况下取到的是屏幕另一边的像素，而另一边的像素本不应该对中心像素产生影响，
    // 这就可能会在屏幕边缘产生很奇怪的条纹。为了消除这一问题，我们可以将屏幕纹理的环绕方式都设置为GL_CLAMP_TO_EDGE。
    // 这样子在取到纹理外的像素时，就能够重复边缘的像素来更精确地估计最终的值了。
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    // 将它附加到当前绑定的帧缓冲对象
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex_color_buffer, 0);
    // 深度和模板缓冲也可以写入到纹理中，但用渲染缓冲对象(Renderbuffer Object)更好
    // 创建一个渲染缓冲对象
    // 渲染缓冲对象只写，为深度测试和模板测试创建
    uint32_t rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, windows_width, windows_height);
    // 将rbo附加到当前绑定的帧缓冲对象
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
      std::cout << "Framebuffer is not complete!" << std::endl;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    TextureLoader& tex_loader{TextureLoader::GlobalTextureLoader()};
    TextureControler ctrl_container{tex_loader.Create2DTexture("container", "../texture/container.jpg")};
    TextureControler ctrl_metal{tex_loader.Create2DTexture("metal", "../texture/metal.png")};

    const ShaderProgramHolder::UniformControl& uniform_ctrl{program1.Active()};
    const ShaderProgramHolder::UniformControl& uniform_ctrl2{program2.Active()};
    // 通过uniform告诉着色器使用3号纹理单元
    uniform_ctrl2.SetUniform("texture_channel", tex_color_buffer_channel);

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (!glfwWindowShouldClose(window_)) {
      // keyboard input
      processInput(window_);

      // render
      // -----------------------------------------------------
      // 先绘制后视镜(离屏渲染)
      // bind to framebuffer and draw scene as we normally would to color texture
      glBindFramebuffer(GL_FRAMEBUFFER, fbo);
      glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      glEnable(GL_DEPTH_TEST);  // enable depth testing (is disabled for rendering screen-space quad)

      // 投影矩阵
      glm::mat4 projection{1.0f};
      projection = glm::perspective(glm::radians(camera.Fov()), static_cast<float>(windows_width / windows_height),
                                    0.1f, 100.0f);

      program1.Active();
      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.ReversedLookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));

      // cubes
      glBindVertexArray(cube_vao);
      ctrl_container.Active();
      uniform_ctrl.SetUniform("texture_channel", static_cast<int32_t>(ctrl_container.belong_channel_));
      glm::mat4 model{1.0f};  // 模型矩阵
      model = glm::translate(model, glm::vec3{-1.0f, 0.0f, -1.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      model = {1.0f};
      model = glm::translate(model, glm::vec3{2.0f, 0.0f, 0.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      glBindVertexArray(0);
      // floor
      glBindVertexArray(plane_vao);
      ctrl_metal.Active();
      uniform_ctrl.SetUniform("texture_channel", static_cast<int32_t>(ctrl_metal.belong_channel_));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4{1.0f}));
      glDrawArrays(GL_TRIANGLES, 0, 6);
      glBindVertexArray(0);

      // now bind back to default framebuffer and draw a quad plane with the attached framebuffer color texture
      glBindFramebuffer(GL_FRAMEBUFFER, 0);
      glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      // 后绘制正向画面
      glUniformMatrix4fv(uniform_ctrl.GetUniform("view"), 1, GL_FALSE, glm::value_ptr(camera.LookAt()));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("projection"), 1, GL_FALSE, glm::value_ptr(projection));
      // cubes
      glBindVertexArray(cube_vao);
      ctrl_container.Active();
      uniform_ctrl.SetUniform("texture_channel", static_cast<int32_t>(ctrl_container.belong_channel_));
      model = {1.0f};
      model = glm::translate(model, glm::vec3{-1.0f, 0.0f, -1.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      model = {1.0f};
      model = glm::translate(model, glm::vec3{2.0f, 0.0f, 0.0f});
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(model));
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
      glBindVertexArray(0);
      // floor
      glBindVertexArray(plane_vao);
      ctrl_metal.Active();
      uniform_ctrl.SetUniform("texture_channel", static_cast<int32_t>(ctrl_metal.belong_channel_));
      glUniformMatrix4fv(uniform_ctrl.GetUniform("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4{1.0f}));
      glDrawArrays(GL_TRIANGLES, 0, 6);
      glBindVertexArray(0);

      // 最后把后视镜的FBO输出到默认帧缓冲
      program2.Active();
      glBindVertexArray(quad_vao);
      // disable depth test so screen-space quad isn't discarded due to depth test.
      glDisable(GL_DEPTH_TEST);
      // use the color attachment texture as the texture of the quad plane
      glActiveTexture(GL_TEXTURE0 + tex_color_buffer_channel);
      glBindTexture(GL_TEXTURE_2D, tex_color_buffer);
      glDrawArrays(GL_TRIANGLES, 0, 6);
      glBindVertexArray(0);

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

    glDeleteVertexArrays(1, &quad_vao);
    glDeleteBuffers(1, &quad_vbo);
    glDeleteFramebuffers(1, &fbo);
    glDeleteRenderbuffers(1, &rbo);
  }
}