#ifndef APPLICATION_H
#define APPLICATION_H

#include "core/Window.h"
#include "core/Renderer.h"

namespace cg {

class Application {
public:
    Application(int width, int height, const std::string& title);
    virtual ~Application();
    
    // 运行应用程序
    void run();
    
    // 获取窗口和渲染器
    Window& getWindow() { return m_window; }
    const Window& getWindow() const { return m_window; }
    Renderer& getRenderer() { return m_renderer; }
    const Renderer& getRenderer() const { return m_renderer; }
    
protected:
    // 子类需要实现的虚函数
    virtual void initialize() {}
    virtual void update(float deltaTime) {}
    virtual void render() {}
    virtual void shutdown() {}
    
    // 事件处理
    virtual void onWindowResize(int width, int height);
    virtual void onKeyPress(int key, int scancode, int action, int mods);
    virtual void onMouseButtonPress(int button, int action, int mods);
    virtual void onScroll(double xoffset, double yoffset);
    virtual void onCursorMove(double xpos, double ypos);
    
private:
    Window m_window;
    Renderer m_renderer;
    
    // 时间管理
    float m_lastFrameTime;
    float m_deltaTime;
    
    // 初始化应用程序
    void init();
    
    // 处理输入
    void processInput();
    
    // 更新时间
    void updateTime();
    
    // 事件回调函数
    static void windowResizeCallback(GLFWwindow* window, int width, int height);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
};

} // namespace cg

#endif // APPLICATION_H
