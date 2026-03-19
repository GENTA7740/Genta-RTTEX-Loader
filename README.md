# 🧩 RTTEX Loader

RTTEX Loader is a utility/module designed to read, decode, and display .rttex (Render Texture) files, which are commonly used in certain games (such as Growtopia and its derivatives). This loader is built to be lightweight, flexible, and easy to integrate into custom engines as well as debugging tools like ImGui.

---
✨ This repository for educational purposes!
---

## ✨ Specification

* 📦 Load file `.rttex`
* 🔓 Decode compressed texture (using zlib)
* 🎮 Renderer: SDL Renderer with OpenGL 3.0
* 🔍 Debug viewer (ImGui texture inspector)
* ⚡ Lightweight & fast (I Hope, LOL!)
* 👾 Written on C++ language

---

## 📁 RTTEX Struct

`.rttex` commonly have these structure:

| Field       | Description                    |
| ----------- | ------------------------------ |
| Height      | Height of texture                 |
| Width       | Width of texture                  |
| Format      | Pixel format (probably GL_UNSIGNED_BYTE , or GL_UNSIGNED_SHORT_5_6_5, GL_UNSIGNED_SHORT_4_4_4_4, or RT_FORMAT_EMBEDDED_FILE for jpgs, etc)      |
| originalHeight   | Original height of texture |
| originalWidth Size | Original width of texture          |
| bUsesAlpha    | Determine if the texture will have 3 or 4 channels (RGB or RGBA)    |
| bAlreadyCompressed        | if 1, it means we don't require additional compression        |
| reservedFlags[2] | Seth says to keep struct packed right.... |
| mipmapCount | Count of mipmaps that texture use |
| reserved[16] | Don't know what is this... |
| pixelDatas | The main texture data |

---

## ⚙️ How it work?

1. Read file `.rttex`
2. Parse header (width, height, format, etc)
3. Decompress data (Get the zlib yourself using vcpkg)
4. Convert to buffer pixel (RGBA8)
5. Upload to GPU

---

## 🚀 Example Usage

```cpp
#include <engine/engine.h>

extern std::unique_ptr<GentaEngine> g_engine;
if (auto pTexture = g_engine -> LoadTextureFromFile(selectedPath); pTexture) {
    LOG_DEBUG_F("{} Loaded, with size: {} x {}.\n", pTexture->m_label, pTexture->m_rttexHeader.width, pTexture->m_rttexHeader.height);
}
```

---


# 🧩 Adding a New Screen (Hello World Example)

This guide explains how to add a new screen to the system using `ImGui` and `GentaEngine`.

---

### 1. Add Declaration in Header

Open the file: ```Screens.h```


Add a new function declaration inside the `Screens` class:

```cpp
static void OnHelloWorld(class GentaEngine* pEngine);
```
> Note:
> The parameters are flexible, but it is recommended to pass a GentaEngine pointer to stay consistent with the existing architecture.


### 2. Implement the Function in Source File
Open the file: ```Screens.cpp```

Add the function implementation:

```cpp
void Screens::OnHelloWorld(GentaEngine* pEngine)
{
    ImGui::Text("Hello, world!");
}
```

> Make sure the function is properly scoped with Screens:: to match the header declaration.

### 3. Register the Screen
Still in: ```Screens.cpp```
```cpp
void InitOnce(GentaEngine* pEngine)
```

Register the new screen by adding:

```cpp
this->AddScreen("Hello World!", Screens::OnHelloWorld, pEngine);
```

### 4. Result
After completing the steps above:

A new screen named "Hello World!" will appear in the system

When opened, it will display:

![Add Screen Example](img/AddScreen_example.png)

---

### 💡 Best Practices

* Use the On prefix for screen functions (e.g., OnSettings, OnInspector) for consistency
* Avoid placing heavy logic directly inside UI functions — delegate to engine/modules when needed
* Ensure each screen is registered only once (typically inside InitOnce)
---


## 🛠️ Dependencies

* zlib
* ImGui
* SDL
* OpenGL 3.0


## 🙏 Credits

* Official Proton SDK: https://github.com/SethRobinson/proton
* ImGui: https://github.com/ocornut/imgui
* Zlib: https://github.com/madler/zlib
* Boost: https://github.com/boostorg/boost
* FontAwesome: https://fontawesome.com

---

## 📬 Contact

If thou found a bug, feel free to:

* Open issue
* Pull request are welcome!

---

## ⭐ Support

* ⭐ Star repo
* 🍴 Fork & contribute

---
