#include "math/Matrix4.h"
#include <cmath>
#include <cassert>

namespace cg {

Matrix4::Matrix4() : m_elements{0.0f} {
    // 默认构造函数创建零矩阵
}

Matrix4::Matrix4(float diagonal) : m_elements{0.0f} {
    // 创建对角矩阵
    m_elements[0] = diagonal;
    m_elements[5] = diagonal;
    m_elements[10] = diagonal;
    m_elements[15] = diagonal;
}

Matrix4::Matrix4(const std::array<float, 16>& elements) : m_elements(elements) {
    // 从数组创建矩阵
}

Matrix4::Matrix4(
    float m00, float m01, float m02, float m03,
    float m10, float m11, float m12, float m13,
    float m20, float m21, float m22, float m23,
    float m30, float m31, float m32, float m33
) {
    m_elements[0] = m00;
    m_elements[1] = m01;
    m_elements[2] = m02;
    m_elements[3] = m03;
    m_elements[4] = m10;
    m_elements[5] = m11;
    m_elements[6] = m12;
    m_elements[7] = m13;
    m_elements[8] = m20;
    m_elements[9] = m21;
    m_elements[10] = m22;
    m_elements[11] = m23;
    m_elements[12] = m30;
    m_elements[13] = m31;
    m_elements[14] = m32;
    m_elements[15] = m33;
}

float& Matrix4::operator()(int row, int col) {
    assert(row >= 0 && row < 4 && col >= 0 && col < 4);
    return m_elements[row * 4 + col];
}

const float& Matrix4::operator()(int row, int col) const {
    assert(row >= 0 && row < 4 && col >= 0 && col < 4);
    return m_elements[row * 4 + col];
}

float& Matrix4::operator[](int index) {
    assert(index >= 0 && index < 16);
    return m_elements[index];
}

const float& Matrix4::operator[](int index) const {
    assert(index >= 0 && index < 16);
    return m_elements[index];
}

Matrix4 Matrix4::operator*(const Matrix4& other) const {
    Matrix4 result;
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += (*this)(row, k) * other(k, col);
            }
            result(row, col) = sum;
        }
    }
    
    return result;
}

Matrix4& Matrix4::operator*=(const Matrix4& other) {
    *this = *this * other;
    return *this;
}

Vector3 Matrix4::operator*(const Vector3& vec) const {
    return Vector3(
        m_elements[0] * vec.x + m_elements[1] * vec.y + m_elements[2] * vec.z + m_elements[3],
        m_elements[4] * vec.x + m_elements[5] * vec.y + m_elements[6] * vec.z + m_elements[7],
        m_elements[8] * vec.x + m_elements[9] * vec.y + m_elements[10] * vec.z + m_elements[11]
    );
}

bool Matrix4::operator==(const Matrix4& other) const {
    for (int i = 0; i < 16; ++i) {
        if (m_elements[i] != other.m_elements[i]) {
            return false;
        }
    }
    return true;
}

bool Matrix4::operator!=(const Matrix4& other) const {
    return !(*this == other);
}

Matrix4 Matrix4::transposed() const {
    Matrix4 result;
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            result(row, col) = (*this)(col, row);
        }
    }
    
    return result;
}

void Matrix4::transpose() {
    *this = transposed();
}

float Matrix4::determinant() const {
    // 计算4x4矩阵行列式
    float det = 0.0f;
    det += m_elements[0] * (m_elements[5] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
                          - m_elements[6] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
                          + m_elements[7] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13]));
    det -= m_elements[1] * (m_elements[4] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
                          - m_elements[6] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
                          + m_elements[7] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12]));
    det += m_elements[2] * (m_elements[4] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
                          - m_elements[5] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
                          + m_elements[7] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12]));
    det -= m_elements[3] * (m_elements[4] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13])
                          - m_elements[5] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12])
                          + m_elements[6] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12]));
    
    return det;
}

