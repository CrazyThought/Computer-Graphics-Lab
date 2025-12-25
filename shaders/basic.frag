#version 330 core

// 输入来自顶点着色器
in vec3 FragPos;
in vec3 Normal;
in vec3 TexCoords;

// 输出颜色
out vec4 FragColor;

// uniforms
uniform vec3 uObjectColor;
uniform vec3 uLightColor;
uniform vec3 uLightPos;
uniform vec3 uViewPos;

// 纹理
uniform sampler2D uTexture;
uniform bool uUseTexture;

void main() {
    // 环境光
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * uLightColor;
    
    // 漫反射
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(uLightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * uLightColor;
    
    // 镜面反射
    float specularStrength = 0.5;
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * uLightColor;
    
    // 最终颜色
    vec3 objectColor = uObjectColor;
    if (uUseTexture) {
        objectColor = texture(uTexture, vec2(TexCoords.x, TexCoords.y)).rgb;
    }
    
    vec3 result = (ambient + diffuse + specular) * objectColor;
    FragColor = vec4(result, 1.0);
}
