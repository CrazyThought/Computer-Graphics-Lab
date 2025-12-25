#ifndef LIGHT_H
#define LIGHT_H

#include "math/Vector3.h"

namespace cg {

class Light {
public:
    // 光源类型
    enum class Type {
        DIRECTIONAL,
        POINT,
        SPOT,
        AMBIENT,
        UNKNOWN
    };
    
    Light();
    Light(Type type, const Vector3& color = Vector3(1.0f, 1.0f, 1.0f));
    ~Light() = default;
    
    // 设置光源属性
    void setType(Type type) { m_type = type; }
    void setColor(const Vector3& color) { m_color = color; }
    void setPosition(const Vector3& position) { m_position = position; }
    void setDirection(const Vector3& direction) { m_direction = direction; }
    void setAmbientIntensity(float intensity) { m_ambientIntensity = intensity; }
    void setDiffuseIntensity(float intensity) { m_diffuseIntensity = intensity; }
    void setSpecularIntensity(float intensity) { m_specularIntensity = intensity; }
    
    // 点光源属性
    void setAttenuationConstants(float constant, float linear, float quadratic);
    void setConstantAttenuation(float constant) { m_constantAttenuation = constant; }
    void setLinearAttenuation(float linear) { m_linearAttenuation = linear; }
    void setQuadraticAttenuation(float quadratic) { m_quadraticAttenuation = quadratic; }
    
    // 聚光灯属性
    void setCutoff(float cutoff) { m_cutoff = cutoff; }
    void setOuterCutoff(float outerCutoff) { m_outerCutoff = outerCutoff; }
    
    // 获取光源属性
    Type getType() const { return m_type; }
    const Vector3& getColor() const { return m_color; }
    const Vector3& getPosition() const { return m_position; }
    const Vector3& getDirection() const { return m_direction; }
    float getAmbientIntensity() const { return m_ambientIntensity; }
    float getDiffuseIntensity() const { return m_diffuseIntensity; }
    float getSpecularIntensity() const { return m_specularIntensity; }
    
    // 点光源属性
    float getConstantAttenuation() const { return m_constantAttenuation; }
    float getLinearAttenuation() const { return m_linearAttenuation; }
    float getQuadraticAttenuation() const { return m_quadraticAttenuation; }
    
    // 聚光灯属性
    float getCutoff() const { return m_cutoff; }
    float getOuterCutoff() const { return m_outerCutoff; }
    
    // 计算衰减
    float calculateAttenuation(float distance) const;
    
private:
    Type m_type;
    Vector3 m_color;
    Vector3 m_position;
    Vector3 m_direction;
    float m_ambientIntensity;
    float m_diffuseIntensity;
    float m_specularIntensity;
    
    // 点光源衰减参数
    float m_constantAttenuation;
    float m_linearAttenuation;
    float m_quadraticAttenuation;
    
    // 聚光灯参数
    float m_cutoff;
    float m_outerCutoff;
};

} // namespace cg

#endif // LIGHT_H
