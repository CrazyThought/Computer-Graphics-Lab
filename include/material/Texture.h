#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include <GL/glew.h>
#include <stb_image.h>

namespace cg {

class Texture {
public:
    // 纹理类型
    enum class Type {
        DIFFUSE,
        SPECULAR,
        NORMAL,
        HEIGHT,
        EMISSIVE,
        AMBIENT,
        UNKNOWN
    };
    
    Texture();
    Texture(const std::string& filePath, Type type = Type::UNKNOWN);
    ~Texture();
    
    // 加载纹理
    bool load(const std::string& filePath, Type type = Type::UNKNOWN);
    
    // 绑定纹理
    void bind(GLuint unit = 0) const;
    
    // 解绑纹理
    void unbind(GLuint unit = 0) const;
    
    // 获取纹理信息
    GLuint getID() const { return m_id; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    int getChannels() const { return m_channels; }
    const std::string& getFilePath() const { return m_filePath; }
    Type getType() const { return m_type; }
    
    // 纹理状态
    bool isLoaded() const { return m_loaded; }
    
    // 清理资源
    void cleanup();
    
    // 静态方法：设置纹理翻转
    static void setFlipVerticallyOnLoad(bool flip) { s_flipVerticallyOnLoad = flip; }
    static bool getFlipVerticallyOnLoad() { return s_flipVerticallyOnLoad; }
    
private:
    GLuint m_id;
    int m_width;
    int m_height;
    int m_channels;
    std::string m_filePath;
    Type m_type;
    bool m_loaded;
    
    // 静态成员：是否在加载时翻转纹理
    static bool s_flipVerticallyOnLoad;
    
    // 生成纹理
    void generate();
    
    // 从文件加载图像数据
    unsigned char* loadImage(const std::string& filePath, int& width, int& height, int& channels);
    
    // 确定纹理格式
    GLenum getTextureFormat(int channels) const;
};

} // namespace cg

#endif // TEXTURE_H
