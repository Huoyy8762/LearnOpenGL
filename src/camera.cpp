#include "camera.h"

#include <cstdio>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

float camera_speed_rate{3.5f};
float mouse_sensitivity{0.03f};
float roll_sensitivity{50.0f};
static constexpr glm::vec3 world_up{0.0f, 1.0f, 0.0f};

Camera::Camera(const glm::vec3& pos, const glm::vec3& front, const glm::vec3& right, const glm::vec3& up)
    : camera_position_(pos),
      camera_front_(glm::normalize(front)),
      camera_right_(glm::normalize(right)),
      camera_up_(glm::normalize(up)) {}

void Camera::Move(MoveDirection type, const float frame_generation_time) {
  float camera_move_distance{camera_speed_rate * frame_generation_time};
  switch (type) {
    case MoveDirection::Forward:
      camera_position_ += camera_move_distance * camera_front_;
      break;
    case MoveDirection::Back:
      camera_position_ -= camera_move_distance * camera_front_;
      break;
    case MoveDirection::Left:
      camera_position_ -= camera_move_distance * camera_right_;
      break;
    case MoveDirection::Right:
      camera_position_ += camera_move_distance * camera_right_;
      break;

    default:
      break;
  }
}

void Camera::ChangeDirection(const double x, const double y) {
  static bool first_call{true};
  if (first_call) {
    current_mouse_pos_x_ = x;
    current_mouse_pos_y_ = y;
    first_call = false;
    return;
  }
  pitch_ += mouse_sensitivity * (current_mouse_pos_y_ - y);  // 俯仰 注意这里是相反的，因为y坐标是从底部往顶部依次增大的
  yaw_ += mouse_sensitivity * (x - current_mouse_pos_x_);  // 偏航
  current_mouse_pos_x_ = x;
  current_mouse_pos_y_ = y;

  if (pitch_ > 89.0f) pitch_ = 89.0f;
  if (pitch_ < -89.0f) pitch_ = -89.0f;

  glm::vec3 front{1.0f};
  front.x = glm::cos(glm::radians(pitch_)) * glm::cos(glm::radians(yaw_));
  front.y = glm::sin(glm::radians(pitch_));
  front.z = glm::cos(glm::radians(pitch_)) * glm::sin(glm::radians(yaw_));
  camera_front_ = glm::normalize(front);
  camera_right_ = glm::normalize(glm::cross(camera_front_, world_up));
  camera_up_ = glm::normalize(glm::cross(camera_right_, camera_front_));
}

void Camera::Roll(const bool clock_wise, const float frame_generation_time) {
  // const float angle{roll_sensitivity * frame_generation_time};
  // if (clock_wise) {
  //   roll_ += angle;
  // } else {
  //   roll_ -= angle;
  // }
  // printf("roll_[%f], angle[%f]\n", roll_, angle);
  // glm::vec3 up{camera_up_};
  // up.x = glm::sin(glm::radians(roll_));
  // up.y = glm::cos(glm::radians(roll_));
  // camera_up_ = glm::normalize(up);
  // camera_right_ = glm::normalize(glm::cross(camera_front_, camera_up_));
}

void Camera::ChangeFov(const double offset) {
  if (fov_ >= 1.0f && fov_ <= 45.0f) fov_ -= static_cast<float>(offset);
  if (fov_ <= 1.0f) fov_ = 1.0f;
  if (fov_ >= 45.0f) fov_ = 45.0f;
}

void Camera::ResetPosition() {
  fov_ = 45.0f;
  pitch_ = 0.0f;
  yaw_ = -90.0f;
  roll_ = 0.0f;
  current_mouse_pos_x_ = default_mouse_pos_x;
  current_mouse_pos_y_ = default_mouse_pos_y;
  camera_position_ = {0.0f, 0.0f, 3.0f};
  camera_front_ = {0.0f, 0.0f, -1.0f};
  camera_right_ = {1.0f, 0.0f, 0.0f};
  camera_up_ = {0.0f, 1.0f, 0.0f};
}

float Camera::Fov() { return fov_; }

glm::mat4 Camera::LookAt() {
  // return glm::lookAt(camera_position_, camera_position_ + camera_front_, camera_up_);
  return CreatelookAt(false);
}

glm::mat4 Camera::ReversedLookAt() { return CreatelookAt(true); }

glm::vec3 Camera::Position() { return camera_position_; }

glm::mat4 Camera::CreatelookAt(bool reversed) {
  glm::mat4 result{1.0f};
  // 第一列 (Right)
  result[0][0] = camera_right_.x;
  result[1][0] = camera_right_.y;
  result[2][0] = camera_right_.z;
  result[3][0] = -glm::dot(camera_right_, camera_position_);  // 平移分量
                                                              // 第二列 (Up)
  result[0][1] = camera_up_.x;
  result[1][1] = camera_up_.y;
  result[2][1] = camera_up_.z;
  result[3][1] = -glm::dot(camera_up_, camera_position_);  // 平移分量

  // 第三列 (反Forward)
  glm::vec3 camera_front{reversed ? -camera_front_ : camera_front_};
  result[0][2] = -camera_front.x;
  result[1][2] = -camera_front.y;
  result[2][2] = -camera_front.z;
  result[3][2] = glm::dot(camera_front, camera_position_);  // 平移分量 (注意符号!)

  // 第四列 (齐次坐标)
  result[0][3] = 0;
  result[1][3] = 0;
  result[2][3] = 0;
  result[3][3] = 1.0f;
  return result;
}