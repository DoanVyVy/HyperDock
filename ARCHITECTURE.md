# HyperDock Architecture

This document describes the architecture and design of HyperDock.

## Overview

HyperDock is a modern application dock for Windows, built with C++20, DirectX 11, and Dear ImGui. The architecture is designed to be modular, performant, and maintainable.

## Core Components

### 1. Application (`Application.h/cpp`)

The main application class that orchestrates the entire system.

**Responsibilities:**
- Application lifecycle management
- Main loop execution
- Component initialization and coordination
- Delta time calculation
- FPS monitoring

**Key Methods:**
- `Initialize()` - Sets up all subsystems
- `Run()` - Main loop
- `Update()` - Updates all components
- `Render()` - Renders the dock
- `Shutdown()` - Cleans up resources

### 2. Window (`Window.h/cpp`)

Manages the Win32 window with transparency and always-on-top behavior.

**Responsibilities:**
- Win32 window creation and management
- Transparency effects (DWM integration)
- Window positioning (bottom of screen)
- Message processing
- Window styling (borderless, always on top)

**Key Features:**
- Transparent background using DWM API
- Layered window for visual effects
- Tool window style (no taskbar icon)
- Positioned at screen bottom, centered horizontally

### 3. Renderer (`Renderer.h/cpp`)

Handles DirectX 11 rendering pipeline.

**Responsibilities:**
- DirectX 11 device and swap chain creation
- Render target management
- Frame rendering lifecycle
- Window resizing handling

**Rendering Flow:**
1. `BeginFrame()` - Clear render target
2. Application draws using ImGui
3. ImGui renders draw data
4. `EndFrame()` - Present swap chain

### 4. DockManager (`DockManager.h/cpp`)

Manages dock behavior, app icons, and animations.

**Responsibilities:**
- Application icon management
- Magnification effect calculations
- Icon positioning and layout
- Animation updates
- Mouse interaction handling
- Running app detection

**Animation System:**
- Smooth icon scaling (magnification effect)
- Position interpolation
- Alpha blending for effects
- Configurable animation speed

### 5. AppIcon (`AppIcon.h/cpp`)

Data structure representing a single application icon.

**Properties:**
- Application name and path
- Icon handle (HICON)
- DirectX texture (ID3D11ShaderResourceView)
- Animation state (scale, position, alpha)
- Status flags (pinned, running, hovered)

## Data Flow

```
User Input → Window → ImGui → Application
                               ↓
                          DockManager
                               ↓
                    Update AppIcons (Animation)
                               ↓
                    Render (via ImGui DrawList)
                               ↓
                          Renderer → DirectX 11 → Display
```

## Rendering Pipeline

1. **Window Message Processing**
   - Win32 messages processed
   - Mouse/keyboard input captured

2. **Update Phase**
   - Delta time calculated
   - ImGui frame started
   - DockManager updates icon positions/animations
   - Mouse hover detection
   - Icon magnification calculations

3. **Render Phase**
   - Renderer clears with transparent background
   - DockManager renders dock background
   - DockManager renders each icon
   - ImGui renders draw data
   - Swap chain presents frame

## Animation System

### Magnification Effect

The signature macOS-style magnification uses distance-based scaling:

```cpp
distance = sqrt((mouseX - iconX)² + (mouseY - iconY)²)
if (distance < maxDistance) {
    factor = 1.0 - (distance / maxDistance)
    targetScale = 1.0 + factor * (MAGNIFICATION_SCALE - 1.0)
}
```

### Smooth Interpolation

All animations use smooth interpolation for natural movement:

```cpp
current += (target - current) * ANIMATION_SPEED * deltaTime
```

This creates ease-out animations for scale, position, and alpha.

## Icon Management

### Icon Loading

1. Extract icon from executable using `SHGetFileInfo`
2. Convert HICON to DirectX texture (TODO)
3. Store texture in AppIcon structure
4. Cache for performance

### Running App Detection

The system will detect running applications by:
1. Enumerating windows using `EnumWindows`
2. Filtering for visible, non-tool windows
3. Getting executable path using `GetWindowModuleFileName`
4. Matching against pinned apps
5. Adding running indicators

## Performance Considerations

### Target Performance

- **FPS**: 60 FPS stable
- **CPU Usage**: < 1% idle, < 3% active
- **Memory**: < 50 MB
- **Latency**: < 16ms frame time

### Optimization Strategies

1. **VSync**: Enabled to cap at 60 FPS
2. **Icon Caching**: Texture atlas for icons
3. **Dirty Flags**: Only update when needed
4. **Culling**: Don't render off-screen icons
5. **Memory Pools**: Pre-allocate icon structures

## DirectX 11 Integration

### Device Creation

- Hardware acceleration (D3D_DRIVER_TYPE_HARDWARE)
- Feature level 11.0 preferred, fallback to 10.0
- Debug layer enabled in debug builds

### Swap Chain

- Double buffering (2 back buffers)
- R8G8B8A8_UNORM format
- VSync enabled (Present interval = 1)
- Windowed mode

### Transparency

- Clear color: `(0, 0, 0, 0)` for full transparency
- Alpha blending enabled in ImGui
- DWM composition required

## Dear ImGui Integration

### Setup

- Win32 backend for input
- DirectX 11 backend for rendering
- Custom style for dock aesthetics

### Usage

- Background draw list for dock rendering
- No windows used (custom rendering)
- Mouse input for hover/click detection

## Future Architecture Improvements

### Phase 2: Icon System Enhancement

- Implement proper icon texture loading
- Create texture atlas for better performance
- Add icon caching system

### Phase 3: Animation System

- More animation types (bounce, elastic)
- Customizable easing functions
- Particle effects for clicks

### Phase 4: Settings System

- JSON configuration file
- Hot-reload settings
- UI for customization

### Phase 5: Plugin System

- DLL-based plugin architecture
- Custom widgets and effects
- Third-party integrations

## Design Patterns Used

1. **Singleton**: Application class
2. **RAII**: All resource management (smart pointers)
3. **Observer**: Event system for app changes (future)
4. **Factory**: Icon creation (future)
5. **Strategy**: Animation types (future)

## Thread Safety

Currently single-threaded. Future considerations:

- Background thread for app enumeration
- Async icon loading
- Lock-free queues for communication

## Error Handling

- HRESULT checking with logging
- Exceptions for fatal errors during initialization
- Graceful degradation for non-critical features
- Debug output for diagnostics

## Dependencies

- **Windows SDK**: 10.0.19041.0+
- **DirectX 11**: Built into Windows
- **Dear ImGui**: 1.89+ (submodule)
- **C++ Standard Library**: C++20

## Build System

- **CMake**: Cross-platform build configuration
- **MSVC**: Primary compiler (C++20 support)
- **Ninja**: Optional fast builds

## Testing Strategy (Future)

1. **Unit Tests**: Core logic (icon management, animations)
2. **Integration Tests**: Component interactions
3. **Performance Tests**: FPS, memory, CPU benchmarks
4. **Manual Testing**: Visual appearance, user experience

## Coding Standards

- C++20 features encouraged
- Smart pointers for ownership
- `const` correctness
- Namespace `HyperDock` for all code
- Header guards with `#pragma once`
- Include guards in order: Windows → System → External → Internal

## License

MIT License - See LICENSE file for details
