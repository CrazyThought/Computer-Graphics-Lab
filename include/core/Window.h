#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <GLFW/glfw3.h>

namespace cg {

class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    void update();
    bool shouldClose() const;
    void close();
    
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    GLFWwindow* getHandle() const { return m_window; }
    
    // 回调函数设置
    void setResizeCallback(GLFWframebuffersizefun callback);
    void setKeyCallback(GLFWkeyfun callback);
    void setMouseCallback(GLFWmousebuttonfun callback);
    void setScrollCallback(GLFWscrollfun callback);
    void setCursorPosCallback(GLFWcursorposfun callback);
    
    // 静态方法
    static void init();
    static void terminate();
    
private:
    static bool s_glfwInitialized;
    
    int m_width;
    int m_height;
    std::string m_title;
    GLFWwindow* m_window;
    
    // 初始化窗口
    void initialize();
};

} // namespace cg

#endif // WINDOW_H
