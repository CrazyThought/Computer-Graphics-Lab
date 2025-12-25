#ifndef TIMER_H
#define TIMER_H

#include <GLFW/glfw3.h>

namespace cg {

class Timer {
public:
    Timer();
    ~Timer() = default;
    
    // 启动计时器
    void start();
    
    // 更新计时器（应该在每一帧调用）
    void update();
    
    // 暂停计时器
    void pause();
    
    // 恢复计时器
    void resume();
    
    // 重置计时器
    void reset();
    
    // 获取时间
    double getElapsedTime() const; // 自启动以来的总时间（秒）
    double getDeltaTime() const;   // 上一帧的时间差（秒）
    float getDeltaTimef() const;   // 上一帧的时间差（浮点秒）
    
    // 获取帧率
    double getFPS() const;         // 当前帧率
    float getFPSf() const;         // 当前帧率（浮点）
    
    // 获取帧数
    long long getFrameCount() const { return m_frameCount; }
    
    // 计时器状态
    bool isPaused() const { return m_paused; }
    bool isRunning() const { return m_running; }
    
private:
    double m_startTime;      // 启动时间（秒）
    double m_lastFrameTime;  // 上一帧时间（秒）
    double m_pausedTime;     // 暂停时间（秒）
    double m_deltaTime;      // 帧时间差（秒）
    long long m_frameCount;  // 帧数
    
    bool m_running;          // 是否正在运行
    bool m_paused;           // 是否暂停
    
    // 计算帧率
    void calculateFPS();
    
    // 帧率相关
    double m_fps;            // 当前帧率
    double m_fpsUpdateTime;  // 帧率更新时间
    long long m_fpsFrameCount; // 帧率计算的帧数
};

} // namespace cg

#endif // TIMER_H
