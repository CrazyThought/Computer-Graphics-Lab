#include "utils/Camera.h"
#include <cmath>

namespace cg {

Camera::Camera()
    : m_position(0.0f, 0.0f, 3.0f),
      m_target(0.0f, 0.0f, 0.0f),
      m_up(Vector3::up),
      m_front(0.0f, 0.0f, -1.0f),
      m_right(1.0f, 0.0f, 0.0f),
      m_yaw(-90.0f),
      m_pitch(0.0f),
      m_projectionType(ProjectionType::PERSPECTIVE),
      m_fov(45.0f),
      m_aspectRatio(16.0f / 9.0f),
      m_nearPlane(0.1f),
      m_farPlane(100.0f),
      m_left(-1.0f),
      m_right(1.0f),
      m_bottom(-1.0f),
      m_top(1.0f) {
    updateCameraVectors();
}

Camera::Camera(const Vector3& position, const Vector3& target, const Vector3& up)
    : m_position(position),
      m_target(target),
      m_up(up),
      m_yaw(-90.0f),
      m_pitch(0.0f),
      m_projectionType(ProjectionType::PERSPECTIVE),
      m_fov(45.0f),
      m_aspectRatio(16.0f / 9.0f),
      m_nearPlane(0.1f),
      m_farPlane(100.0f),
      m_left(-1.0f),
      m_right(1.0f),
      m_bottom(-1.0f),
      m_top(1.0f) {
    // 计算相机方向
    m_front = (m_target - m_position).normalized();
    updateCameraVectors();
}

void Camera::setPosition(const Vector3& position) {
    m_position = position;
    updateCameraVectors();
}

void Camera::setTarget(const Vector3& target) {
    m_target = target;
    m_front = (m_target - m_position).normalized();
    updateCameraVectors();
}

void Camera::setUpVector(const Vector3& up) {
    m_up = up;
    updateCameraVectors();
}

void Camera::setProjectionType(ProjectionType type) {
    m_projectionType = type;
}

void Camera::setPerspective(float fov, float aspectRatio, float nearPlane, float farPlane) {
    m_projectionType = ProjectionType::PERSPECTIVE;
    m_fov = fov;
    m_aspectRatio = aspectRatio;
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
}

void Camera::setOrthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
    m_projectionType = ProjectionType::ORTHOGRAPHIC;
    m_left = left;
    m_right = right;
    m_bottom = bottom;
    m_top = top;
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
}

void Camera::updateCameraVectors() {
    // 计算新的front向量
    Vector3 front;
    front.x = std::cos(m_yaw * M_PI / 180.0f) * std::cos(m_pitch * M_PI / 180.0f);
    front.y = std::sin(m_pitch * M_PI / 180.0f);
    front.z = std::sin(m_yaw * M_PI / 180.0f) * std::cos(m_pitch * M_PI / 180.0f);
    m_front = front.normalized();
    
    // 计算right向量
    m_right = Vector3::cross(m_front, m_up).normalized();
    
    // 重新计算up向量，确保三个向量正交
    m_up = Vector3::cross(m_right, m_front).normalized();
}

Matrix4 Camera::getViewMatrix() const {
    return Matrix4::lookAt(m_position, m_position + m_front, m_up);
}

Matrix4 Camera::getProjectionMatrix() const {
    if (m_projectionType == ProjectionType::PERSPECTIVE) {
        return Matrix4::perspective(m_fov, m_aspectRatio, m_nearPlane, m_farPlane);
    } else {
        return Matrix4::orthographic(m_left, m_right, m_bottom, m_top, m_nearPlane, m_farPlane);
    }
}

Matrix4 Camera::getViewProjectionMatrix() const {
    return getProjectionMatrix() * getViewMatrix();
}

void Camera::moveForward(float distance) {
    m_position += m_front * distance;
}

void Camera::moveBackward(float distance) {
    m_position -= m_front * distance;
}

void Camera::moveLeft(float distance) {
    m_position -= m_right * distance;
}

void Camera::moveRight(float distance) {
    m_position += m_right * distance;
}

void Camera::moveUp(float distance) {
    m_position += m_up * distance;
}

void Camera::moveDown(float distance) {
    m_position -= m_up * distance;
}

void Camera::rotate(float yaw, float pitch) {
    m_yaw += yaw;
    m_pitch += pitch;
    
    // 限制pitch角度，防止相机翻转
    if (m_pitch > 89.0f) {
        m_pitch = 89.0f;
    }
    if (m_pitch < -89.0f) {
        m_pitch = -89.0f;
    }
    
    updateCameraVectors();
}

void Camera::setYaw(float yaw) {
    m_yaw = yaw;
    updateCameraVectors();
}

void Camera::setPitch(float pitch) {
    m_pitch = pitch;
    // 限制pitch角度
    if (m_pitch > 89.0f) {
        m_pitch = 89.0f;
    }
    if (m_pitch < -89.0f) {
        m_pitch = -89.0f;
    }
    updateCameraVectors();
}

} // namespace cg
