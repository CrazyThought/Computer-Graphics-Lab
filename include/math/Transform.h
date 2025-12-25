#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "math/Vector3.h"
#include "math/Matrix4.h"

namespace cg {

class Transform {
public:
    Transform();
    ~Transform() = default;
    
    // 获取变换矩阵
    Matrix4 getTransformMatrix() const;
    Matrix4 getInverseTransformMatrix() const;
    Matrix4 getNormalMatrix() const;
    
    // 平移
    void translate(const Vector3& translation);
    void setPosition(const Vector3& position);
    Vector3 getPosition() const { return m_position; }
    
    // 旋转
    void rotate(float angle, const Vector3& axis);
    void setRotation(float angle, const Vector3& axis);
    void rotateX(float angle);
    void rotateY(float angle);
    void rotateZ(float angle);
    
    // 缩放
    void scale(const Vector3& scale);
    void setScale(const Vector3& scale);
    Vector3 getScale() const { return m_scale; }
    
    // 重置变换
    void reset();
    
    // 组合变换
    static Matrix4 combine(const Transform& transform, const Matrix4& parentMatrix);
    
private:
    Vector3 m_position;
    Vector3 m_rotation;
    Vector3 m_scale;
    
    // 旋转轴和角度表示
    float m_rotationAngle;
    Vector3 m_rotationAxis;
    
    // 标记是否需要重新计算变换矩阵
    mutable bool m_dirty;
    mutable Matrix4 m_transformMatrix;
    mutable Matrix4 m_inverseTransformMatrix;
    
    // 重新计算变换矩阵
    void updateTransformMatrix() const;
};

} // namespace cg

#endif // TRANSFORM_H
