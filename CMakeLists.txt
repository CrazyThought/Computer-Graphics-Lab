cmake_minimum_required(VERSION 3.14)
project(ComputerGraphics VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin)
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 使用FetchContent来下载和构建第三方库
include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "")
set(GLFW_BUILD_TESTS OFF CACHE BOOL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "")
FetchContent_MakeAvailable(glfw)

# GLEW
FetchContent_Declare(
    glew
    GIT_REPOSITORY https://github.com/nigels-com/glew.git
    GIT_TAG glew-2.2.0
)
set(glew-cmake_BUILD_SHARED OFF CACHE BOOL "")
set(glew-cmake_BUILD_STATIC ON CACHE BOOL "")
FetchContent_MakeAvailable(glew)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 0.9.9.8
)
set(GLM_TEST_ENABLE OFF CACHE BOOL "")
FetchContent_MakeAvailable(glm)

# Assimp
FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.3.1
)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "")
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "")
FetchContent_MakeAvailable(assimp)

# STB_IMAGE (通常通过头文件包含)
include_directories(${PROJECT_SOURCE_DIR}/third_party/stb)

# 收集源代码
file(GLOB_RECURSE CORE_SOURCES ${PROJECT_SOURCE_DIR}/src/core/*.cpp)
file(GLOB_RECURSE MATH_SOURCES ${PROJECT_SOURCE_DIR}/src/math/*.cpp)
file(GLOB_RECURSE GEOMETRY_SOURCES ${PROJECT_SOURCE_DIR}/src/geometry/*.cpp)
file(GLOB_RECURSE MATERIAL_SOURCES ${PROJECT_SOURCE_DIR}/src/material/*.cpp)
file(GLOB_RECURSE UTILS_SOURCES ${PROJECT_SOURCE_DIR}/src/utils/*.cpp)

# 创建核心库
add_library(cg_core STATIC ${CORE_SOURCES})
add_library(cg_math STATIC ${MATH_SOURCES})
add_library(cg_geometry STATIC ${GEOMETRY_SOURCES})
add_library(cg_material STATIC ${MATERIAL_SOURCES})
add_library(cg_utils STATIC ${UTILS_SOURCES})

# 链接依赖库
target_link_libraries(cg_core PRIVATE glfw libglew_static)
target_link_libraries(cg_geometry PRIVATE cg_math assimp::assimp)
target_link_libraries(cg_material PRIVATE cg_math)
target_link_libraries(cg_utils PRIVATE cg_math glfw)

# 创建示例程序
file(GLOB EXAMPLE_SOURCES ${PROJECT_SOURCE_DIR}/examples/*.cpp)
foreach(EXAMPLE_SOURCE ${EXAMPLE_SOURCES})
    get_filename_component(EXAMPLE_NAME ${EXAMPLE_SOURCE} NAME_WE)
    add_executable(${EXAMPLE_NAME} ${EXAMPLE_SOURCE})
    target_link_libraries(${EXAMPLE_NAME} PRIVATE 
        cg_core 
        cg_math 
        cg_geometry 
        cg_material 
        cg_utils
    )
endforeach()

# 复制shader文件到输出目录
file(COPY ${PROJECT_SOURCE_DIR}/shaders DESTINATION ${PROJECT_BINARY_DIR})

# 复制资源文件到输出目录
file(COPY ${PROJECT_SOURCE_DIR}/resources DESTINATION ${PROJECT_BINARY_DIR})

# 启用测试（可选）
enable_testing()
file(GLOB TEST_SOURCES ${PROJECT_SOURCE_DIR}/tests/*.cpp)
foreach(TEST_SOURCE ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_SOURCE})
    target_link_libraries(${TEST_NAME} PRIVATE 
        cg_core 
        cg_math 
        cg_geometry 
        cg_material 
        cg_utils
    )
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()
