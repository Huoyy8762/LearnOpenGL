#pragma once

#include <functional>
#include <cstdint>

#ifndef _glfw3_h_
#include "glfw/glfw3.h"
#endif

struct Input{
    std::function<void(GLFWwindow* window)> action;
};

struct KeyBoradInput :public Input{
    uint16_t key;
    uint16_t press_way;
};

struct MouseInput :public Input{
    uint16_t x;
    uint16_t y;
};
