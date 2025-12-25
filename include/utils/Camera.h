#ifndef CAMERA_H
#define CAMERA_H

#include "math/Vector3.h"
#include "math/Matrix4.h"

namespace cg {

class Camera {
public:
    enum class ProjectionType {
        PERSPECTIVE,
        ORTHOGRAPHIC
    };
    
    Camera();
    Camera(const Vector3& position, const Vector3& target, const Vector3& up = Vector3::up);
    ~Camera() = default;
    
    // 设置相机属性
    void setPosition(const Vector3& position);
    void setTarget(const Vector3& target);
    void setUpVector(const Vector3& up);
    void setProjectionType(ProjectionType type);
    
    // 获取相机属性
    const Vector3& getPosition() const { return m_position; }
    const Vector3& getTarget() const { return m_target; }
    const Vector3& getUpVector() const { return m_up; }
    const Vector3& getFront() const { return m_front; }
    const Vector3& getRight() const { return m_right; }
    ProjectionType getProjectionType() const { return m_projectionType; }
    
    // 透视投影设置
    void setPerspective(float fov, float aspectRatio, float nearPlane, float farPlane);
    
    // 正交投影设置
    void setOrthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane);
    
    // 获取投影参数
    float getFOV() const { return m_fov; }
    float getAspectRatio() const { return m_aspectRatio; }
    float getNearPlane() const { return m_nearPlane; }
    float getFarPlane() const { return m_farPlane; }
    
    // 获取矩阵
    Matrix4 getViewMatrix() const;
    Matrix4 getProjectionMatrix() const;
    Matrix4 getViewProjectionMatrix() const;
    
    // 相机控制
    void moveForward(float distance);
    void moveBackward(float distance);
    void moveLeft(float distance);
    void moveRight(float distance);
    void moveUp(float distance);
    void moveDown(float distance);
    
    // 相机旋转
    void rotate(float yaw, float pitch);
    void setYaw(float yaw);
    void setPitch(float pitch);
    float getYaw() const { return m_yaw; }
    float getPitch() const { return m_pitch; }
    
    // 更新相机方向
    void updateCameraVectors();
    
private:
    // 相机位置和方向
    Vector3 m_position;
    Vector3 m_target;
    Vector3 m_front;
    Vector3 m_up;
    Vector3 m_right;
    
    // 欧拉角
    float m_yaw;
    float m_pitch;
    
    // 投影参数
    ProjectionType m_projectionType;
    float m_fov;
    float m_aspectRatio;
    float m_nearPlane;
    float m_farPlane;
    
    // 正交投影参数
    float m_left;
    float m_right;
    float m_bottom;
    float m_top;
};

} // namespace cg

#endif // CAMERA_H
