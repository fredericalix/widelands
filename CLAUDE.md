# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Widelands is a free, open source real-time strategy game written in C++ with Lua scripting. The game uses SDL2 for graphics/audio and has singleplayer campaigns and multiplayer modes. It follows the Google C++ Style Guide and uses CMake as its build system.

## Build Commands

### Standard Build Workflow

```bash
# Full debug build (default, with AddressSanitizer)
./compile.sh

# Release build (optimized)
./compile.sh -r -w

# Release with debugging symbols
./compile.sh -e -w

# Debug without AddressSanitizer
./compile.sh -a

# Run the game after building
./widelands
```

### CMake Direct Usage

```bash
mkdir build && cd build
cmake ..
make
# or for faster builds:
cmake -G Ninja ..
ninja

# For release builds:
cmake -DCMAKE_BUILD_TYPE=Release ..
```

Key CMake options:
- `-DCMAKE_BUILD_TYPE=Debug|Release|RelWithDebInfo` - Build type (default: Debug)
- `-DOPTION_ASAN=ON|OFF` - AddressSanitizer (default: ON for Debug)
- `-DOPTION_TSAN=ON|OFF` - ThreadSanitizer (mutually exclusive with ASAN)
- `-DOPTION_BUILD_TESTS=ON|OFF` - Build unit tests (default: ON)
- `-DOPTION_BUILD_CODECHECK=ON|OFF` - Build codecheck (default: ON)
- `-DOPTION_BUILD_WEBSITE_TOOLS=ON|OFF` - Build website tools (default: ON)

### Testing

```bash
# Run all tests (from build directory)
cd build
ctest --output-on-failure

# Or use make target
make test

# Run regression tests
./regression_test.py

# Run codecheck
cd build
make codecheck
```

### Code Formatting

```bash
# Format all code (C++, Lua, Python)
./utils/fix_formatting.py

# This runs:
# - clang-format on C++ files (uses .clang-format config)
# - Formatting on Lua files
# - pyformat on Python files
```

Code formatting is automatically run by bunnybot on all mirrored branches. The project uses tabs for indentation with width=3 for C++.

## Architecture Overview

### Core Directory Structure

- **src/** - C++ source code organized by subsystem
  - **logic/** - Game logic core (map, players, game state)
    - **map_objects/** - Buildings, workers, wares, immovables, ships, etc.
  - **economy/** - Economic simulation (routes, flags, supplies, demands)
  - **graphic/** - Rendering engine (animation, OpenGL, text, styles)
  - **scripting/** - Lua integration and game scripting
  - **ai/** - AI player logic
  - **wui/** - In-game UI (windows, menus, displays)
  - **ui_fsmenu/** - Main menu UI
  - **network/** - Multiplayer networking
  - **io/** - File I/O and filesystem abstraction
  - **map_io/** - Map loading/saving
  - **third_party/** - Embedded dependencies (minizip, eris, tinygettext, etc.)

- **data/** - Game data files
  - **scripting/** - Lua helper libraries
  - **tribes/** - Tribe definitions (Atlanteans, Barbarians, Empire, Frisians)
  - **world/** - World resources and terrains
  - **campaigns/** - Campaign scenarios
  - **maps/** - Game maps
  - **images/**, **music/**, **sound/** - Game assets
  - **i18n/** - Translation files

- **cmake/** - Build system files
  - **codecheck/** - Custom code quality checks (Python-based)

- **utils/** - Development utilities
  - Build dependency management, formatting tools, packaging scripts

### Key Architectural Concepts

**Game Loop & Threading:**
- Main game runs in the "logic thread" for deterministic gameplay
- Separate "UI thread" handles rendering and user input
- Multithreading helpers in `base/multithreading.h`

**Entity-Component System:**
- Base class `MapObject` for all game entities
- Specialized types: `Immovable`, `Bob` (moving objects), `Building`, `Worker`, `Ship`, etc.
- All defined in `src/logic/map_objects/`

**Map Structure:**
- Hexagonal coordinate system
- Fields contain terrain, resources, objects
- Core classes: `Map`, `Field`, `Coords`

**Economy System:**
- Each connected network of flags/roads is an `Economy`
- Routing algorithms for ware/worker distribution
- Supply/demand tracking and prioritization

**Lua Scripting:**
- Game scenarios, campaigns, win conditions scripted in Lua
- C++ bindings in `src/scripting/`
- Lua helper libraries in `data/scripting/`
- Documentation: https://www.widelands.org/documentation/lua_index/

**Save/Load System:**
- MapObject serialization system
- Save handlers in `src/logic/`
- Map I/O in `src/map_io/`

## Development Workflow

### Code Quality Requirements

1. **Style Guide:** Follow Google C++ Style Guide
2. **Formatting:** Code must pass clang-format (automatic via bunnybot)
3. **Codecheck:** Custom Python-based checks in `cmake/codecheck/rules/`
   - Must pass before merging
   - Run with `make codecheck` in build directory
4. **Warnings as Errors:** In Debug builds, compiler warnings are treated as errors
5. **Tests:** Unit tests must pass (`ctest`)

### Important Coding Conventions

- Classes use `CamelCase`
- Functions and variables use `snake_case`
- Use tabs for indentation (width=3)
- Prefer `using` over `typedef`
- Use `override` but not `virtual` together
- No `using namespace` in header files
- Include guards required for all headers
- C++17 standard

### Common Gotchas

- **Sanitizers:** Debug builds use AddressSanitizer by default (can disable with `-a`)
- **Cross-compile optimization:** Use `compile.sh +c` for link-time optimization (slower linking)
- **Filesystem:** `std::filesystem` may need external linking on older GCC (<9.1)
- **Windows builds:** Use MSys2 or MSVC; static linking available with `OPTION_BUILD_WINSTATIC`

### Running Individual Tests

```bash
# From build directory
cd build

# Run specific test executable
./src/economy/test/economy_test

# Run with CTest filtering
ctest -R economy  # Only economy tests
```

### Git Workflow

- Master branch is mirrored between Codeberg and GitHub
- Bunnybot handles bidirectional mirroring and formatting
- Follow standard PR workflow
- Commit messages: concise, describe "why" not "what"

## Dependencies

Core runtime dependencies:
- SDL2, SDL2_image, SDL2_mixer (>=2.0), SDL2_ttf (>=2.0)
- OpenGL (via GLEW or glbinding)
- libpng, zlib
- ICU (internationalization)
- Asio (networking, header-only)
- Python 3 (build-time)
- gettext, libiconv (translations)

Install script available: `./install-dependencies.sh`

## Resources

- Main website: https://www.widelands.org
- Building guide: https://www.widelands.org/wiki/BuildingWidelands/
- Lua documentation: https://www.widelands.org/documentation/lua_index/
- Sphinx docs: `doc/` directory
- Contributing: https://www.widelands.org/wiki/Contribute/
- Git primer: https://www.widelands.org/wiki/GitPrimer/
