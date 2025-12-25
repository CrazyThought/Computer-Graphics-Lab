#include "math/Vector3.h"

namespace cg {

// 静态常量定义
const Vector3 Vector3::zero(0.0f, 0.0f, 0.0f);
const Vector3 Vector3::one(1.0f, 1.0f, 1.0f);
const Vector3 Vector3::up(0.0f, 1.0f, 0.0f);
const Vector3 Vector3::down(0.0f, -1.0f, 0.0f);
const Vector3 Vector3::left(-1.0f, 0.0f, 0.0f);
const Vector3 Vector3::right(1.0f, 0.0f, 0.0f);
const Vector3 Vector3::forward(0.0f, 0.0f, -1.0f);
const Vector3 Vector3::backward(0.0f, 0.0f, 1.0f);

// 基本运算
Vector3 Vector3::operator+(const Vector3& other) const {
    return Vector3(x + other.x, y + other.y, z + other.z);
}

Vector3 Vector3::operator-(const Vector3& other) const {
    return Vector3(x - other.x, y - other.y, z - other.z);
}

Vector3 Vector3::operator*(const Vector3& other) const {
    return Vector3(x * other.x, y * other.y, z * other.z);
}

Vector3 Vector3::operator/(const Vector3& other) const {
    return Vector3(x / other.x, y / other.y, z / other.z);
}

// 标量运算
Vector3 Vector3::operator+(float scalar) const {
    return Vector3(x + scalar, y + scalar, z + scalar);
}

Vector3 Vector3::operator-(float scalar) const {
    return Vector3(x - scalar, y - scalar, z - scalar);
}

Vector3 Vector3::operator*(float scalar) const {
    return Vector3(x * scalar, y * scalar, z * scalar);
}

Vector3 Vector3::operator/(float scalar) const {
    float invScalar = 1.0f / scalar;
    return Vector3(x * invScalar, y * invScalar, z * invScalar);
}

// 复合赋值运算
Vector3& Vector3::operator+=(const Vector3& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

Vector3& Vector3::operator-=(const Vector3& other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

Vector3& Vector3::operator*=(const Vector3& other) {
    x *= other.x;
    y *= other.y;
    z *= other.z;
    return *this;
}

Vector3& Vector3::operator/=(const Vector3& other) {
    x /= other.x;
    y /= other.y;
    z /= other.z;
    return *this;
}

Vector3& Vector3::operator+=(float scalar) {
    x += scalar;
    y += scalar;
    z += scalar;
    return *this;
}

Vector3& Vector3::operator-=(float scalar) {
    x -= scalar;
    y -= scalar;
    z -= scalar;
    return *this;
}

Vector3& Vector3::operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
}

Vector3& Vector3::operator/=(float scalar) {
    float invScalar = 1.0f / scalar;
    x *= invScalar;
    y *= invScalar;
    z *= invScalar;
    return *this;
}

// 一元运算符
Vector3 Vector3::operator-() const {
    return Vector3(-x, -y, -z);
}

// 比较运算符
bool Vector3::operator==(const Vector3& other) const {
    return x == other.x && y == other.y && z == other.z;
}

bool Vector3::operator!=(const Vector3& other) const {
    return !(*this == other);
}

// 向量长度
float Vector3::length() const {
    return std::sqrt(x * x + y * y + z * z);
}

float Vector3::lengthSquared() const {
    return x * x + y * y + z * z;
}

// 归一化
Vector3 Vector3::normalized() const {
    float len = length();
    if (len > 0.0f) {
        return *this / len;
    }
    return *this;
}

void Vector3::normalize() {
    float len = length();
    if (len > 0.0f) {
        *this /= len;
    }
}

// 点积
float Vector3::dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

float Vector3::dot(const Vector3& other) const {
    return x * other.x + y * other.y + z * other.z;
}

// 叉积
Vector3 Vector3::cross(const Vector3& a, const Vector3& b) {
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

Vector3 Vector3::cross(const Vector3& other) const {
    return Vector3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

// 距离
float Vector3::distance(const Vector3& a, const Vector3& b) {
    return (a - b).length();
}

float Vector3::distance(const Vector3& other) const {
    return (*this - other).length();
}

// 线性插值
Vector3 Vector3::lerp(const Vector3& a, const Vector3& b, float t) {
    // 确保t在[0, 1]范围内
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    return a + (b - a) * t;
}

// 反射向量
Vector3 Vector3::reflect(const Vector3& incident, const Vector3& normal) {
    // 入射向量应该是指向表面的，法线向量应该是单位向量
    float dotProduct = 2.0f * dot(incident, normal);
    return incident - normal * dotProduct;
}

// 折射向量
Vector3 Vector3::refract(const Vector3& incident, const Vector3& normal, float eta) {
    // eta是折射指数比（n1/n2）
    float dotProduct = dot(incident, normal);
    float k = 1.0f - eta * eta * (1.0f - dotProduct * dotProduct);
    if (k < 0.0f) {
        // 全反射，返回零向量
        return Vector3::zero;
    }
    return incident * eta - normal * (eta * dotProduct + std::sqrt(k));
}

// 标量乘法交换律
Vector3 operator*(float scalar, const Vector3& vec) {
    return vec * scalar;
}

// 输出流
std::ostream& operator<<(std::ostream& os, const Vector3& vec) {
    os << "Vector3(" << vec.x << ", " << vec.y << ", " << vec.z << ")";
    return os;
}

} // namespace cg
