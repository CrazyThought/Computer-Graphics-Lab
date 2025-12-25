#ifndef VECTOR3_H
#define VECTOR3_H

#include <iostream>
#include <cmath>

namespace cg {

class Vector3 {
public:
    float x, y, z;
    
    // 构造函数
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    explicit Vector3(float scalar) : x(scalar), y(scalar), z(scalar) {}
    
    // 基本运算
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(const Vector3& other) const;
    Vector3 operator/(const Vector3& other) const;
    
    // 标量运算
    Vector3 operator+(float scalar) const;
    Vector3 operator-(float scalar) const;
    Vector3 operator*(float scalar) const;
    Vector3 operator/(float scalar) const;
    
    // 复合赋值运算
    Vector3& operator+=(const Vector3& other);
    Vector3& operator-=(const Vector3& other);
    Vector3& operator*=(const Vector3& other);
    Vector3& operator/=(const Vector3& other);
    
    Vector3& operator+=(float scalar);
    Vector3& operator-=(float scalar);
    Vector3& operator*=(float scalar);
    Vector3& operator/=(float scalar);
    
    // 一元运算符
    Vector3 operator-() const;
    
    // 比较运算符
    bool operator==(const Vector3& other) const;
    bool operator!=(const Vector3& other) const;
    
    // 向量长度
    float length() const;
    float lengthSquared() const;
    
    // 归一化
    Vector3 normalized() const;
    void normalize();
    
    // 点积
    static float dot(const Vector3& a, const Vector3& b);
    float dot(const Vector3& other) const;
    
    // 叉积
    static Vector3 cross(const Vector3& a, const Vector3& b);
    Vector3 cross(const Vector3& other) const;
    
    // 距离
    static float distance(const Vector3& a, const Vector3& b);
    float distance(const Vector3& other) const;
    
    // 线性插值
    static Vector3 lerp(const Vector3& a, const Vector3& b, float t);
    
    // 反射向量
    static Vector3 reflect(const Vector3& incident, const Vector3& normal);
    
    // 折射向量
    static Vector3 refract(const Vector3& incident, const Vector3& normal, float eta);
    
    // 输出流
    friend std::ostream& operator<<(std::ostream& os, const Vector3& vec);
    
    // 静态常量
    static const Vector3 zero;
    static const Vector3 one;
    static const Vector3 up;
    static const Vector3 down;
    static const Vector3 left;
    static const Vector3 right;
    static const Vector3 forward;
    static const Vector3 backward;
};

// 标量乘法交换律
Vector3 operator*(float scalar, const Vector3& vec);

} // namespace cg

#endif // VECTOR3_H
