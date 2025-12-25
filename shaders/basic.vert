#version 330 core

// 顶点属性
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aTexCoords;

// 输出到片段着色器
out vec3 FragPos;
out vec3 Normal;
out vec3 TexCoords;

//  uniforms
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    // 计算世界空间中的片段位置
    FragPos = vec3(uModel * vec4(aPosition, 1.0));
    
    // 计算法线矩阵并转换法线
    Normal = mat3(transpose(inverse(uModel))) * aNormal;
    
    // 传递纹理坐标
    TexCoords = aTexCoords;
    
    // 计算裁剪空间位置
    gl_Position = uProjection * uView * vec4(FragPos, 1.0);
}
