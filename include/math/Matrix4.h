#ifndef MATRIX4_H
#define MATRIX4_H

#include "math/Vector3.h"
#include <iostream>
#include <array>

namespace cg {

class Matrix4 {
public:
    // 构造函数
    Matrix4();
    explicit Matrix4(float diagonal);
    Matrix4(const std::array<float, 16>& elements);
    Matrix4(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33
    );
    
    // 访问元素
    float& operator()(int row, int col);
    const float& operator()(int row, int col) const;
    float& operator[](int index);
    const float& operator[](int index) const;
    
    // 矩阵乘法
    Matrix4 operator*(const Matrix4& other) const;
    Matrix4& operator*=(const Matrix4& other);
    
    // 矩阵与向量乘法
    Vector3 operator*(const Vector3& vec) const;
    
    // 比较运算符
    bool operator==(const Matrix4& other) const;
    bool operator!=(const Matrix4& other) const;
    
    // 矩阵转置
    Matrix4 transposed() const;
    void transpose();
    
    // 矩阵逆
    Matrix4 inverted() const;
    bool inverse();
    
    // 矩阵行列式
    float determinant() const;
    
    // 获取元素数组
    const float* data() const;
    float* data();
    
    // 特殊矩阵
    static Matrix4 identity();
    static Matrix4 zero();
    
    // 变换矩阵
    static Matrix4 translation(const Vector3& translation);
    static Matrix4 rotation(float angle, const Vector3& axis);
    static Matrix4 scale(const Vector3& scale);
    
    // 投影矩阵
    static Matrix4 orthographic(float left, float right, float bottom, float top, float near, float far);
    static Matrix4 perspective(float fov, float aspect, float near, float far);
    
    // 视图矩阵
    static Matrix4 lookAt(const Vector3& eye, const Vector3& center, const Vector3& up);
    
    // 输出流
    friend std::ostream& operator<<(std::ostream& os, const Matrix4& mat);
    
private:
    std::array<float, 16> m_elements;
};

} // namespace cg

#endif // MATRIX4_H
