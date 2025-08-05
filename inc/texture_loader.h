#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct TextureAttribute {
  std::string texture_name;
  uint32_t id{0U};
  uint32_t belong_channel{0U};
  int32_t width{0};
  int32_t height{0};
  int32_t color_channels{0};
};

class TextureControler {
 public:
  ~TextureControler();

  void Active();
  void Deactive();
  void SetWrapSolution(uint32_t s_shaft, uint32_t t_shaft);
  void SetFilterSolution(uint32_t min, uint32_t mag);
  uint32_t Id();
  uint32_t Channel();

 private:
  TextureControler(uint32_t id, uint32_t channel);

 private:
  uint32_t texture_id_;
  uint32_t belong_channel_;
  friend class TextureLoader;
};

class TextureLoader {
  // 记录当前纹理单元，TextureControler析构时还原。
 public:
  static TextureLoader& GlobalTextureLoader();

  TextureControler Create2DTexture(const std::string& tex_name, const std::string& tex_file_path);
  TextureControler Get2DTexture(const std::string& tex_name);
  void Delete2DTexture(const std::string& tex_name);

 private:
  TextureLoader() : texture_list_(32U) {}
  ~TextureLoader();

  TextureAttribute* FindUnoccupiedChannel();

 private:
  std::vector<TextureAttribute> texture_list_;
};
