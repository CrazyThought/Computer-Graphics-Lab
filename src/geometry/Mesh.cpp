#include "geometry/Mesh.h"
#include <iostream>

namespace cg {

Mesh::Mesh()
    : m_vao(0),
      m_vbo(0),
      m_ebo(0),
      m_initialized(false) {
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<Index>& indices) {
    initialize(vertices, indices);
}

Mesh::~Mesh() {
    cleanup();
}

void Mesh::initialize(const std::vector<Vertex>& vertices, const std::vector<Index>& indices) {
    if (m_initialized) {
        cleanup();
    }
    
    // 存储顶点和索引数据
    m_vertices = vertices;
    m_indices = indices;
    
    // 生成和绑定VAO
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);
    
    // 生成和绑定VBO
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(Vertex), m_vertices.data(), GL_STATIC_DRAW);
    
    // 生成和绑定EBO
    if (!m_indices.empty()) {
        glGenBuffers(1, &m_ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(Index), m_indices.data(), GL_STATIC_DRAW);
    }
    
    // 设置顶点属性
    setupVertexAttributes();
    
    // 解绑VAO（先解绑VBO和EBO）
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    if (!m_indices.empty()) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }
    
    m_initialized = true;
}

void Mesh::setupVertexAttributes() {
    // 顶点位置属性（位置：0，大小：3，类型：float，步长：sizeof(Vertex)，偏移量：0）
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    
    // 顶点法线属性（位置：1，大小：3，类型：float，步长：sizeof(Vertex)，偏移量：offsetof(Vertex, normal)）
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    
    // 顶点纹理坐标属性（位置：2，大小：3，类型：float，步长：sizeof(Vertex)，偏移量：offsetof(Vertex, texCoords)）
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
    glEnableVertexAttribArray(2);
}

void Mesh::draw() const {
    if (!m_initialized) {
        std::cerr << "ERROR::MESH::DRAW::MESH_NOT_INITIALIZED" << std::endl;
        return;
    }
    
    // 绑定VAO
    glBindVertexArray(m_vao);
    
    // 绘制网格
    if (!m_indices.empty()) {
        // 使用索引绘制
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_indices.size()), GL_UNSIGNED_INT, nullptr);
    } else {
        // 使用顶点数组绘制
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(m_vertices.size()));
    }
    
    // 解绑VAO
    glBindVertexArray(0);
}

void Mesh::cleanup() {
    if (m_initialized) {
        // 删除VAO、VBO和EBO
        if (m_ebo != 0) {
            glDeleteBuffers(1, &m_ebo);
            m_ebo = 0;
        }
        if (m_vbo != 0) {
            glDeleteBuffers(1, &m_vbo);
            m_vbo = 0;
        }
        if (m_vao != 0) {
            glDeleteVertexArrays(1, &m_vao);
            m_vao = 0;
        }
        
        // 清空顶点和索引数据
        m_vertices.clear();
        m_indices.clear();
        
        m_initialized = false;
    }
}

} // namespace cg
