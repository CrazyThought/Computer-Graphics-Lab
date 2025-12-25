#include "material/Light.h"
#include <cmath>

namespace cg {

Light::Light()
    : m_type(Type::UNKNOWN),
      m_color(1.0f, 1.0f, 1.0f),
      m_position(0.0f, 0.0f, 0.0f),
      m_direction(0.0f, -1.0f, 0.0f),
      m_ambientIntensity(0.1f),
      m_diffuseIntensity(1.0f),
      m_specularIntensity(1.0f),
      m_constantAttenuation(1.0f),
      m_linearAttenuation(0.09f),
      m_quadraticAttenuation(0.032f),
      m_cutoff(12.5f),
      m_outerCutoff(15.0f) {
}

Light::Light(Type type, const Vector3& color)
    : m_type(type),
      m_color(color),
      m_position(0.0f, 0.0f, 0.0f),
      m_direction(0.0f, -1.0f, 0.0f),
      m_ambientIntensity(0.1f),
      m_diffuseIntensity(1.0f),
      m_specularIntensity(1.0f),
      m_constantAttenuation(1.0f),
      m_linearAttenuation(0.09f),
      m_quadraticAttenuation(0.032f),
      m_cutoff(12.5f),
      m_outerCutoff(15.0f) {
    // 根据光源类型调整默认值
    if (type == Type::DIRECTIONAL) {
        m_position = Vector3(0.0f, 5.0f, 0.0f);
        m_direction = Vector3(0.0f, -1.0f, 0.0f);
    } else if (type == Type::POINT) {
        m_position = Vector3(0.0f, 2.0f, 0.0f);
        m_direction = Vector3(0.0f, -1.0f, 0.0f);
    } else if (type == Type::SPOT) {
        m_position = Vector3(0.0f, 5.0f, 0.0f);
        m_direction = Vector3(0.0f, -1.0f, 0.0f);
        m_cutoff = 12.5f;
        m_outerCutoff = 15.0f;
    } else if (type == Type::AMBIENT) {
        m_ambientIntensity = 1.0f;
        m_diffuseIntensity = 0.0f;
        m_specularIntensity = 0.0f;
    }
}

void Light::setAttenuationConstants(float constant, float linear, float quadratic) {
    m_constantAttenuation = constant;
    m_linearAttenuation = linear;
    m_quadraticAttenuation = quadratic;
}

float Light::calculateAttenuation(float distance) const {
    // 衰减公式：1.0 / (constant + linear * distance + quadratic * distance^2)
    return 1.0f / (m_constantAttenuation + 
                   m_linearAttenuation * distance + 
                   m_quadraticAttenuation * distance * distance);
}

} // namespace cg
