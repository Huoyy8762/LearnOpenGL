
#pragma once

#include <cstdint>

#include "glm/glm.hpp"

#ifndef __glad_h_
#include "glad/glad.h"
#endif
#ifndef _glfw3_h_
#include "glfw/glfw3.h"
#endif

extern float camera_speed_rate;
extern float mouse_sensitivity;
constexpr float default_mouse_pos_x{400.0f};
constexpr float default_mouse_pos_y{300.0f};

class Camera {
 public:
  enum class MoveDirection : uint8_t { Forward, Back, Left, Right };

 public:
  Camera() = default;
  Camera(const glm::vec3& pos, const glm::vec3& front, const glm::vec3& right, const glm::vec3& up);

  void Move(MoveDirection type, const float frame_generation_time);

  void ChangeDirection(const double x, const double y);

  void Roll(const bool clock_wise, const float frame_generation_time);

  void ChangeFov(const double offset);

  void ResetPosition();

  float Fov();

  glm::mat4 LookAt();

  glm::mat4 ReversedLookAt();

  glm::vec3 Position();

 private:
  glm::mat4 CreatelookAt(bool reversed);

 private:
  float fov_{45.0f};   // FOV
  float pitch_{0.0f};  // 俯仰角度
  float yaw_{-90.0f};  // 偏航角度
  float roll_{0.0f};   // 翻滚角度

  float current_mouse_pos_x_{default_mouse_pos_x};
  float current_mouse_pos_y_{default_mouse_pos_y};

  glm::vec3 camera_position_{0.0f, 0.0f, 3.0f};  // 摄像机在世界空间的位置
  glm::vec3 camera_front_{0.0f, 0.0f, -1.0f};    // 摄像机在世界空间的朝向
  glm::vec3 camera_right_{1.0f, 0.0f, 0.0f};     // 相对于世界空间的右方向
  glm::vec3 camera_up_{0.0f, 1.0f, 0.0f};        // 相当于世界空间的上方向
};