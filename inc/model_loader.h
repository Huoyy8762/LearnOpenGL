#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

#include "assimp/scene.h"  // aiXXX
#include "glm/glm.hpp"
#include "shader_loader.h"

struct Vertex {
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 tex_coordinate;
};

struct Texture {
  uint32_t id;
  aiTextureType type;
  std::string file_path;

  struct TextureHash {
    std::size_t operator()(const Texture& t) const {
      return std::hash<int32_t>()(t.type) ^ std::hash<std::string>()(t.file_path);
    }
  };

  bool operator==(const Texture& other) const { return (type == other.type) && (file_path == other.file_path); }
};

class Mesh {
 public:
  Mesh(std::vector<Vertex>&& pvertices, std::vector<uint32_t>&& pindices, std::vector<Texture>&& ptextures)
      : vertices_(std::move(pvertices)), indices_(std::move(pindices)), textures_(std::move(ptextures)) {
    SetUpMesh();
  }

  void Draw(ShaderProgramHolder::UniformControl& uniform_ctrl);

 private:
  void SetUpMesh();

 private:
  std::vector<Vertex> vertices_;
  std::vector<uint32_t> indices_;
  std::vector<Texture> textures_;
  uint32_t vao_;
  uint32_t vbo_;
  uint32_t ebo_;
};

class Model {
 public:
  Model(const char* path);
  void Draw(ShaderProgramHolder::UniformControl& uniform_ctrl);

 private:
  void LoadModel(const char* path);
  void ProcessNode(aiNode* const node, const aiScene* const scene);
  Mesh ProcessMesh(aiMesh* const mesh, const aiScene* const scene);
  std::vector<Texture> loadMaterialTextures(aiMaterial* const mat, aiTextureType type);
  uint32_t TextureFromFile(const std::string& texture_path);

 private:
  std::vector<Mesh> meshes_;
  std::unordered_set<Texture, Texture::TextureHash> textures_loaded_;
  std::string model_parent_path_;
};
