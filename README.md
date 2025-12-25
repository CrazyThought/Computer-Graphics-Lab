# 计算机图形学实验框架

## 项目概述

本项目是一个基于OpenGL的计算机图形学实验框架，用于学习和实践计算机图形学的基本概念和技术。该框架采用模块化设计，包含了窗口管理、渲染器、着色器系统、几何图形生成、材质和光照、相机控制、输入处理和时间管理等核心功能。

## 项目结构

```
computer-graphics/
├── src/                # 源代码目录
│   ├── core/           # 核心渲染模块
│   ├── math/           # 数学库
│   ├── geometry/       # 几何图形
│   ├── material/       # 材质和光照
│   └── utils/          # 工具类
├── include/            # 头文件目录
│   ├── core/           # 对应src/core的头文件
│   ├── math/           # 对应src/math的头文件
│   ├── geometry/       # 对应src/geometry的头文件
│   ├── material/       # 对应src/material的头文件
│   └── utils/          # 对应src/utils的头文件
├── shaders/            # Shader文件
├── resources/          # 资源文件
│   ├── models/         # 3D模型文件
│   ├── textures/       # 纹理图片
│   └── materials/      # 材质配置
├── examples/           # 示例代码
├── tests/              # 测试代码
├── third_party/        # 第三方库
│   └── stb/           # stb_image头文件
├── CMakeLists.txt      # CMake配置
└── README.md           # 项目说明
```

## 核心模块

### Core模块
- **Application**：应用程序入口，管理整个渲染流程
- **Window**：基于GLFW的窗口管理
- **Renderer**：OpenGL渲染上下文管理
- **Shader**：Shader程序的编译、链接和使用

### Math模块
- **Vector3**：三维向量运算
- **Matrix4**：4x4矩阵运算
- **Transform**：封装平移、旋转、缩放等变换操作

### Geometry模块
- **Mesh**：网格模型
- **Primitive**：基础图元（三角形、四边形、立方体、球体等）
- **Model**：加载外部模型文件（如.obj格式）

### Material模块
- **Material**：材质属性管理
- **Light**：光源系统（方向光、点光源、聚光灯）
- **Texture**：纹理加载和管理

### Utils模块
- **Camera**：相机控制（透视投影、正交投影）
- **Input**：键盘和鼠标输入处理
- **Timer**：时间管理和帧率计算

## 依赖库

- **GLFW**：窗口管理和输入处理
- **GLEW**：OpenGL扩展加载
- **GLM**：数学库（可选，本框架已实现基础数学功能）
- **Assimp**：模型加载
- **stb_image**：纹理加载

## 构建和运行

### 构建项目

1. 创建构建目录
```bash
mkdir build
cd build
```

2. 运行CMake配置
```bash
cmake ..
```

3. 编译项目
```bash
make
```

### 运行示例

```bash
./bin/example1_basic_rendering
```

## 示例代码

### Example 1: Basic Rendering

该示例展示了如何使用框架渲染一个旋转的立方体，包括：
- 窗口创建和初始化
- 着色器加载和使用
- 几何图形生成
- 相机控制
- 输入处理
- 光照设置

## 实验指导

1. **基础渲染**：修改示例代码，尝试渲染不同的几何图元（球体、圆柱体等）
2. **变换操作**：实现平移、旋转、缩放变换，观察物体的运动效果
3. **材质和纹理**：添加纹理映射，实现不同的材质效果
4. **光照效果**：尝试不同类型的光源，观察光照对物体的影响
5. **相机控制**：实现不同的相机控制方式，如第一人称视角
6. **模型加载**：尝试加载外部3D模型文件

## 开发环境

- **操作系统**：Windows、Linux、macOS
- **编译器**：GCC、Clang、MSVC
- **构建工具**：CMake 3.10+
- **OpenGL版本**：3.3+

## 学习资源

- [OpenGL Tutorial](https://learnopengl.com/)
- [Computer Graphics: Principles and Practice](https://www.amazon.com/Computer-Graphics-Principles-Practice-3rd/dp/0321399528)
- [Real-Time Rendering](https://www.amazon.com/Real-Time-Rendering-Third-Tomas-Akenine-Möller/dp/1568814240)

## 许可证

本项目采用MIT许可证，可自由使用和修改。

## 作者

计算机图形学实验框架 - 用于学习和实践计算机图形学
