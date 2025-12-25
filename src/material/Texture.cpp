#include "material/Texture.h"
#include <iostream>
#include <string>
#include <GL/glew.h>

namespace cg {

// 静态成员初始化
bool Texture::s_flipVerticallyOnLoad = false;

Texture::Texture()
    : m_id(0),
      m_width(0),
      m_height(0),
      m_channels(0),
      m_type(Type::UNKNOWN),
      m_loaded(false) {
}

Texture::Texture(const std::string& filePath, Type type) {
    load(filePath, type);
}

Texture::~Texture() {
    cleanup();
}

bool Texture::load(const std::string& filePath, Type type) {
    // 清理之前的资源
    cleanup();
    
    // 设置纹理翻转
    stbi_set_flip_vertically_on_load(s_flipVerticallyOnLoad);
    
    // 加载图像数据
    int width, height, channels;
    unsigned char* data = loadImage(filePath, width, height, channels);
    if (!data) {
        return false;
    }
    
    // 存储纹理信息
    m_width = width;
    m_height = height;
    m_channels = channels;
    m_filePath = filePath;
    m_type = type;
    
    // 生成纹理
    generate();
    
    // 确定纹理格式
    GLenum internalFormat = getTextureFormat(channels);
    GLenum dataFormat = internalFormat;
    
    // 上传纹理数据
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_width, m_height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
    
    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    // 生成mipmap
    glGenerateMipmap(GL_TEXTURE_2D);
    
    // 释放图像数据
    stbi_image_free(data);
    
    m_loaded = true;
    return true;
}

void Texture::generate() {
    glGenTextures(1, &m_id);
    bind();
}

unsigned char* Texture::loadImage(const std::string& filePath, int& width, int& height, int& channels) {
    unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "ERROR::TEXTURE::LOAD_IMAGE_FAILED: " << filePath << std::endl;
        return nullptr;
    }
    return data;
}

GLenum Texture::getTextureFormat(int channels) const {
    switch (channels) {
        case 1: return GL_RED;
        case 2: return GL_RG;
        case 3: return GL_RGB;
        case 4: return GL_RGBA;
        default: return GL_RGB;
    }
}

void Texture::bind(GLuint unit) const {
    if (m_loaded) {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, m_id);
    }
}

void Texture::unbind(GLuint unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::cleanup() {
    if (m_loaded) {
        if (m_id != 0) {
            glDeleteTextures(1, &m_id);
            m_id = 0;
        }
        m_width = 0;
        m_height = 0;
        m_channels = 0;
        m_filePath.clear();
        m_type = Type::UNKNOWN;
        m_loaded = false;
    }
}

} // namespace cg
