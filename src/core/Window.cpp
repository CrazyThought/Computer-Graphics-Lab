#include "core/Window.h"
#include <iostream>

namespace cg {

// 静态成员初始化
bool Window::s_glfwInitialized = false;

Window::Window(int width, int height, const std::string& title)
    : m_width(width), m_height(height), m_title(title), m_window(nullptr) {
    if (!s_glfwInitialized) {
        init();
    }
    initialize();
}

Window::~Window() {
    glfwDestroyWindow(m_window);
    m_window = nullptr;
}

void Window::init() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    // 设置GLFW版本和配置
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    s_glfwInitialized = true;
}

void Window::terminate() {
    if (s_glfwInitialized) {
        glfwTerminate();
        s_glfwInitialized = false;
    }
}

void Window::initialize() {
    // 创建窗口
    m_window = glfwCreateWindow(m_width, m_height, m_title.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    
    // 设置当前上下文
    glfwMakeContextCurrent(m_window);
    
    // 设置垂直同步
    glfwSwapInterval(1);
    
    // 设置窗口大小调整回调
    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
    });
}

void Window::update() {
    glfwSwapBuffers(m_window);
    glfwPollEvents();
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}

void Window::close() {
    glfwSetWindowShouldClose(m_window, GLFW_TRUE);
}

void Window::setResizeCallback(GLFWframebuffersizefun callback) {
    glfwSetFramebufferSizeCallback(m_window, callback);
}

void Window::setKeyCallback(GLFWkeyfun callback) {
    glfwSetKeyCallback(m_window, callback);
}

void Window::setMouseCallback(GLFWmousebuttonfun callback) {
    glfwSetMouseButtonCallback(m_window, callback);
}

void Window::setScrollCallback(GLFWscrollfun callback) {
    glfwSetScrollCallback(m_window, callback);
}

void Window::setCursorPosCallback(GLFWcursorposfun callback) {
    glfwSetCursorPosCallback(m_window, callback);
}

} // namespace cg
