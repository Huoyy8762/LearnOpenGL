#pragma once

#include <cstdint>
#include <string>

#ifndef __glad_h_
#include "glad/glad.h"
#endif
#ifndef _glfw3_h_
#include "glfw/glfw3.h"
#endif

constexpr int32_t windows_width{800};
constexpr int32_t windows_height{600};

class OpenGlWindow {
 public:
  OpenGlWindow(int32_t width, int32_t height, const std::string& title);
  ~OpenGlWindow();

 public:
  void Run();

 private:
  GLFWwindow* window_{nullptr};
  bool init_state_{false};
};