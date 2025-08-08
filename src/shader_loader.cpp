#include "shader_loader.h"

#include <fstream>

#include "gl_error.h"
#include "glm/glm.hpp"

ShaderLoaderBase::ShaderLoaderBase(const std::string& shader_file)
    : shader_id_(0U), compile_state_(false), shader_code_("") {
  std::ifstream ifs_shader{shader_file, std::ios::binary | std::ios::ate};
  if (ifs_shader.is_open()) {
    const auto size = ifs_shader.tellg();
    ifs_shader.seekg(0);
    shader_code_.resize(size);
    if (!ifs_shader.read(&shader_code_[0], size)) {
      std::cout << "Read shader file[" << shader_file << "] failed, size[" << size << "], rdstate["
                << ifs_shader.rdstate() << "]." << std::endl;
    }
  } else {
    std::cout << "Open shader file[" << shader_file << "] failed." << std::endl;
  }
}

ShaderLoaderBase::~ShaderLoaderBase() {
  if (0U != shader_id_) {
    glDeleteShader(shader_id_);
  }
}

std::string ShaderLoaderBase::ShowShaderCode() const { return shader_code_; }

uint32_t ShaderLoaderBase::GetShaderId() const { return shader_id_; }

bool ShaderLoaderBase::IsCompiled() const { return compile_state_; }

ShaderProgramHolder::ShaderProgramHolder() : program_id_(0U), link_state_(false), attached_shader_() {
  program_id_ = glCreateProgram();
  if (0U == program_id_) {
    std::cout << "Create shader program failed." << std::endl;
  }
}

ShaderProgramHolder::~ShaderProgramHolder() {
  if (0U != program_id_) {
    glDeleteProgram(program_id_);
  }
}

ShaderProgramHolder& ShaderProgramHolder::AddShader(const ShaderLoaderBase& shader) {
  GLenum error{GL_NO_ERROR};
  const uint32_t shader_id{shader.GetShaderId()};
  if (shader.IsCompiled()) {
    glAttachShader(program_id_, shader_id);
    error = glGetError();
    if (GL_NO_ERROR == error) {
      attached_shader_.push_front(shader_id);
      glLinkProgram(program_id_);
      error = glGetError();
      if (GL_NO_ERROR != error) {
        ClearGlErrorFlag();
        link_state_ = false;
        std::cout << "Link program[" << program_id_ << "] failed[" << error << "]." << std::endl;
      } else {
        link_state_ = true;
      }
    } else {
      ClearGlErrorFlag();
      std::cout << "Attach shader[" << shader_id << "] to program[" << program_id_ << "] failed[" << error << "]."
                << std::endl;
    }
  } else {
    std::cout << "Shader[" << shader_id << "] not compile." << std::endl;
  }
  return *this;
}

ShaderProgramHolder& ShaderProgramHolder::DeleteShader(const ShaderLoaderBase& shader) {
  GLenum error{GL_NO_ERROR};
  const uint32_t shader_id{shader.GetShaderId()};
  glDetachShader(program_id_, shader_id);
  if (GL_NO_ERROR == error) {
    attached_shader_.remove(shader_id);
    glLinkProgram(program_id_);
    error = glGetError();
    if (GL_NO_ERROR != error) {
      ClearGlErrorFlag();
      link_state_ = false;
      std::cout << "Link program[" << program_id_ << "] failed[" << error << "]." << std::endl;
    } else {
      link_state_ = true;
    }
  } else {
    ClearGlErrorFlag();
    std::cout << "Detach shader[" << shader_id << "] of program[" << program_id_ << "] failed[" << error << "]."
              << std::endl;
  }
  return *this;
}

uint32_t ShaderProgramHolder::GetProgramId() { return program_id_; }

ShaderProgramHolder::UniformControl ShaderProgramHolder::Active() {
  UniformControl ret{0U};
  if (link_state_) {
    glUseProgram(program_id_);
    ret.program_id_ = program_id_;
  } else {
    std::cout << "Shader program state error." << std::endl;
  }
  return ret;
}

void ShaderProgramHolder::UniformControl::SetUniform(const std::string& uniform_name, int32_t x) {
  if (0 != program_id_) {
    const int32_t uniform_location{glGetUniformLocation(program_id_, uniform_name.c_str())};
    if (-1 != uniform_location) {
      glUniform1i(uniform_location, x);
    } else {
        std::cout << "No such uniform[" << uniform_name.c_str() << "]." << std::endl;
    }
  } else {
    std::cout << "Invalid shader program." << std::endl;
  }
}

void ShaderProgramHolder::UniformControl::SetUniform(const std::string& uniform_name, float x) {
  if (0 != program_id_) {
    const int32_t uniform_location{glGetUniformLocation(program_id_, uniform_name.c_str())};
    if (-1 != uniform_location) {
      glUniform1f(uniform_location, x);
    } else {
        std::cout << "No such uniform[" << uniform_name.c_str() << "]." << std::endl;
    }
  } else {
    std::cout << "Invalid shader program." << std::endl;
  }
}

void ShaderProgramHolder::UniformControl::SetUniform(const std::string& uniform_name, float x, float y, float z) {
  if (0 != program_id_) {
    const int32_t uniform_location{glGetUniformLocation(program_id_, uniform_name.c_str())};
    if (-1 != uniform_location) {
      glUniform3f(uniform_location, x, y, z);
    } else {
        std::cout << "No such uniform[" << uniform_name.c_str() << "]." << std::endl;
    }
  } else {
    std::cout << "Invalid shader program." << std::endl;
  }
}

void ShaderProgramHolder::UniformControl::SetUniform(const std::string& uniform_name, const glm::vec3& vec3) {
  if (0 != program_id_) {
    const int32_t uniform_location{glGetUniformLocation(program_id_, uniform_name.c_str())};
    if (-1 != uniform_location) {
      glUniform3f(uniform_location, vec3.x, vec3.y, vec3.z);
    } else {
        std::cout << "No such uniform[" << uniform_name.c_str() << "]." << std::endl;
    }
  } else {
    std::cout << "Invalid shader program." << std::endl;
  }
}

int32_t ShaderProgramHolder::UniformControl::GetUniform(const std::string& uniform_name) const {
  int32_t uniform_location{-1};
  if (0 != program_id_) {
    uniform_location = glGetUniformLocation(program_id_, uniform_name.c_str());
  } else {
    std::cout << "Invalid shader program." << std::endl;
  }
  return uniform_location;
}