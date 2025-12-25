#include "geometry/Model.h"
#include <iostream>
#include <sstream>
#include <filesystem>

namespace cg {

Model::Model(const std::string& filePath) {
    load(filePath);
}

bool Model::load(const std::string& filePath) {
    // 清理之前的资源
    cleanup();
    
    // 创建Assimp导入器
    Assimp::Importer importer;
    
    // 加载模型文件
    const aiScene* scene = importer.ReadFile(filePath, 
        aiProcess_Triangulate |          // 将所有多边形转换为三角形
        aiProcess_FlipUVs |             // 翻转纹理坐标Y轴
        aiProcess_CalcTangentSpace |    // 计算切线空间
        aiProcess_GenSmoothNormals |    // 生成平滑法线
        aiProcess_JoinIdenticalVertices | // 合并相同顶点
        aiProcess_OptimizeMeshes);      // 优化网格
    
    // 检查加载是否成功
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cerr << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
        return false;
    }
    
    // 提取模型目录
    m_directory = filePath.substr(0, filePath.find_last_of('/'));
    if (m_directory.empty()) {
        m_directory = filePath.substr(0, filePath.find_last_of('\'));
    }
    
    // 处理场景根节点
    processNode(scene->mRootNode, scene);
    
    m_loaded = true;
    return true;
}

void Model::processNode(aiNode* node, const aiScene* scene) {
    // 处理当前节点的所有网格
    for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        m_meshes.push_back(processMesh(mesh, scene));
    }
    
    // 递归处理所有子节点
    for (unsigned int i = 0; i < node->mNumChildren; ++i) {
        processNode(node->mChildren[i], scene);
    }
}

Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    // 处理顶点
    for (unsigned int i = 0; i < mesh->mNumVertices; ++i) {
        Vertex vertex;
        
        // 位置
        vertex.position.x = mesh->mVertices[i].x;
        vertex.position.y = mesh->mVertices[i].y;
        vertex.position.z = mesh->mVertices[i].z;
        
        // 法线
        if (mesh->mNormals) {
            vertex.normal.x = mesh->mNormals[i].x;
            vertex.normal.y = mesh->mNormals[i].y;
            vertex.normal.z = mesh->mNormals[i].z;
        } else {
            vertex.normal = Vector3::zero;
        }
        
        // 纹理坐标
        if (mesh->mTextureCoords[0]) {
            vertex.texCoords.x = mesh->mTextureCoords[0][i].x;
            vertex.texCoords.y = mesh->mTextureCoords[0][i].y;
            vertex.texCoords.z = mesh->mTextureCoords[0][i].z;
        } else {
            vertex.texCoords = Vector3::zero;
        }
        
        vertices.push_back(vertex);
    }
    
    // 处理索引
    for (unsigned int i = 0; i < mesh->mNumFaces; ++i) {
        aiFace face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; ++j) {
            indices.push_back(face.mIndices[j]);
        }
    }
    
    // 创建并返回网格
    return Mesh(vertices, indices);
}

std::vector<unsigned int> Model::loadTextures(aiMaterial* material, aiTextureType type, const std::string& typeName) {
    // 暂时未实现纹理加载，留作扩展
    return std::vector<unsigned int>();
}

void Model::draw() const {
    for (const auto& mesh : m_meshes) {
        mesh.draw();
    }
}

void Model::cleanup() {
    m_meshes.clear();
    m_directory.clear();
    m_loaded = false;
}

} // namespace cg
