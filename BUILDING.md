# Building HyperDock

This guide will help you build HyperDock from source on Windows.

## Prerequisites

Before building HyperDock, ensure you have the following installed:

### Required Software

1. **Visual Studio 2022** (or later)
   - Install the "Desktop development with C++" workload
   - Make sure to include:
     - MSVC v143 or later
     - Windows 10 SDK (10.0.19041.0 or later)
     - C++ CMake tools for Windows

2. **CMake 3.20 or higher**
   - Download from [cmake.org](https://cmake.org/download/)
   - Or install via Visual Studio Installer

3. **Git**
   - Download from [git-scm.com](https://git-scm.com/)

### Platform Requirements

- **Operating System**: Windows 10 (version 1909 or later) or Windows 11
- **Graphics**: DirectX 11 compatible GPU
- **RAM**: 4 GB minimum, 8 GB recommended

## Getting the Source Code

```bash
# Clone the repository
git clone https://github.com/yourusername/HyperDock.git
cd HyperDock

# Initialize and update submodules (ImGui)
git submodule update --init --recursive
```

## Building with Visual Studio 2022

### Option 1: Using CMake GUI

1. Open CMake GUI
2. Set "Where is the source code" to the HyperDock directory
3. Set "Where to build the binaries" to `HyperDock/build`
4. Click "Configure" and select "Visual Studio 17 2022" as the generator
5. Click "Generate"
6. Click "Open Project" to open the solution in Visual Studio
7. Build the solution (F7) or right-click HyperDock project → Build

### Option 2: Using Command Line

```bash
# Create build directory
mkdir build
cd build

# Generate Visual Studio solution
cmake ..

# Build (Debug)
cmake --build . --config Debug

# Build (Release)
cmake --build . --config Release
```

### Option 3: Using Visual Studio's CMake Support

1. Open Visual Studio 2022
2. File → Open → Folder... → Select HyperDock directory
3. Visual Studio will automatically detect CMakeLists.txt
4. Select build configuration (Debug/Release) from the toolbar
5. Build → Build All (Ctrl+Shift+B)

## Running HyperDock

After building, the executable will be located at:

- **Debug**: `build/bin/Debug/HyperDock.exe`
- **Release**: `build/bin/Release/HyperDock.exe`

Run the executable directly, or from Visual Studio using F5 (Debug) or Ctrl+F5 (Run without debugging).

## Project Structure

```
HyperDock/
├── CMakeLists.txt          # Main CMake configuration
├── src/                    # Source files (.cpp)
│   ├── main.cpp
│   ├── Application.cpp
│   ├── Window.cpp
│   ├── Renderer.cpp
│   ├── DockManager.cpp
│   └── AppIcon.cpp
├── include/HyperDock/      # Header files (.h)
│   ├── Common.h
│   ├── Application.h
│   ├── Window.h
│   ├── Renderer.h
│   ├── DockManager.h
│   └── AppIcon.h
├── external/               # External dependencies
│   └── imgui/             # Dear ImGui (submodule)
├── resources/             # Resources (icons, shaders)
│   ├── icons/
│   └── shaders/
└── build/                 # Build output (generated)
```

## Troubleshooting

### CMake Can't Find Visual Studio

Make sure you have Visual Studio 2022 installed with the C++ desktop development workload. You can specify the generator manually:

```bash
cmake -G "Visual Studio 17 2022" ..
```

### Missing Windows SDK

Install Windows 10 SDK through Visual Studio Installer:
1. Open Visual Studio Installer
2. Modify your Visual Studio installation
3. Under "Individual Components", search for "Windows 10 SDK"
4. Select and install the latest version

### ImGui Submodule Not Found

If you see errors about missing ImGui files, initialize the submodules:

```bash
git submodule update --init --recursive
```

### DirectX 11 Errors

Make sure you have:
- Latest graphics drivers installed
- DirectX 11 compatible GPU
- Windows 10 SDK installed

### Build Errors Related to C++20

Ensure your compiler supports C++20. Visual Studio 2022 fully supports C++20. If using an older version, upgrade to Visual Studio 2022.

## Development Tips

### Code Style

- Use C++20 features where appropriate
- Follow modern C++ best practices
- Use smart pointers (std::unique_ptr, std::shared_ptr)
- Namespace everything under `HyperDock`

### Debugging

1. Set HyperDock as startup project in Visual Studio
2. Use F5 to start debugging
3. Set breakpoints as needed
4. Check Output window for debug messages (OutputDebugString)

### Hot Reload

For faster iteration:
1. Build in Debug mode
2. Use Edit and Continue (Visual Studio feature)
3. Modify code while debugging without rebuilding

## Contributing

When contributing code:

1. Follow the existing code style
2. Test your changes thoroughly
3. Update documentation if needed
4. Submit a pull request with clear description

## Additional Resources

- [CMake Documentation](https://cmake.org/documentation/)
- [Dear ImGui Documentation](https://github.com/ocornut/imgui)
- [DirectX 11 Programming Guide](https://docs.microsoft.com/en-us/windows/win32/direct3d11/dx-graphics-overviews)
- [Modern C++ Guidelines](https://isocpp.github.io/CppCoreGuidelines/)

## License

MIT License - See LICENSE file for details
