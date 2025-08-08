#pragma once

#include <cstdint>
#include <forward_list>
#include <iostream>
#include <string>

#include "glm/glm.hpp"

#ifndef __glad_h_
#include "glad/glad.h"
#endif
#ifndef _glfw3_h_
#include "glfw/glfw3.h"
#endif

enum class ShaderType : uint32_t { Vertex = GL_VERTEX_SHADER, Fragment = GL_FRAGMENT_SHADER };

class ShaderLoaderBase {
 public:
  ShaderLoaderBase(const std::string& shader_file);
  ~ShaderLoaderBase();

  std::string ShowShaderCode() const;
  uint32_t GetShaderId() const;
  bool IsCompiled() const;

 protected:
  uint32_t shader_id_;
  bool compile_state_;
  std::string shader_code_;
};

template <ShaderType s_type>
class ShaderLoader : public ShaderLoaderBase {
 public:
  ShaderLoader(const std::string& shader_file);

 private:
  void CompileShader();
};

class ShaderProgramHolder {
 public:
  class UniformControl {
   public:
    void SetUniform(const std::string& uniform_name, int32_t x);
    void SetUniform(const std::string& uniform_name, float x);
    void SetUniform(const std::string& uniform_name, float x, float y, float z);
    void SetUniform(const std::string& uniform_name, const glm::vec3& vec3);
    int32_t GetUniform(const std::string& uniform_name) const;

   private:
    UniformControl(uint32_t id) : program_id_(id) {}

    uint32_t program_id_;
    friend class ShaderProgramHolder;
  };

 public:
  ShaderProgramHolder();
  ~ShaderProgramHolder();

  ShaderProgramHolder& AddShader(const ShaderLoaderBase& shader);
  ShaderProgramHolder& DeleteShader(const ShaderLoaderBase& shader);
  uint32_t GetProgramId();
  UniformControl Active();

 private:
  uint32_t program_id_;
  bool link_state_;
  std::forward_list<uint32_t> attached_shader_;
};

// class defination end
//-----------------------------------------------------

template <ShaderType s_type>
ShaderLoader<s_type>::ShaderLoader(const std::string& shader_file) : ShaderLoaderBase(shader_file) {
  CompileShader();
}

template <ShaderType s_type>
void ShaderLoader<s_type>::CompileShader() {
  if (shader_code_.empty()) {
    std::cout << "No shader code." << std::endl;
  } else {
    shader_id_ = glCreateShader(static_cast<GLenum>(s_type));
    const char* shader_code{shader_code_.c_str()};
    glShaderSource(shader_id_, 1, &shader_code, NULL);
    glCompileShader(shader_id_);
    int32_t success;
    glGetShaderiv(shader_id_, GL_COMPILE_STATUS, &success);
    if (!success) {
      char infoLog[512];
      glGetShaderInfoLog(shader_id_, 512, NULL, infoLog);
      std::cout << "Compile shader[" << shader_id_ << "]failed. Info[" << infoLog << "]." << std::endl;
    } else {
      compile_state_ = true;
    }
  }
}
