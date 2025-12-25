#include "material/Material.h"
#include <algorithm>

namespace cg {

Material::Material()
    : m_diffuseColor(0.8f, 0.8f, 0.8f),
      m_specularColor(1.0f, 1.0f, 1.0f),
      m_ambientColor(0.2f, 0.2f, 0.2f),
      m_emissiveColor(0.0f, 0.0f, 0.0f),
      m_shininess(32.0f),
      m_transparency(1.0f) {
}

void Material::setDiffuseColor(const Vector3& color) {
    m_diffuseColor = color;
}

void Material::setSpecularColor(const Vector3& color) {
    m_specularColor = color;
}

void Material::setAmbientColor(const Vector3& color) {
    m_ambientColor = color;
}

void Material::setEmissiveColor(const Vector3& color) {
    m_emissiveColor = color;
}

void Material::setShininess(float shininess) {
    m_shininess = shininess;
}

void Material::setTransparency(float transparency) {
    m_transparency = transparency;
}

void Material::addTexture(const Texture& texture) {
    m_textures.push_back(texture);
}

void Material::addTexture(const std::string& filePath, Texture::Type type) {
    Texture texture;
    if (texture.load(filePath, type)) {
        m_textures.push_back(texture);
    }
}

void Material::removeTexture(const Texture& texture) {
    auto it = std::find(m_textures.begin(), m_textures.end(), texture);
    if (it != m_textures.end()) {
        m_textures.erase(it);
    }
}

void Material::clearTextures() {
    m_textures.clear();
}

bool Material::hasTexture(Texture::Type type) const {
    for (const auto& texture : m_textures) {
        if (texture.getType() == type) {
            return true;
        }
    }
    return false;
}

const Texture* Material::getTexture(Texture::Type type) const {
    for (const auto& texture : m_textures) {
        if (texture.getType() == type) {
            return &texture;
        }
    }
    return nullptr;
}

void Material::bindTextures() const {
    // 绑定所有纹理，使用连续的纹理单元
    for (size_t i = 0; i < m_textures.size(); ++i) {
        m_textures[i].bind(static_cast<GLuint>(i));
    }
}

void Material::unbindTextures() const {
    // 解绑所有纹理
    for (size_t i = 0; i < m_textures.size(); ++i) {
        m_textures[i].unbind(static_cast<GLuint>(i));
    }
}

} // namespace cg
