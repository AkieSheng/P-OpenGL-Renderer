
# OpenGL Renderer Demo

一个基于 **C++ / OpenGL** 实现的轻量级实时渲染器示例项目，实现了基础图形渲染框架、实时光照、阴影映射以及实例化渲染等常见图形技术。

该项目主要用于学习和实践 **现代 OpenGL 渲染管线**，并探索图形客户端中常见的渲染架构与性能优化方法。

---

# 项目截图

- Shadow Mapping 演示

![Shadow Demo](assets/demo/0.png)
![Shadow Demo](assets/demo/1.png)

- Instanced Rendering 大规模实例场景

![Instanced Demo](assets/demo/2.png)
![Instanced Demo](assets/demo/3.png)

---

# 技术特性

## 渲染架构

- 封装 OpenGL 渲染资源
  - Shader
  - Vertex Array (VAO)
  - Vertex Buffer (VBO)
  - Index Buffer (IBO)
  - Texture

- 实现基础 **Shader 加载与编译管理**
- 使用 **RAII** 管理 GPU 资源生命周期
- 支持模块化 Demo 切换

---

## 实时光照

实现 **Phong 光照模型**

光照计算包括：

- Ambient
- Diffuse
- Specular

支持：

- 法线计算
- 相机空间观察向量
- 多 Pass 渲染

---

## 阴影映射（Shadow Mapping）

实现经典的 **Shadow Mapping 阴影算法**

渲染流程：

1️⃣ **Depth Pass**

从光源视角渲染场景深度

生成 **Shadow Map**

2️⃣ **Lighting Pass**

在光照计算时：

- 将片元位置转换到光源空间
- 采样 Shadow Map 判断是否被遮挡

---

## 阴影优化

为了改善阴影质量，实现了：

- **Depth Bias**
  - 减少 self-shadowing（Shadow Acne）

- **PCF（Percentage-Closer Filtering）**
  - 3×3 深度采样
  - 降低阴影边缘锯齿

---

## Instanced Rendering

实现 **实例化渲染**

技术点：

- Instance Buffer
- `glVertexAttribDivisor`
- `glDrawElementsInstanced`

用于批量渲染大量物体。

实例数据以 **model matrix** 形式上传到 GPU。

渲染特点：

- 将多个 draw call 合并为一次实例化绘制
- 支持 **万级物体实例场景**

---

## 调试与分析

项目启用了：

- **OpenGL Debug Callback**
  - 实时捕获 OpenGL 错误与警告

- **RenderDoc**
  - 抓帧分析渲染流程
  - 检查 FBO / Shadow Map / Draw Call

---

# 项目结构

```

OpenGL_Renderer
│
├── src
│
├── core
│   ├── Application
│   ├── Window
│
├── renderer
│   ├── Shader
│   ├── VertexArray
│   ├── VertexBuffer
│   ├── IndexBuffer
│   ├── Texture
│
├── scene
│   └── Camera
│
├── demos
│   ├── ShadowDemo
│   └── InstancingDemo
│
├── assets
│   ├── shaders
│   └── textures
│
└── vendor
├── glfw
├── glad
├── stb

```

说明：

- `renderer`：封装 OpenGL 渲染资源
- `scene`：摄像机与场景管理
- `demos`：不同渲染技术示例
- `assets`：Shader 与纹理资源
- `vendor`：第三方库

---

# 运行效果

项目包含两个演示场景：

### Shadow Mapping Demo

- 实现实时动态阴影
- 包含 Depth Pass 与 Lighting Pass
- 支持 PCF 阴影滤波

按键：

```

1  切换到 Shadow Demo

```

---

### Instancing Rendering Demo

渲染大规模实例化场景：

- 使用 Instance Buffer
- 单次 Draw Call 渲染大量物体

按键：

```

2  切换到 Instancing Demo

```

---

# 编译与运行

## 环境要求

- Windows
- Visual Studio 2022
- OpenGL 3.3+

依赖库：

- GLFW
- GLAD
- stb_image
- GLM

---

## 获取项目

```

git clone [https://github.com/AkieSheng/OpenGL\_Renderer.git](https://github.com/AkieSheng/OpenGL\_Renderer.git)

```

---

## 打开工程

使用 **Visual Studio 2022**

打开：

```

OpenGL_Renderer.sln

```

---

## 编译

选择：

```

x64 / Debug

```

然后：

```

Ctrl + F5

```

即可运行。

---

# 控制说明

```

W A S D   相机移动
鼠标      控制视角
F1        显示/隐藏鼠标

1         Shadow Mapping Demo
2         Instancing Demo

```

---

# 项目用途

该项目主要用于实践以下图形技术：

- OpenGL 渲染管线
- Shader 编程
- Shadow Mapping
- Instanced Rendering
- GPU 资源管理
- 图形调试工具使用

# License

仅用于学习与个人项目展示。