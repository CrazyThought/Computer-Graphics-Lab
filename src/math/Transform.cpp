#include "math/Transform.h"

namespace cg {

Transform::Transform()
    : m_position(Vector3::zero),
      m_rotation(Vector3::zero),
      m_scale(Vector3::one),
      m_rotationAngle(0.0f),
      m_rotationAxis(Vector3::up),
      m_dirty(true) {
}

void Transform::updateTransformMatrix() const {
    if (!m_dirty) {
        return;
    }
    
    // 计算变换矩阵：先缩放，再旋转，最后平移
    Matrix4 scaleMatrix = Matrix4::scale(m_scale);
    Matrix4 rotationMatrix = Matrix4::rotation(m_rotationAngle, m_rotationAxis);
    Matrix4 translationMatrix = Matrix4::translation(m_position);
    
    m_transformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
    m_inverseTransformMatrix = m_transformMatrix.inverted();
    
    m_dirty = false;
}

Matrix4 Transform::getTransformMatrix() const {
    updateTransformMatrix();
    return m_transformMatrix;
}

Matrix4 Transform::getInverseTransformMatrix() const {
    updateTransformMatrix();
    return m_inverseTransformMatrix;
}

Matrix4 Transform::getNormalMatrix() const {
    // 法线矩阵是逆变换矩阵的转置
    updateTransformMatrix();
    return m_inverseTransformMatrix.transposed();
}

void Transform::translate(const Vector3& translation) {
    m_position += translation;
    m_dirty = true;
}

void Transform::setPosition(const Vector3& position) {
    m_position = position;
    m_dirty = true;
}

void Transform::rotate(float angle, const Vector3& axis) {
    // 这里我们使用累积旋转的方式
    // 实际应用中可能需要更复杂的旋转表示，如四元数
    m_rotationAngle += angle;
    m_rotationAxis = axis;
    m_dirty = true;
}

void Transform::setRotation(float angle, const Vector3& axis) {
    m_rotationAngle = angle;
    m_rotationAxis = axis;
    m_dirty = true;
}

void Transform::rotateX(float angle) {
    rotate(angle, Vector3::right);
}

void Transform::rotateY(float angle) {
    rotate(angle, Vector3::up);
}

void Transform::rotateZ(float angle) {
    rotate(angle, Vector3::forward);
}

void Transform::scale(const Vector3& scale) {
    m_scale *= scale;
    m_dirty = true;
}

void Transform::setScale(const Vector3& scale) {
    m_scale = scale;
    m_dirty = true;
}

void Transform::reset() {
    m_position = Vector3::zero;
    m_rotation = Vector3::zero;
    m_scale = Vector3::one;
    m_rotationAngle = 0.0f;
    m_rotationAxis = Vector3::up;
    m_dirty = true;
}

Matrix4 Transform::combine(const Transform& transform, const Matrix4& parentMatrix) {
    return parentMatrix * transform.getTransformMatrix();
}

} // namespace cg
