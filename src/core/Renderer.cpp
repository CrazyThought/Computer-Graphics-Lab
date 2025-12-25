#include "core/Renderer.h"
#include <iostream>
#include <GL/glew.h>

namespace cg {

Renderer::Renderer() {
    initializeGLEW();
    
    // 设置默认渲染状态
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    
    // 设置默认清除颜色
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

Renderer::~Renderer() {
    // 不需要特别的清理，因为OpenGL上下文由Window类管理
}

void Renderer::initializeGLEW() const {
    // 初始化GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    // 打印OpenGL版本信息
    std::cout << "OpenGL Vendor: " << getVendor() << std::endl;
    std::cout << "OpenGL Renderer: " << getRenderer() << std::endl;
    std::cout << "OpenGL Version: " << getVersion() << std::endl;
    std::cout << "GLSL Version: " << getShaderVersion() << std::endl;
}

void Renderer::clear() const {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::clearColor(float r, float g, float b, float a) const {
    glClearColor(r, g, b, a);
}

void Renderer::drawArrays(GLenum mode, GLint first, GLsizei count) const {
    glDrawArrays(mode, first, count);
}

void Renderer::drawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) const {
    glDrawElements(mode, count, type, indices);
}

void Renderer::enableDepthTest() const {
    glEnable(GL_DEPTH_TEST);
}

void Renderer::disableDepthTest() const {
    glDisable(GL_DEPTH_TEST);
}

void Renderer::enableBlending() const {
    glEnable(GL_BLEND);
}

void Renderer::disableBlending() const {
    glDisable(GL_BLEND);
}

void Renderer::enableCullFace() const {
    glEnable(GL_CULL_FACE);
}

void Renderer::disableCullFace() const {
    glDisable(GL_CULL_FACE);
}

void Renderer::setViewport(int x, int y, int width, int height) const {
    glViewport(x, y, width, height);
}

const char* Renderer::getVendor() const {
    return (const char*)glGetString(GL_VENDOR);
}

const char* Renderer::getRenderer() const {
    return (const char*)glGetString(GL_RENDERER);
}

const char* Renderer::getVersion() const {
    return (const char*)glGetString(GL_VERSION);
}

const char* Renderer::getShaderVersion() const {
    return (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
}

} // namespace cg
