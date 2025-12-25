#ifndef MESH_H
#define MESH_H

#include <vector>
#include <GL/glew.h>
#include "math/Vector3.h"

namespace cg {

// 顶点结构
struct Vertex {
    Vector3 position;
    Vector3 normal;
    Vector3 texCoords;
};

// 索引结构（无符号整数）
typedef GLuint Index;

class Mesh {
public:
    Mesh();
    Mesh(const std::vector<Vertex>& vertices, const std::vector<Index>& indices);
    ~Mesh();
    
    // 初始化网格
    void initialize(const std::vector<Vertex>& vertices, const std::vector<Index>& indices);
    
    // 绘制网格
    void draw() const;
    
    // 获取网格信息
    const std::vector<Vertex>& getVertices() const { return m_vertices; }
    const std::vector<Index>& getIndices() const { return m_indices; }
    GLuint getVAO() const { return m_vao; }
    GLuint getVBO() const { return m_vbo; }
    GLuint getEBO() const { return m_ebo; }
    
    // 网格状态
    bool isInitialized() const { return m_initialized; }
    
    // 清理资源
    void cleanup();
    
private:
    std::vector<Vertex> m_vertices;
    std::vector<Index> m_indices;
    
    // OpenGL资源
    GLuint m_vao;
    GLuint m_vbo;
    GLuint m_ebo;
    
    bool m_initialized;
    
    // 设置顶点属性
    void setupVertexAttributes();
};

} // namespace cg

#endif // MESH_H
