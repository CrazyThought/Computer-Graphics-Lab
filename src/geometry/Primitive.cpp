#include "geometry/Primitive.h"
#include <cmath>

namespace cg {

Mesh Primitive::createTriangle() {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    // 三角形顶点（位置、法线、纹理坐标）
    vertices.push_back({{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 1.0f, 0.0f}});
    
    // 三角形索引
    indices.push_back(0);
    indices.push_back(1);
    indices.push_back(2);
    
    return Mesh(vertices, indices);
}

Mesh Primitive::createQuad() {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    // 四边形顶点（位置、法线、纹理坐标）
    vertices.push_back({{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 四边形索引
    indices.push_back(0);
    indices.push_back(1);
    indices.push_back(2);
    indices.push_back(0);
    indices.push_back(2);
    indices.push_back(3);
    
    return Mesh(vertices, indices);
}

Mesh Primitive::createCube(float size) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    float halfSize = size / 2.0f;
    
    // 立方体顶点（8个顶点，每个顶点包含位置、法线、纹理坐标）
    // 前面
    vertices.push_back({{-halfSize, -halfSize, halfSize}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, -halfSize, halfSize}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, halfSize}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{-halfSize, halfSize, halfSize}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 后面
    vertices.push_back({{-halfSize, -halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, -halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}});
    vertices.push_back({{-halfSize, halfSize, -halfSize}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f, 0.0f}});
    
    // 左面
    vertices.push_back({{-halfSize, -halfSize, -halfSize}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{-halfSize, -halfSize, halfSize}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{-halfSize, halfSize, halfSize}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{-halfSize, halfSize, -halfSize}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 右面
    vertices.push_back({{halfSize, -halfSize, halfSize}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, -halfSize, -halfSize}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, -halfSize}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, halfSize}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 顶面
    vertices.push_back({{-halfSize, halfSize, halfSize}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, halfSize}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, halfSize, -halfSize}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{-halfSize, halfSize, -halfSize}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 底面
    vertices.push_back({{-halfSize, -halfSize, -halfSize}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, -halfSize, -halfSize}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}});
    vertices.push_back({{halfSize, -halfSize, halfSize}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}});
    vertices.push_back({{-halfSize, -halfSize, halfSize}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}});
    
    // 立方体索引（6个面，每个面2个三角形）
    for (int face = 0; face < 6; ++face) {
        int offset = face * 4;
        indices.push_back(offset);
        indices.push_back(offset + 1);
        indices.push_back(offset + 2);
        indices.push_back(offset);
        indices.push_back(offset + 2);
        indices.push_back(offset + 3);
    }
    
    return Mesh(vertices, indices);
}

Mesh Primitive::createSphere(float radius, int segments) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    generateSphereVertices(vertices, indices, radius, segments);
    
    return Mesh(vertices, indices);
}

void Primitive::generateSphereVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, int segments) {
    // 生成球体顶点
    for (int lat = 0; lat <= segments; ++lat) {
        float theta = lat * M_PI / segments;
        float sinTheta = std::sin(theta);
        float cosTheta = std::cos(theta);
        
        for (int lon = 0; lon <= segments; ++lon) {
            float phi = lon * 2.0f * M_PI / segments;
            float sinPhi = std::sin(phi);
            float cosPhi = std::cos(phi);
            
            // 位置
            Vector3 position;
            position.x = cosPhi * sinTheta * radius;
            position.y = cosTheta * radius;
            position.z = sinPhi * sinTheta * radius;
            
            // 法线（单位向量，与位置相同）
            Vector3 normal = position.normalized();
            
            // 纹理坐标
            Vector3 texCoords;
            texCoords.x = (float)lon / segments;
            texCoords.y = (float)lat / segments;
            texCoords.z = 0.0f;
            
            vertices.push_back({position, normal, texCoords});
        }
    }
    
    // 生成球体索引
    for (int lat = 0; lat < segments; ++lat) {
        for (int lon = 0; lon < segments; ++lon) {
            int first = lat * (segments + 1) + lon;
            int second = first + segments + 1;
            
            // 第一个三角形
            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);
            
            // 第二个三角形
            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }
}



