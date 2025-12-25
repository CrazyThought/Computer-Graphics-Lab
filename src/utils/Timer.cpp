#include "utils/Timer.h"

namespace cg {

Timer::Timer()
    : m_startTime(0.0),
      m_lastFrameTime(0.0),
      m_pausedTime(0.0),
      m_deltaTime(0.0),
      m_frameCount(0),
      m_running(false),
      m_paused(false),
      m_fps(0.0),
      m_fpsUpdateTime(0.0),
      m_fpsFrameCount(0) {
    start();
}

void Timer::start() {
    if (!m_running) {
        m_startTime = glfwGetTime();
        m_lastFrameTime = m_startTime;
        m_fpsUpdateTime = m_startTime;
        m_running = true;
        m_paused = false;
    }
}

void Timer::update() {
    if (!m_running || m_paused) {
        m_deltaTime = 0.0;
        return;
    }
    
    // 获取当前时间
    double currentTime = glfwGetTime();
    
    // 计算帧时间差
    m_deltaTime = currentTime - m_lastFrameTime;
    
    // 更新上一帧时间
    m_lastFrameTime = currentTime;
    
    // 增加帧数
    m_frameCount++;
    m_fpsFrameCount++;
    
    // 计算帧率
    calculateFPS();
}

void Timer::calculateFPS() {
    double currentTime = glfwGetTime();
    
    // 每秒更新一次帧率
    if (currentTime - m_fpsUpdateTime >= 1.0) {
        m_fps = static_cast<double>(m_fpsFrameCount) / (currentTime - m_fpsUpdateTime);
        m_fpsUpdateTime = currentTime;
        m_fpsFrameCount = 0;
    }
}

void Timer::pause() {
    if (m_running && !m_paused) {
        m_paused = true;
        m_pausedTime = glfwGetTime();
    }
}

void Timer::resume() {
    if (m_running && m_paused) {
        m_paused = false;
        double currentTime = glfwGetTime();
        m_startTime += currentTime - m_pausedTime;
        m_lastFrameTime = currentTime;
        m_pausedTime = 0.0;
    }
}

void Timer::reset() {
    m_startTime = glfwGetTime();
    m_lastFrameTime = m_startTime;
    m_pausedTime = 0.0;
    m_deltaTime = 0.0;
    m_frameCount = 0;
    m_fps = 0.0;
    m_fpsUpdateTime = m_startTime;
    m_fpsFrameCount = 0;
    m_running = true;
    m_paused = false;
}

double Timer::getElapsedTime() const {
    if (!m_running) {
        return 0.0;
    }
    
    if (m_paused) {
        return m_pausedTime - m_startTime;
    }
    
    return glfwGetTime() - m_startTime;
}

double Timer::getDeltaTime() const {
    return m_deltaTime;
}

float Timer::getDeltaTimef() const {
    return static_cast<float>(m_deltaTime);
}

double Timer::getFPS() const {
    return m_fps;
}

float Timer::getFPSf() const {
    return static_cast<float>(m_fps);
}

} // namespace cg
