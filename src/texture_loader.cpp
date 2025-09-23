#include "texture_loader.h"

#define STB_IMAGE_IMPLEMENTATION
#include <cstdint>
#include <iostream>
#include <string>

#ifndef __glad_h_
#include "glad/glad.h"
#endif
#ifndef _glfw3_h_
#include "glfw/glfw3.h"
#endif

#include "stb_image.h"

TextureControler::~TextureControler() { glActiveTexture(GL_TEXTURE0); }

TextureControler::TextureControler(uint32_t id, uint32_t channel) : texture_id_(id), belong_channel_(channel) {}

void TextureControler::Active() {
  glActiveTexture(GL_TEXTURE0 + belong_channel_);
  glBindTexture(GL_TEXTURE_2D, texture_id_);
}

void TextureControler::Deactive() {
  glActiveTexture(GL_TEXTURE0 + belong_channel_);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureControler::SetWrapSolution(uint32_t s_shaft, uint32_t t_shaft) {
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, s_shaft);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, t_shaft);
}

void TextureControler::SetFilterSolution(uint32_t min, uint32_t mag) {
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag);
}

TextureLoader::~TextureLoader() {
  for (const auto& item : texture_list_) {
    if (0U != item.id) {
      glActiveTexture(GL_TEXTURE0 + item.belong_channel);
      glBindTexture(GL_TEXTURE_2D, 0);
      glDeleteTextures(1, &item.id);
      std::cout << "texture id[" << item.id << "] deleted." << std::endl;
    }
  }
}

TextureLoader& TextureLoader::GlobalTextureLoader() {
  static TextureLoader loader{};
  return loader;
}

TextureControler TextureLoader::Create2DTexture(const std::string& tex_name, const std::string& tex_file_path) {
  stbi_set_flip_vertically_on_load(true);
  TextureAttribute* attr{FindUnoccupiedChannel()};
  TextureControler ctrl{0U, 0U};
  if (nullptr != attr) {
    attr->texture_name = tex_name;
    uint8_t* data = stbi_load(tex_file_path.c_str(), &attr->width, &attr->height, &attr->color_channels, 0);
    if (nullptr != data) {
      glActiveTexture(GL_TEXTURE0 + attr->belong_channel);
      glGenTextures(1, &attr->id);
      glBindTexture(GL_TEXTURE_2D, attr->id);
      // 加载并生成纹理
      std::string path_suffix{tex_file_path.substr(tex_file_path.find_last_of("."))};
      if ((".png" == path_suffix) || (".PNG" == path_suffix)) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, attr->width, attr->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        // for this tutorial: use GL_CLAMP_TO_EDGE to prevent semi-transparent borders. Due to interpolation it takes
        // texels from next repeat
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        printf("Debug [%s]\n", attr->texture_name.c_str());
      } else {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, attr->width, attr->height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      }
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glGenerateMipmap(GL_TEXTURE_2D);
      ctrl.texture_id_ = attr->id;
      ctrl.belong_channel_ = attr->belong_channel;
      stbi_image_free(data);
    } else {
      std::cout << "Load texture[" << tex_file_path << "] failed." << std::endl;
    }
  } else {
    std::cout << "Texture count greater than 32." << std::endl;
  }
  return ctrl;
}

TextureControler TextureLoader::Get2DTexture(const std::string& tex_name) {
  TextureControler ctrl{0U, 0U};
  for (const TextureAttribute& item : texture_list_) {
    if (tex_name == item.texture_name) {
      ctrl.texture_id_ = item.id;
      ctrl.belong_channel_ = item.belong_channel;
    }
  }
  return ctrl;
}

void TextureLoader::Delete2DTexture(const std::string& tex_name) {
  for (TextureAttribute& item : texture_list_) {
    if (tex_name == item.texture_name) {
      item.id = 0U;
    }
  }
}

TextureAttribute* TextureLoader::FindUnoccupiedChannel() {
  TextureAttribute* p{nullptr};
  for (uint32_t index{0U}; index < 32; ++index) {
    if (0U == texture_list_[index].id) {
      p = &texture_list_[index];
      p->belong_channel = index;
      break;
    }
  }
  return p;
}