void Primitive::generateCylinderVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, float height, int segments) {
    float halfHeight = height / 2.0f;
    
    // 生成圆柱体侧面顶点
    for (int i = 0; i <= segments; ++i) {
        float theta = i * 2.0f * M_PI / segments;
        float cosTheta = std::cos(theta);
        float sinTheta = std::sin(theta);
        
        // 底面顶点
        Vector3 bottomPos = {cosTheta * radius, -halfHeight, sinTheta * radius};
        Vector3 bottomNormal = {cosTheta, 0.0f, sinTheta};
        Vector3 bottomTexCoords = {(float)i / segments, 0.0f, 0.0f};
        vertices.push_back({bottomPos, bottomNormal, bottomTexCoords});
        
        // 顶面顶点
        Vector3 topPos = {cosTheta * radius, halfHeight, sinTheta * radius};
        Vector3 topNormal = {cosTheta, 0.0f, sinTheta};
        Vector3 topTexCoords = {(float)i / segments, 1.0f, 0.0f};
        vertices.push_back({topPos, topNormal, topTexCoords});
    }
    
    // 生成圆柱体侧面索引
    for (int i = 0; i < segments; ++i) {
        int current = i * 2;
        int next = current + 2;
        
        // 第一个三角形
        indices.push_back(current);
        indices.push_back(next);
        indices.push_back(current + 1);
        
        // 第二个三角形
        indices.push_back(next);
        indices.push_back(next + 1);
        indices.push_back(current + 1);
    }
    
    // 生成底面中心顶点
    int bottomCenterIndex = (int)vertices.size();
    vertices.push_back({{0.0f, -halfHeight, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.5f, 0.5f, 0.0f}});
    
    // 生成底面索引
    for (int i = 0; i < segments; ++i) {
        int current = i * 2;
        int next = (i + 1) * 2;
        
        indices.push_back(bottomCenterIndex);
        indices.push_back(current);
        indices.push_back(next);
    }
    
    // 生成顶面中心顶点
    int topCenterIndex = (int)vertices.size();
    vertices.push_back({{0.0f, halfHeight, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f, 0.0f}});
    
    // 生成顶面索引
    for (int i = 0; i < segments; ++i) {
        int current = i * 2 + 1;
        int next = (i + 1) * 2 + 1;
        
        indices.push_back(topCenterIndex);
        indices.push_back(next);
        indices.push_back(current);
    }
}

Mesh Primitive::createCone(float radius, float height, int segments) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    generateConeVertices(vertices, indices, radius, height, segments);
    
    return Mesh(vertices, indices);
}

void Primitive::generateConeVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, float height, int segments) {
    float halfHeight = height / 2.0f;
    
    // 生成圆锥体侧面顶点
    for (int i = 0; i <= segments; ++i) {
        float theta = i * 2.0f * M_PI / segments;
        float cosTheta = std::cos(theta);
        float sinTheta = std::sin(theta);
        
        // 底面顶点
        Vector3 bottomPos = {cosTheta * radius, -halfHeight, sinTheta * radius};
        Vector3 bottomNormal = {0.0f, -1.0f, 0.0f};
        Vector3 bottomTexCoords = {0.5f + cosTheta * 0.5f, 0.5f + sinTheta * 0.5f, 0.0f};
        vertices.push_back({bottomPos, bottomNormal, bottomTexCoords});
    }
    
    // 生成圆锥体顶点
    int topIndex = (int)vertices.size();
    vertices.push_back({{0.0f, halfHeight, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f, 0.0f}});
    
    // 生成圆锥体侧面索引
    for (int i = 0; i < segments; ++i) {
        int current = i;
        int next = i + 1;
        
        indices.push_back(topIndex);
        indices.push_back(current);
        indices.push_back(next);
    }
    
    // 生成底面中心顶点
    int bottomCenterIndex = (int)vertices.size();
    vertices.push_back({{0.0f, -halfHeight, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.5f, 0.5f, 0.0f}});
    
    // 生成底面索引
    for (int i = 0; i < segments; ++i) {
        int current = i;
        int next = i + 1;
        
        indices.push_back(bottomCenterIndex);
        indices.push_back(current);
        indices.push_back(next);
    }
}

