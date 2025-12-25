#ifndef MODEL_H
#define MODEL_H

#include "geometry/Mesh.h"
#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace cg {

class Model {
public:
    Model() = default;
    Model(const std::string& filePath);
    ~Model() = default;
    
    // 加载模型
    bool load(const std::string& filePath);
    
    // 绘制模型
    void draw() const;
    
    // 获取模型信息
    const std::vector<Mesh>& getMeshes() const { return m_meshes; }
    const std::string& getDirectory() const { return m_directory; }
    bool isLoaded() const { return m_loaded; }
    
    // 清理资源
    void cleanup();
    
private:
    std::vector<Mesh> m_meshes;
    std::string m_directory;
    bool m_loaded;
    
    // 处理节点
    void processNode(aiNode* node, const aiScene* scene);
    
    // 处理网格
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
    
    // 加载纹理（暂时未实现，留作扩展）
    std::vector<unsigned int> loadTextures(aiMaterial* material, aiTextureType type, const std::string& typeName);
};

} // namespace cg

#endif // MODEL_H