bool Matrix4::inverse() {
    // 计算4x4矩阵的逆矩阵
    float det = determinant();
    if (det == 0.0f) {
        return false; // 奇异矩阵，无法求逆
    }
    
    float invDet = 1.0f / det;
    Matrix4 result;
    
    // 计算伴随矩阵并乘以逆行列式
    result[0] = (m_elements[5] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
              - m_elements[6] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
              + m_elements[7] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13])) * invDet;
    
    result[1] = -(m_elements[1] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
               - m_elements[2] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
               + m_elements[3] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13])) * invDet;
    
    result[2] = (m_elements[1] * (m_elements[6] * m_elements[15] - m_elements[7] * m_elements[14])
              - m_elements[2] * (m_elements[5] * m_elements[15] - m_elements[7] * m_elements[13])
              + m_elements[3] * (m_elements[5] * m_elements[14] - m_elements[6] * m_elements[13])) * invDet;
    
    result[3] = -(m_elements[1] * (m_elements[6] * m_elements[11] - m_elements[7] * m_elements[10])
               - m_elements[2] * (m_elements[5] * m_elements[11] - m_elements[7] * m_elements[9])
               + m_elements[3] * (m_elements[5] * m_elements[10] - m_elements[6] * m_elements[9])) * invDet;
    
    result[4] = -(m_elements[4] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
               - m_elements[6] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
               + m_elements[7] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12])) * invDet;
    
    result[5] = (m_elements[0] * (m_elements[10] * m_elements[15] - m_elements[11] * m_elements[14])
              - m_elements[2] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
              + m_elements[3] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12])) * invDet;
    
    result[6] = -(m_elements[0] * (m_elements[6] * m_elements[15] - m_elements[7] * m_elements[14])
               - m_elements[2] * (m_elements[4] * m_elements[15] - m_elements[7] * m_elements[12])
               + m_elements[3] * (m_elements[4] * m_elements[14] - m_elements[6] * m_elements[12])) * invDet;
    
    result[7] = (m_elements[0] * (m_elements[6] * m_elements[11] - m_elements[7] * m_elements[10])
              - m_elements[2] * (m_elements[4] * m_elements[11] - m_elements[7] * m_elements[8])
              + m_elements[3] * (m_elements[4] * m_elements[10] - m_elements[6] * m_elements[8])) * invDet;
    
    result[8] = (m_elements[4] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
              - m_elements[5] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
              + m_elements[7] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12])) * invDet;
    
    result[9] = -(m_elements[0] * (m_elements[9] * m_elements[15] - m_elements[11] * m_elements[13])
               - m_elements[1] * (m_elements[8] * m_elements[15] - m_elements[11] * m_elements[12])
               + m_elements[3] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12])) * invDet;
    
    result[10] = (m_elements[0] * (m_elements[5] * m_elements[15] - m_elements[7] * m_elements[13])
               - m_elements[1] * (m_elements[4] * m_elements[15] - m_elements[7] * m_elements[12])
               + m_elements[3] * (m_elements[4] * m_elements[13] - m_elements[5] * m_elements[12])) * invDet;
    
    result[11] = -(m_elements[0] * (m_elements[5] * m_elements[11] - m_elements[7] * m_elements[9])
                - m_elements[1] * (m_elements[4] * m_elements[11] - m_elements[7] * m_elements[8])
                + m_elements[3] * (m_elements[4] * m_elements[9] - m_elements[5] * m_elements[8])) * invDet;
    
    result[12] = -(m_elements[4] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13])
                - m_elements[5] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12])
                + m_elements[6] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12])) * invDet;
    
    result[13] = (m_elements[0] * (m_elements[9] * m_elements[14] - m_elements[10] * m_elements[13])
               - m_elements[1] * (m_elements[8] * m_elements[14] - m_elements[10] * m_elements[12])
               + m_elements[2] * (m_elements[8] * m_elements[13] - m_elements[9] * m_elements[12])) * invDet;
    
    result[14] = -(m_elements[0] * (m_elements[5] * m_elements[14] - m_elements[6] * m_elements[13])
                - m_elements[1] * (m_elements[4] * m_elements[14] - m_elements[6] * m_elements[12])
                + m_elements[2] * (m_elements[4] * m_elements[13] - m_elements[5] * m_elements[12])) * invDet;
    
    result[15] = (m_elements[0] * (m_elements[5] * m_elements[10] - m_elements[6] * m_elements[9])
               - m_elements[1] * (m_elements[4] * m_elements[10] - m_elements[6] * m_elements[8])
               + m_elements[2] * (m_elements[4] * m_elements[9] - m_elements[5] * m_elements[8])) * invDet;
    
    *this = result;
    return true;
}

