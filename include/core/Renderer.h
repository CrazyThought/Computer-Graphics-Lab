#ifndef RENDERER_H
#define RENDERER_H

#include <GL/glew.h>

namespace cg {

class Renderer {
public:
    Renderer();
    ~Renderer();

    void clear() const;
    void clearColor(float r, float g, float b, float a) const;
    
    void drawArrays(GLenum mode, GLint first, GLsizei count) const;
    void drawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) const;
    
    void enableDepthTest() const;
    void disableDepthTest() const;
    
    void enableBlending() const;
    void disableBlending() const;
    
    void enableCullFace() const;
    void disableCullFace() const;
    
    void setViewport(int x, int y, int width, int height) const;
    
    // 获取渲染器信息
    const char* getVendor() const;
    const char* getRenderer() const;
    const char* getVersion() const;
    const char* getShaderVersion() const;
    
private:
    // 初始化GLEW
    void initializeGLEW() const;
};

} // namespace cg

#endif // RENDERER_H
