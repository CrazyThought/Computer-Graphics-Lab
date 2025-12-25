#include "utils/Input.h"
#include <iostream>

namespace cg {

// 静态成员初始化
Input* Input::s_instance = nullptr;
std::map<GLFWwindow*, Input*> Input::s_windowToInput;

Input::Input()
    : m_window(nullptr),
      m_mouseX(0.0),
      m_mouseY(0.0),
      m_lastMouseX(0.0),
      m_lastMouseY(0.0),
      m_mouseDeltaX(0.0),
      m_mouseDeltaY(0.0),
      m_scrollDeltaX(0.0),
      m_scrollDeltaY(0.0),
      m_cursorLocked(false) {
    // 设置静态实例
    if (!s_instance) {
        s_instance = this;
    }
}

void Input::initialize(GLFWwindow* window) {
    m_window = window;
    
    // 存储窗口到输入实例的映射
    s_windowToInput[window] = this;
    
    // 设置GLFW回调函数
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    
    // 初始化鼠标位置
    glfwGetCursorPos(window, &m_mouseX, &m_mouseY);
    m_lastMouseX = m_mouseX;
    m_lastMouseY = m_mouseY;
}

void Input::update() {
    // 更新鼠标移动增量
    m_mouseDeltaX = m_mouseX - m_lastMouseX;
    m_mouseDeltaY = m_mouseY - m_lastMouseY;
    
    // 保存当前鼠标位置
    m_lastMouseX = m_mouseX;
    m_lastMouseY = m_mouseY;
    
    // 重置滚轮增量
    m_scrollDeltaX = 0.0;
    m_scrollDeltaY = 0.0;
}

Input::KeyState Input::getKeyState(int key) const {
    auto it = m_keyStates.find(key);
    if (it != m_keyStates.end()) {
        return it->second;
    }
    return KeyState::UNKNOWN;
}

bool Input::isKeyPressed(int key) const {
    return getKeyState(key) == KeyState::PRESSED;
}

bool Input::isKeyReleased(int key) const {
    return getKeyState(key) == KeyState::RELEASED;
}

bool Input::isKeyRepeated(int key) const {
    return getKeyState(key) == KeyState::REPEAT;
}

Input::KeyState Input::getMouseButtonState(int button) const {
    auto it = m_mouseButtonStates.find(button);
    if (it != m_mouseButtonStates.end()) {
        return it->second;
    }
    return KeyState::UNKNOWN;
}

bool Input::isMouseButtonPressed(int button) const {
    return getMouseButtonState(button) == KeyState::PRESSED;
}

bool Input::isMouseButtonReleased(int button) const {
    return getMouseButtonState(button) == KeyState::RELEASED;
}

void Input::lockCursor(bool lock) {
    if (!m_window) {
        return;
    }
    
    m_cursorLocked = lock;
    if (lock) {
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        // 如果光标刚刚锁定，重置鼠标位置
        glfwGetCursorPos(m_window, &m_mouseX, &m_mouseY);
        m_lastMouseX = m_mouseX;
        m_lastMouseY = m_mouseY;
    } else {
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

// GLFW回调函数
void Input::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // 查找对应的Input实例
    auto it = s_windowToInput.find(window);
    if (it != s_windowToInput.end()) {
        Input* input = it->second;
        
        // 转换action为KeyState
        Input::KeyState state;
        switch (action) {
            case GLFW_PRESS:
                state = Input::KeyState::PRESSED;
                break;
            case GLFW_RELEASE:
                state = Input::KeyState::RELEASED;
                break;
            case GLFW_REPEAT:
                state = Input::KeyState::REPEAT;
                break;
            default:
                state = Input::KeyState::UNKNOWN;
                break;
        }
        
        // 更新按键状态
        input->m_keyStates[key] = state;
    }
}

void Input::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    // 查找对应的Input实例
    auto it = s_windowToInput.find(window);
    if (it != s_windowToInput.end()) {
        Input* input = it->second;
        
        // 转换action为KeyState
        Input::KeyState state;
        switch (action) {
            case GLFW_PRESS:
                state = Input::KeyState::PRESSED;
                break;
            case GLFW_RELEASE:
                state = Input::KeyState::RELEASED;
                break;
            default:
                state = Input::KeyState::UNKNOWN;
                break;
        }
        
        // 更新鼠标按键状态
        input->m_mouseButtonStates[button] = state;
    }
}

void Input::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    // 查找对应的Input实例
    auto it = s_windowToInput.find(window);
    if (it != s_windowToInput.end()) {
        Input* input = it->second;
        
        // 更新鼠标位置
        input->m_mouseX = xpos;
        input->m_mouseY = ypos;
    }
}

void Input::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    // 查找对应的Input实例
    auto it = s_windowToInput.find(window);
    if (it != s_windowToInput.end()) {
        Input* input = it->second;
        
        // 更新鼠标滚轮增量
        input->m_scrollDeltaX = xoffset;
        input->m_scrollDeltaY = yoffset;
    }
}

} // namespace cg
