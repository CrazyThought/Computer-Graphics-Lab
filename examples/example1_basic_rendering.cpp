#include <iostream>
#include "core/Application.h"
#include "core/Shader.h"
#include "geometry/Primitive.h"
#include "utils/Camera.h"
#include "utils/Input.h"
#include "utils/Timer.h"
#include "math/Matrix4.h"
#include "math/Vector3.h"

class Example1 : public cg::Application {
public:
    Example1() : Application(800, 600, "Computer Graphics Example 1: Basic Rendering") {
        m_camera.setPosition({0.0f, 0.0f, 5.0f});
        m_camera.setTarget({0.0f, 0.0f, 0.0f});
        m_camera.setPerspective(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);
        
        m_input.initialize(m_window.getHandle());
    }
    
    ~Example1() override {
        // 资源清理由析构函数自动处理
    }
    
protected:
    void initialize() override {
        // 加载着色器
        m_shader.load("shaders/basic.vert", "shaders/basic.frag");
        
        // 创建立方体
        m_cube = cg::Primitive::createCube(1.0f);
        
        // 打印信息
        std::cout << "Example 1 initialized successfully!" << std::endl;
    }
    
    void update(float deltaTime) override {
        // 更新输入
        m_input.update();
        
        // 旋转立方体
        m_rotationAngle += 50.0f * deltaTime;
        if (m_rotationAngle > 360.0f) {
            m_rotationAngle -= 360.0f;
        }
        
        // 相机控制
        if (m_input.isKeyPressed(GLFW_KEY_W)) {
            m_camera.moveForward(2.5f * deltaTime);
        }
        if (m_input.isKeyPressed(GLFW_KEY_S)) {
            m_camera.moveBackward(2.5f * deltaTime);
        }
        if (m_input.isKeyPressed(GLFW_KEY_A)) {
            m_camera.moveLeft(2.5f * deltaTime);
        }
        if (m_input.isKeyPressed(GLFW_KEY_D)) {
            m_camera.moveRight(2.5f * deltaTime);
        }
        if (m_input.isKeyPressed(GLFW_KEY_SPACE)) {
            m_camera.moveUp(2.5f * deltaTime);
        }
        if (m_input.isKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
            m_camera.moveDown(2.5f * deltaTime);
        }
        
        // 鼠标控制相机旋转
        if (m_input.isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT)) {
            m_camera.rotate(m_input.getMouseDeltaX() * 0.1f, -m_input.getMouseDeltaY() * 0.1f);
            m_input.lockCursor(true);
        } else {
            m_input.lockCursor(false);
        }
        
        // 鼠标滚轮控制相机FOV
        if (m_input.getScrollDeltaY() != 0.0) {
            float fov = m_camera.getFOV();
            fov -= m_input.getScrollDeltaY() * 2.0f;
            fov = fov < 1.0f ? 1.0f : (fov > 90.0f ? 90.0f : fov);
            m_camera.setPerspective(fov, 800.0f / 600.0f, 0.1f, 100.0f);
        }
        
        // 更新计时器
        m_timer.update();
        
        // 打印帧率（每秒）
        if (m_timer.getFrameCount() % 60 == 0) {
            std::cout << "FPS: " << m_timer.getFPS() << std::endl;
        }
    }
    
    void render() override {
        // 使用着色器
        m_shader.use();
        
        // 设置模型矩阵
        cg::Matrix4 model = cg::Matrix4::identity();
        model = model * cg::Matrix4::rotation(m_rotationAngle, {1.0f, 1.0f, 0.0f});
        
        // 设置视图和投影矩阵
        cg::Matrix4 view = m_camera.getViewMatrix();
        cg::Matrix4 projection = m_camera.getProjectionMatrix();
        
        // 传递uniforms
        m_shader.setMat4("uModel", model.data());
        m_shader.setMat4("uView", view.data());
        m_shader.setMat4("uProjection", projection.data());
        
        // 设置光照
        m_shader.setVec3("uLightPos", {5.0f, 5.0f, 5.0f});
        m_shader.setVec3("uLightColor", {1.0f, 1.0f, 1.0f});
        m_shader.setVec3("uViewPos", m_camera.getPosition());
        
        // 设置物体颜色
        m_shader.setVec3("uObjectColor", {0.8f, 0.3f, 0.3f});
        m_shader.setBool("uUseTexture", false);
        
        // 绘制立方体
        m_cube.draw();
    }
    
private:
    cg::Shader m_shader;
    cg::Mesh m_cube;
    cg::Camera m_camera;
    cg::Input m_input;
    cg::Timer m_timer;
    float m_rotationAngle = 0.0f;
};

int main() {
    Example1 app;
    app.run();
    return 0;
}
