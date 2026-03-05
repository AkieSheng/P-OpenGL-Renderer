# OpenGLRenderer

Lightweight OpenGL renderer demo written in C++.

Features:

- OpenGL resource abstraction (Shader / VAO / VBO / Texture)
- Phong lighting
- Shadow Mapping
- Instanced Rendering
- RAII GPU resource management
- OpenGL Debug Callback
- RenderDoc debugging support

---

# Project Structure

```
OpenGLRenderer
│
├─ src            # source code
├─ assets         # shaders / textures
├─ vendor         # third-party libraries
│  ├─ glfw
│  ├─ glm
│  ├─ stb
│  └─ glad
```

---

# Dependencies

This project uses:

- GLFW
- GLAD
- GLM
- stb_image

GLFW / GLM / stb are included as **git submodules**.

---

# Clone Project

Clone the repository with submodules:

```bash
git clone --recurse-submodules <repo-url>
```

If you already cloned:

```bash
git submodule update --init --recursive
```

---

# Build GLFW (required once)

GLFW is compiled locally.

```bash
cmake -S vendor/glfw -B vendor/glfw/build -D GLFW_BUILD_EXAMPLES=OFF -D GLFW_BUILD_TESTS=OFF -D GLFW_BUILD_DOCS=OFF -D BUILD_SHARED_LIBS=OFF
cmake --build vendor/glfw/build --config Release
cmake --build vendor/glfw/build --config Debug
```

This generates:

```
vendor/glfw/build/src/Release/glfw3.lib
vendor/glfw/build/src/Debug/glfw3.lib
```

---

# Build Project

1. Open `OpenGLRenderer.sln` in Visual Studio
2. Select `Debug` or `Release`
3. Build and run

---

# Assets

Shaders are located in:

```
assets/shaders
```

Textures (optional):

```
assets/textures
```

---

# Debugging

The project supports:

- OpenGL Debug Callback
- RenderDoc frame capture

---

# License

For educational purposes.