Mesh Primitive::createPlane(float width, float height, int segmentsX, int segmentsY) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    float halfWidth = width / 2.0f;
    float halfHeight = height / 2.0f;
    float segmentWidth = width / segmentsX;
    float segmentHeight = height / segmentsY;
    
    // 生成平面顶点
    for (int y = 0; y <= segmentsY; ++y) {
        for (int x = 0; x <= segmentsX; ++x) {
            // 位置
            float px = -halfWidth + x * segmentWidth;
            float py = -halfHeight + y * segmentHeight;
            Vector3 position = {px, 0.0f, py};
            
            // 法线
            Vector3 normal = {0.0f, 1.0f, 0.0f};
            
            // 纹理坐标
            Vector3 texCoords = {(float)x / segmentsX, (float)y / segmentsY, 0.0f};
            
            vertices.push_back({position, normal, texCoords});
        }
    }
    
    // 生成平面索引
    for (int y = 0; y < segmentsY; ++y) {
        for (int x = 0; x < segmentsX; ++x) {
            int current = y * (segmentsX + 1) + x;
            int nextX = current + 1;
            int nextY = current + segmentsX + 1;
            int nextXY = nextY + 1;
            
            // 第一个三角形
            indices.push_back(current);
            indices.push_back(nextY);
            indices.push_back(nextX);
            
            // 第二个三角形
            indices.push_back(nextX);
            indices.push_back(nextY);
            indices.push_back(nextXY);
        }
    }
    
    return Mesh(vertices, indices);
}

Mesh Primitive::createTorus(float innerRadius, float outerRadius, int segments, int rings) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    generateTorusVertices(vertices, indices, innerRadius, outerRadius, segments, rings);
    
    return Mesh(vertices, indices);
}

void Primitive::generateTorusVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float innerRadius, float outerRadius, int segments, int rings) {
    // 生成圆环顶点
    for (int i = 0; i <= rings; ++i) {
        float phi = i * 2.0f * M_PI / rings;
        float sinPhi = std::sin(phi);
        float cosPhi = std::cos(phi);
        
        for (int j = 0; j <= segments; ++j) {
            float theta = j * 2.0f * M_PI / segments;
            float sinTheta = std::sin(theta);
            float cosTheta = std::cos(theta);
            
            // 位置
            float x = (outerRadius + innerRadius * cosTheta) * cosPhi;
            float y = innerRadius * sinTheta;
            float z = (outerRadius + innerRadius * cosTheta) * sinPhi;
            Vector3 position = {x, y, z};
            
            // 法线
            Vector3 normal = {cosPhi * cosTheta, sinTheta, sinPhi * cosTheta};
            normal.normalize();
            
            // 纹理坐标
            Vector3 texCoords = {(float)j / segments, (float)i / rings, 0.0f};
            
            vertices.push_back({position, normal, texCoords});
        }
    }
    
    // 生成圆环索引
    for (int i = 0; i < rings; ++i) {
        for (int j = 0; j < segments; ++j) {
            int current = i * (segments + 1) + j;
            int nextRing = (i + 1) * (segments + 1) + j;
            
            // 第一个三角形
            indices.push_back(current);
            indices.push_back(nextRing);
            indices.push_back(current + 1);
            
            // 第二个三角形
            indices.push_back(nextRing);
            indices.push_back(nextRing + 1);
            indices.push_back(current + 1);
        }
    }
}

Mesh Primitive::createCylinder(float radius, float height, int segments) {
    std::vector<Vertex> vertices;
    std::vector<Index> indices;
    
    generateCylinderVertices(vertices, indices, radius, height, segments);
    
    return Mesh(vertices, indices);
}

} // namespace cg
