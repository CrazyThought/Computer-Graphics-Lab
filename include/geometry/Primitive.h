#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include "geometry/Mesh.h"

namespace cg {

class Primitive {
public:
    // 生成一个三角形
    static Mesh createTriangle();
    
    // 生成一个四边形
    static Mesh createQuad();
    
    // 生成一个立方体
    static Mesh createCube(float size = 1.0f);
    
    // 生成一个球体
    static Mesh createSphere(float radius = 1.0f, int segments = 32);
    
    // 生成一个圆柱体
    static Mesh createCylinder(float radius = 1.0f, float height = 2.0f, int segments = 32);
    
    // 生成一个圆锥体
    static Mesh createCone(float radius = 1.0f, float height = 2.0f, int segments = 32);
    
    // 生成一个平面
    static Mesh createPlane(float width = 1.0f, float height = 1.0f, int segmentsX = 1, int segmentsY = 1);
    
    // 生成一个圆环
    static Mesh createTorus(float innerRadius = 0.5f, float outerRadius = 1.0f, int segments = 32, int rings = 16);
    
private:
    // 辅助函数：生成球体顶点
    static void generateSphereVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, int segments);
    
    // 辅助函数：生成圆柱体顶点
    static void generateCylinderVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, float height, int segments);
    
    // 辅助函数：生成圆锥体顶点
    static void generateConeVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float radius, float height, int segments);
    
    // 辅助函数：生成圆环顶点
    static void generateTorusVertices(std::vector<Vertex>& vertices, std::vector<Index>& indices, float innerRadius, float outerRadius, int segments, int rings);
};

} // namespace cg

#endif // PRIMITIVE_H
