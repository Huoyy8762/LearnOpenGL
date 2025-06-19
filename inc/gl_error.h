#pragma once

#ifndef __glad_h_
#include "glad/glad.h"
#endif

inline void ClearGlErrorFlag(){
    while(glGetError() != GL_NO_ERROR);
}