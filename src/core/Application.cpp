#include "core/Application.h"
#include <GLFW/glfw3.h>
#include <iostream>

namespace cg {

Application::Application(int width, int height, const std::string& title)
    : m_window(width, height, title),
      m_renderer(),
      m_lastFrameTime(0.0f),
      m_deltaTime(0.0f) {
    init();
}

Application::~Application() {
    shutdown();
    Window::terminate();
}

void Application::init() {
    // 设置窗口回调函数
    m_window.setResizeCallback(windowResizeCallback);
    m_window.setKeyCallback(keyCallback);
    m_window.setMouseCallback(mouseButtonCallback);
    m_window.setScrollCallback(scrollCallback);
    m_window.setCursorPosCallback(cursorPosCallback);
    
    // 将this指针存储到窗口用户数据中，以便在回调中访问
    glfwSetWindowUserPointer(m_window.getHandle(), this);
    
    // 调用子类的初始化方法
    initialize();
}

void Application::run() {
    // 主循环
    while (!m_window.shouldClose()) {
        // 更新时间
        updateTime();
        
        // 处理输入
        processInput();
        
        // 更新应用程序
        update(m_deltaTime);
        
        // 渲染
        m_renderer.clear();
        render();
        
        // 更新窗口
        m_window.update();
    }
}

void Application::processInput() {
    // 检查是否按下了Escape键
    if (glfwGetKey(m_window.getHandle(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        m_window.close();
    }
}

void Application::updateTime() {
    // 计算delta time
    float currentFrame = static_cast<float>(glfwGetTime());
    m_deltaTime = currentFrame - m_lastFrameTime;
    m_lastFrameTime = currentFrame;
}

// 事件处理
void Application::onWindowResize(int width, int height) {
    m_renderer.setViewport(0, 0, width, height);
}

void Application::onKeyPress(int key, int scancode, int action, int mods) {
    // 默认实现为空，子类可以重写
}

void Application::onMouseButtonPress(int button, int action, int mods) {
    // 默认实现为空，子类可以重写
}

void Application::onScroll(double xoffset, double yoffset) {
    // 默认实现为空，子类可以重写
}

void Application::onCursorMove(double xpos, double ypos) {
    // 默认实现为空，子类可以重写
}

// 静态回调函数
void Application::windowResizeCallback(GLFWwindow* window, int width, int height) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->onWindowResize(width, height);
    }
}

void Application::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->onKeyPress(key, scancode, action, mods);
    }
}

void Application::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->onMouseButtonPress(button, action, mods);
    }
}

void Application::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->onScroll(xoffset, yoffset);
    }
}

void Application::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->onCursorMove(xpos, ypos);
    }
}

} // namespace cg
