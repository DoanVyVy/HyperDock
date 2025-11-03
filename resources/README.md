# HyperDock Resources

This directory contains resources used by HyperDock.

## Directory Structure

- `icons/` - Application icons and UI assets
- `shaders/` - HLSL shader files for visual effects

## Icons

Icons are loaded from installed applications at runtime. This directory can contain:

- Default/fallback icons
- UI icons (settings, close, minimize, etc.)
- Custom theme assets

Supported formats:
- `.ico` - Windows icon format
- `.png` - Texture format

## Shaders

HLSL shaders for DirectX 11 effects:

- `blur.hlsl` - Gaussian blur effect
- `glow.hlsl` - Glow/bloom effect
- `shadow.hlsl` - Drop shadow rendering

Shaders are compiled at runtime or can be pre-compiled for release builds.

## Usage

Resources are automatically copied to the build output directory during compilation. The application loads them from the `resources/` subdirectory relative to the executable.

## Adding New Resources

1. Place files in the appropriate subdirectory
2. CMake will automatically copy them to the build output
3. Reference them in code using relative paths

Example:
```cpp
std::string iconPath = "resources/icons/default.png";
```