Matrix4 Matrix4::inverted() const {
    Matrix4 result = *this;
    result.inverse();
    return result;
}

const float* Matrix4::data() const {
    return m_elements.data();
}

float* Matrix4::data() {
    return m_elements.data();
}

Matrix4 Matrix4::identity() {
    return Matrix4(1.0f);
}

Matrix4 Matrix4::zero() {
    return Matrix4(0.0f);
}

Matrix4 Matrix4::translation(const Vector3& translation) {
    Matrix4 result = identity();
    result[3] = translation.x;
    result[7] = translation.y;
    result[11] = translation.z;
    return result;
}

Matrix4 Matrix4::rotation(float angle, const Vector3& axis) {
    // 轴角旋转矩阵
    Matrix4 result = identity();
    
    float rad = angle * M_PI / 180.0f;
    float c = std::cos(rad);
    float s = std::sin(rad);
    float oc = 1.0f - c;
    
    Vector3 normalizedAxis = axis.normalized();
    float x = normalizedAxis.x;
    float y = normalizedAxis.y;
    float z = normalizedAxis.z;
    
    result[0] = x * x * oc + c;
    result[1] = x * y * oc - z * s;
    result[2] = x * z * oc + y * s;
    
    result[4] = y * x * oc + z * s;
    result[5] = y * y * oc + c;
    result[6] = y * z * oc - x * s;
    
    result[8] = z * x * oc - y * s;
    result[9] = z * y * oc + x * s;
    result[10] = z * z * oc + c;
    
    return result;
}

Matrix4 Matrix4::scale(const Vector3& scale) {
    Matrix4 result = identity();
    result[0] = scale.x;
    result[5] = scale.y;
    result[10] = scale.z;
    return result;
}

Matrix4 Matrix4::orthographic(float left, float right, float bottom, float top, float near, float far) {
    // 正交投影矩阵
    Matrix4 result = identity();
    
    result[0] = 2.0f / (right - left);
    result[5] = 2.0f / (top - bottom);
    result[10] = -2.0f / (far - near);
    
    result[3] = -(right + left) / (right - left);
    result[7] = -(top + bottom) / (top - bottom);
    result[11] = -(far + near) / (far - near);
    
    return result;
}

Matrix4 Matrix4::perspective(float fov, float aspect, float near, float far) {
    // 透视投影矩阵
    Matrix4 result = zero();
    
    float rad = fov * M_PI / 180.0f;
    float tanHalfFov = std::tan(rad / 2.0f);
    
    result[0] = 1.0f / (aspect * tanHalfFov);
    result[5] = 1.0f / tanHalfFov;
    result[10] = -(far + near) / (far - near);
    result[11] = -1.0f;
    result[14] = -(2.0f * far * near) / (far - near);
    
    return result;
}

Matrix4 Matrix4::lookAt(const Vector3& eye, const Vector3& center, const Vector3& up) {
    // 视图矩阵
    Vector3 f = (center - eye).normalized();
    Vector3 s = Vector3::cross(f, up).normalized();
    Vector3 u = Vector3::cross(s, f);
    
    Matrix4 result = identity();
    result[0] = s.x;
    result[1] = u.x;
    result[2] = -f.x;
    result[3] = -Vector3::dot(s, eye);
    
    result[4] = s.y;
    result[5] = u.y;
    result[6] = -f.y;
    result[7] = -Vector3::dot(u, eye);
    
    result[8] = s.z;
    result[9] = u.z;
    result[10] = -f.z;
    result[11] = -Vector3::dot(f, eye);
    
    return result;
}

std::ostream& operator<<(std::ostream& os, const Matrix4& mat) {
    os << "Matrix4(" << std::endl;
    os << "  " << mat[0] <<