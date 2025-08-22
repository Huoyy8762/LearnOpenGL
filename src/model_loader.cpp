#include "model_loader.h"

#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>

#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include "assimp/scene.h"
#include "glm/glm.hpp"
#include "shader_loader.h"
#include "stb_image.h"

void Mesh::Draw(ShaderProgramHolder::UniformControl& uniform_ctrl) {
  uint32_t texture_diffuse_index{1U};
  uint32_t texture_specular_index{1U};
  for (uint16_t index{0U}; index < textures_.size(); ++index) {
    // index不仅是纹理的序号还是这个纹理被分配到的纹理单元编号
    std::ostringstream oss{};
    oss << "material.";
    if (aiTextureType::aiTextureType_DIFFUSE == textures_[index].type) {
      oss << "diffuse" << texture_diffuse_index;
      ++texture_diffuse_index;
    } else if (aiTextureType::aiTextureType_SPECULAR == textures_[index].type) {
      oss << "specular" << texture_specular_index;
      ++texture_specular_index;
    } else {
    }
    // 在绑定之前激活相应的纹理单元
    glActiveTexture(GL_TEXTURE0 + index);
    uniform_ctrl.SetUniform(oss.str().c_str(), index);
    glBindTexture(GL_TEXTURE_2D, textures_[index].id);
  }
  glActiveTexture(GL_TEXTURE0);

  // 绘制网格
  glBindVertexArray(vao_);
  glDrawElements(GL_TRIANGLES, indices_.size(), GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}

void Mesh::SetUpMesh() {
  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  glGenBuffers(1, &ebo_);
  glBindVertexArray(vao_);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);

  glBufferData(GL_ARRAY_BUFFER, vertices_.size() * sizeof(Vertex), &vertices_[0], GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof(uint32_t), &indices_[0], GL_STATIC_DRAW);

  // 顶点位置
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
  // 顶点法线
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
  // 顶点纹理坐标
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coordinate));

  // note that this is allowed, the call to glVertexAttribPointer registered model_vbo as the vertex
  // attribute's bound vertex buffer object so afterwards we can safely unbind
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but
  // this rarely happens. Modifying other VAOs requires a call to glBindVertexArray anyways so we
  // generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
  glBindVertexArray(0);
}

Model::Model(const char* path) : meshes_{}, textures_loaded_{}, model_parent_path_{path} {
  model_parent_path_ = model_parent_path_.substr(0ULL, model_parent_path_.find_last_of('/') + 1U);
  LoadModel(path);
}

void Model::Draw(ShaderProgramHolder::UniformControl& uniform_ctrl) {
  for (Mesh& mesh : meshes_) {
    mesh.Draw(uniform_ctrl);
  }
}

void Model::LoadModel(const char* path) {
  Assimp::Importer importer{};
  const aiScene* scene{importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs)};
  if ((nullptr == scene) || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || (nullptr == scene->mRootNode)) {
    std::cout << "Load model[" << path << "] ERROR[" << importer.GetErrorString() << "]." << std::endl;
  } else {
    std::cout << "Load model[" << path << "] OK." << std::endl;
    ProcessNode(scene->mRootNode, scene);
  }
}

void Model::ProcessNode(aiNode* const node, const aiScene* const scene) {
  // 处理节点所有的网格（如果有的话）
  for (uint32_t index{0U}; index < node->mNumMeshes; ++index) {
    aiMesh* mesh{scene->mMeshes[node->mMeshes[index]]};
    meshes_.push_back(ProcessMesh(mesh, scene));
  }
  // 接下来对它的子节点重复这一过程
  for (uint32_t index{0U}; index < node->mNumChildren; ++index) {
    ProcessNode(node->mChildren[index], scene);
  }
}

Mesh Model::ProcessMesh(aiMesh* const mesh, const aiScene* const scene) {
  std::vector<Vertex> vertices{};
  std::vector<uint32_t> indices{};
  std::vector<Texture> textures{};

  for (uint32_t index{0U}; index < mesh->mNumVertices; ++index) {
    Vertex vertex;
    // 处理顶点位置、法线和纹理坐标
    vertex.position = glm::vec3{mesh->mVertices[index].x, mesh->mVertices[index].y, mesh->mVertices[index].z};
    vertex.normal = glm::vec3{mesh->mNormals[index].x, mesh->mNormals[index].y, mesh->mNormals[index].z};
    // 网格是否有纹理坐标？
    if (nullptr != mesh->mTextureCoords[0]) {
      vertex.tex_coordinate = glm::vec2{mesh->mTextureCoords[0][index].x, mesh->mTextureCoords[0][index].y};
    } else {
      vertex.tex_coordinate = glm::vec2{0.0f, 0.0f};
    }
    vertices.push_back(vertex);
  }
  // 处理索引
  for (uint32_t index{0U}; index < mesh->mNumFaces; ++index) {
    aiFace face = mesh->mFaces[index];
    for (uint32_t subindex{0U}; subindex < face.mNumIndices; ++subindex) {
      indices.push_back(face.mIndices[subindex]);
    }
  }
  // 处理材质
  if (mesh->mMaterialIndex < scene->mNumMaterials) {
    aiMaterial* const material = scene->mMaterials[mesh->mMaterialIndex];
    std::vector<Texture> diffuse_maps{loadMaterialTextures(material, aiTextureType_DIFFUSE)};
    textures.insert(textures.end(), diffuse_maps.begin(), diffuse_maps.end());
    std::vector<Texture> specular_maps{loadMaterialTextures(material, aiTextureType_SPECULAR)};
    textures.insert(textures.end(), specular_maps.begin(), specular_maps.end());
  }
  return Mesh{std::move(vertices), std::move(indices), std::move(textures)};
}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial* const mat, aiTextureType type) {
  uint32_t texture_count{mat->GetTextureCount(type)};
  std::vector<Texture> textures{texture_count};
  for (uint32_t index{0U}; index < texture_count; ++index) {
    aiString str{};
    (void)mat->GetTexture(type, index, &str);
    std::string tex_file_path{model_parent_path_ + str.C_Str()};
    textures[index].type = type;
    textures[index].file_path = tex_file_path;
    auto loaded_iter = textures_loaded_.find(textures[index]);
    if (textures_loaded_.end() == loaded_iter) {
      uint32_t tex_id{TextureFromFile(tex_file_path)};
      textures[index].id = tex_id;
      textures_loaded_.insert(textures[index]);
    } else {
      textures[index].id = loaded_iter->id;
    }
  }
  return textures;
}

uint32_t Model::TextureFromFile(const std::string& texture_path) {
  uint32_t tex_id{0U};
  int32_t tex_width{};
  int32_t tex_height{};
  int32_t tex_color_channels{};
  uint8_t* data{stbi_load(texture_path.c_str(), &tex_width, &tex_height, &tex_color_channels, 0)};
  if (nullptr != data) {
    glGenTextures(1, &tex_id);
    GLenum format{GL_RGB};
    if (tex_color_channels == 1) {
      format = GL_RED;
    } else if (tex_color_channels == 3) {
      format = GL_RGB;
    } else if (tex_color_channels == 4) {
      format = GL_RGBA;
    }
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, tex_width, tex_height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    std::cout << "Load texture[" << texture_path << "] OK." << std::endl;
  } else {
    std::cout << "Load texture[" << texture_path << "] failed." << std::endl;
  }
  return tex_id;
}
