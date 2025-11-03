# Contributing to HyperDock

Thank you for your interest in contributing to HyperDock! This document provides guidelines and instructions for contributing.

## Code of Conduct

- Be respectful and inclusive
- Welcome newcomers and help them learn
- Focus on constructive feedback
- Keep discussions professional and on-topic

## How to Contribute

### Reporting Bugs

If you find a bug, please create an issue with:

1. **Clear title** describing the problem
2. **Steps to reproduce** the bug
3. **Expected behavior** vs actual behavior
4. **System information**:
   - Windows version
   - GPU model
   - HyperDock version
5. **Screenshots** if applicable
6. **Error messages** or logs

### Suggesting Features

Feature requests are welcome! Please include:

1. **Clear description** of the feature
2. **Use case** - why is it useful?
3. **Mockups** or examples if applicable
4. **Implementation ideas** (optional)

### Submitting Pull Requests

1. **Fork the repository**
2. **Create a feature branch**:
   ```bash
   git checkout -b feature/my-feature
   ```
3. **Make your changes** following our coding standards
4. **Test thoroughly** - ensure no regressions
5. **Commit with clear messages**:
   ```bash
   git commit -m "Add feature: description of what you added"
   ```
6. **Push to your fork**:
   ```bash
   git push origin feature/my-feature
   ```
7. **Create a Pull Request** with:
   - Clear description of changes
   - Link to related issues
   - Screenshots/videos if UI changes
   - Testing notes

## Development Setup

See [BUILDING.md](BUILDING.md) for detailed build instructions.

Quick start:
```bash
git clone https://github.com/yourusername/HyperDock.git
cd HyperDock
git submodule update --init --recursive
mkdir build && cd build
cmake ..
cmake --build . --config Debug
```

## Coding Standards

### C++ Style

- **C++20 features** encouraged
- **Modern C++** practices (RAII, smart pointers)
- **const correctness** - mark methods and variables const when possible
- **Explicit types** - avoid auto when type isn't obvious
- **Smart pointers** for ownership (unique_ptr, shared_ptr)

### Naming Conventions

```cpp
// Classes: PascalCase
class DockManager {};

// Functions/Methods: PascalCase
void UpdateIcons();

// Variables: camelCase
int iconCount;

// Member variables: m_ prefix
class Foo {
    int m_count;
};

// Constants: UPPER_SNAKE_CASE
constexpr int MAX_ICONS = 20;

// Namespaces: PascalCase
namespace HyperDock {}
```

### File Organization

```cpp
// Include order:
// 1. Corresponding header
// 2. HyperDock headers
// 3. External library headers (ImGui)
// 4. Windows headers
// 5. System headers
// 6. C++ standard library

#include "HyperDock/DockManager.h"

#include "HyperDock/Renderer.h"
#include "HyperDock/Window.h"

#include "imgui.h"

#include <Windows.h>

#include <algorithm>
#include <memory>
#include <vector>
```

### Code Formatting

We use `.clang-format` for consistent formatting:

```bash
# Format a file
clang-format -i src/MyFile.cpp

# Format all files
find src include -name "*.cpp" -o -name "*.h" | xargs clang-format -i
```

### Comments

- **Write self-documenting code** - good names > comments
- **Explain "why" not "what"** - code shows what, comments explain why
- **Document public APIs** with clear descriptions
- **TODO comments** for future work:
  ```cpp
  // TODO: Implement icon caching system
  ```

### Error Handling

```cpp
// Check HRESULT values
HRESULT hr = device->CreateTexture(...);
if (!CheckHR(hr, "CreateTexture")) {
    return false;
}

// Use exceptions for fatal errors in initialization
if (!Initialize()) {
    throw std::runtime_error("Failed to initialize");
}

// Use return values for recoverable errors
bool LoadIcon(const std::wstring& path) {
    if (path.empty()) {
        return false; // Recoverable - use default icon
    }
    // ...
}
```

## Testing

### Manual Testing Checklist

Before submitting a PR, test:

- [ ] Application launches successfully
- [ ] Dock appears at bottom of screen
- [ ] Icons display correctly
- [ ] Magnification effect works smoothly
- [ ] Clicking icons launches applications
- [ ] No memory leaks (check Task Manager)
- [ ] Performance is good (>= 60 FPS)
- [ ] Works on both Windows 10 and 11

### Performance Testing

Monitor these metrics:

- **FPS**: Should maintain 60 FPS
- **CPU Usage**: < 1% idle, < 3% active
- **Memory**: No leaks, < 50 MB usage
- **Frame Time**: < 16ms per frame

## Architecture Guidelines

See [ARCHITECTURE.md](ARCHITECTURE.md) for detailed architecture documentation.

Key principles:

- **Separation of concerns** - each class has a clear purpose
- **RAII** for resource management
- **Modern C++** patterns and idioms
- **Performance** - measure and optimize
- **Maintainability** - clear, readable code

## Areas for Contribution

### High Priority

- [ ] Icon texture loading from HICON
- [ ] Running application detection
- [ ] Settings UI with ImGui
- [ ] Configuration file (JSON)
- [ ] Multi-monitor support

### Medium Priority

- [ ] Custom themes and colors
- [ ] More animation effects
- [ ] Keyboard shortcuts
- [ ] System tray integration
- [ ] Auto-start with Windows

### Low Priority

- [ ] Plugin system
- [ ] Network integration
- [ ] Advanced visual effects
- [ ] Custom widgets

## Documentation

When adding features, please update:

- [ ] Code comments for public APIs
- [ ] README.md if user-facing
- [ ] ARCHITECTURE.md if architectural changes
- [ ] BUILDING.md if build process changes

## Commit Message Guidelines

Good commit messages help maintain a clear project history:

```
Add icon caching system for improved performance

- Implement texture atlas for icons
- Cache loaded icons to avoid redundant loading
- Reduce memory usage by 30%
- Improves startup time by 50ms

Fixes #123
```

Format:
1. **Subject line**: Brief summary (50 chars or less)
2. **Blank line**
3. **Body**: Detailed explanation (wrap at 72 chars)
   - What changed
   - Why it changed
   - Impact on performance/behavior
4. **Footer**: Issue references, breaking changes

### Commit Types

- `feat:` New feature
- `fix:` Bug fix
- `docs:` Documentation changes
- `style:` Code style changes (formatting)
- `refactor:` Code refactoring
- `perf:` Performance improvements
- `test:` Adding or updating tests
- `chore:` Maintenance tasks

## Questions?

- **Open an issue** for questions about contributing
- **Check existing issues** - your question may be answered
- **Read the docs** - BUILDING.md, ARCHITECTURE.md, README.md

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to HyperDock! 🚀
