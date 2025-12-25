#ifndef MATERIAL_H
#define MATERIAL_H

#include "material/Texture.h"
#include "math/Vector3.h"
#include <vector>

namespace cg {

class Material {
public:
    Material();
    ~Material() = default;
    
    // 设置材质属性
    void setDiffuseColor(const Vector3& color);
    void setSpecularColor(const Vector3& color);
    void setAmbientColor(const Vector3& color);
    void setEmissiveColor(const Vector3& color);
    void setShininess(float shininess);
    void setTransparency(float transparency);
    
    // 获取材质属性
    const Vector3& getDiffuseColor() const { return m_diffuseColor; }
    const Vector3& getSpecularColor() const { return m_specularColor; }
    const Vector3& getAmbientColor() const { return m_ambientColor; }
    const Vector3& getEmissiveColor() const { return m_emissiveColor; }
    float getShininess() const { return m_shininess; }
    float getTransparency() const { return m_transparency; }
    
    // 纹理管理
    void addTexture(const Texture& texture);
    void addTexture(const std::string& filePath, Texture::Type type);
    void removeTexture(const Texture& texture);
    void clearTextures();
    
    const std::vector<Texture>& getTextures() const { return m_textures; }
    std::vector<Texture>& getTextures() { return m_textures; }
    
    // 检查是否有特定类型的纹理
    bool hasTexture(Texture::Type type) const;
    
    // 获取特定类型的纹理
    const Texture* getTexture(Texture::Type type) const;
    
    // 绑定所有纹理
    void bindTextures() const;
    
    // 解绑所有纹理
    void unbindTextures() const;
    
private:
    // 颜色属性
    Vector3 m_diffuseColor;
    Vector3 m_specularColor;
    Vector3 m_ambientColor;
    Vector3 m_emissiveColor;
    
    // 其他属性
    float m_shininess;
    float m_transparency;
    
    // 纹理列表
    std::vector<Texture> m_textures;
};

} // namespace cg

#endif // MATERIAL_H
