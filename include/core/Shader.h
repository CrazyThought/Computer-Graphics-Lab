#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <unordered_map>

namespace cg {

class Shader {
public:
    Shader() = default;
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    void load(const std::string& vertexPath, const std::string& fragmentPath);
    void use() const;
    void unuse() const;
    
    // Uniform设置方法
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, float x, float y) const;
    void setVec3(const std::string& name, float x, float y, float z) const;
    void setVec4(const std::string& name, float x, float y, float z, float w) const;
    void setMat4(const std::string& name, const float* mat) const;
    
    unsigned int getID() const { return m_id; }
    
private:
    unsigned int m_id;
    std::unordered_map<std::string, int> m_uniformCache;
    
    // 编译着色器
    unsigned int compileShader(unsigned int type, const std::string& source);
    // 从文件读取着色器源代码
    std::string readShaderFile(const std::string& filePath);
    // 获取Uniform位置（带缓存）
    int getUniformLocation(const std::string& name) const;
};

} // namespace cg

#endif // SHADER_H
