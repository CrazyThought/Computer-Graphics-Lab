#ifndef INPUT_H
#define INPUT_H

#include <GLFW/glfw3.h>
#include <map>
#include <vector>

namespace cg {

class Input {
public:
    // 按键状态
    enum class KeyState {
        RELEASED,
        PRESSED,
        REPEAT,
        UNKNOWN
    };
    
    Input();
    ~Input() = default;
    
    // 初始化输入系统
    void initialize(GLFWwindow* window);
    
    // 更新输入状态
    void update();
    
    // 按键状态查询
    KeyState getKeyState(int key) const;
    bool isKeyPressed(int key) const;
    bool isKeyReleased(int key) const;
    bool isKeyRepeated(int key) const;
    
    // 鼠标按键状态查询
    KeyState getMouseButtonState(int button) const;
    bool isMouseButtonPressed(int button) const;
    bool isMouseButtonReleased(int button) const;
    
    // 鼠标位置查询
    double getMouseX() const { return m_mouseX; }
    double getMouseY() const { return m_mouseY; }
    
    // 鼠标移动增量
    double getMouseDeltaX() const { return m_mouseDeltaX; }
    double getMouseDeltaY() const { return m_mouseDeltaY; }
    
    // 鼠标滚轮增量
    double getScrollDeltaX() const { return m_scrollDeltaX; }
    double getScrollDeltaY() const { return m_scrollDeltaY; }
    
    // 锁定/解锁鼠标光标
    void lockCursor(bool lock);
    bool isCursorLocked() const { return m_cursorLocked; }
    
    // 回调函数设置（由GLFW调用）
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    
private:
    // GLFW窗口指针
    GLFWwindow* m_window;
    
    // 按键状态映射
    std::map<int, KeyState> m_keyStates;
    std::map<int, KeyState> m_mouseButtonStates;
    
    // 鼠标位置
    double m_mouseX;
    double m_mouseY;
    double m_lastMouseX;
    double m_lastMouseY;
    
    // 鼠标移动增量
    double m_mouseDeltaX;
    double m_mouseDeltaY;
    
    // 鼠标滚轮增量
    double m_scrollDeltaX;
    double m_scrollDeltaY;
    
    // 光标锁定状态
    bool m_cursorLocked;
    
    // 输入系统实例（用于静态回调）
    static Input* s_instance;
    
    // 静态映射：窗口到输入实例
    static std::map<GLFWwindow*, Input*> s_windowToInput;
};

} // namespace cg

#endif // INPUT_H
