# Project Handoff Prompt — VR Robotics / Gazebo Harmonic / OpenXR

You are a coding agent (OpenCode using DeepSeek V4.1 Flash) taking over an existing VR robotics software workspace. Read this document first, then inspect the actual repository files before proposing or changing code.

## 1. Working style and rules

- Work from the actual source tree and build output. Do not invent filenames, targets, APIs, or project state.
- Explain findings and proposed changes clearly before making broad architectural edits.
- Prefer small, testable steps. Preserve the existing refactor and modular architecture.
- Do not overwrite or restructure files without checking their current contents and the project instructions (`AGENTS.md`, README, history/docs).
- When a build or test fails, identify the first meaningful error and fix that cause; do not blindly add packages or rewrite code.
- Distinguish verified facts from hypotheses. Ask for missing information when necessary.
- Keep the user informed with concise step-by-step instructions, including exact commands and working directory.
- The user is developing on Ubuntu 22 and prefers detailed, practical explanations in Burmese when communicating directly.

## 2. Workspace overview

The user has described the whole top-level directory as one development workspace. OpenXR SDK source is maintained as a submodule/source folder, and the refactored application is under `openxr_ws/VRRobotics`.

Top-level structure (from a previously supplied directory listing; verify it against the current checkout):

```text
.
├── AGENTS.md
├── history.md
├── LICENSE
├── md_lists.md
├── openxr_sdk_source/       # OpenXR SDK source/submodule
├── openxr_ws/
│   ├── bash/
│   ├── gz-harmonic/         # staged/older Gazebo OpenXR plugin work
│   ├── mujoco/              # MuJoCo OpenXR integration work
│   └── VRRobotics/          # latest refactored main application
├── readme/
│   ├── gz-harmonic/
│   └── mujoco/
└── wivrn/                   # WiVRn source
```

The latest refactored app includes these areas (confirm current tree before relying on this list):

- `app/`: Gazebo OpenXR GUI plugin, plugin state machine, command queue, VR render loop, QML
- `config/`: settings, profiles, validation, requirement checks, legacy controls config
- `core/`: simulator-independent VR logic, event bus, controller, grasping, haptics, interaction, locomotion, timing, tracking, types, visualization/dashboard
- `graphics/opengl/`: OpenGL backend, texture blit, texture validation
- `interfaces/`: graphics/platform/simulator/XR interfaces
- `platform/linux/`: Linux graphics context/platform/runtime discovery/system telemetry
- `profiles/`: app config, bindings, Meta Quest Touch device profile, Linux requirements
- `simulators/gazebo_harmonic/`: Gazebo GUI/server integration and worlds
- `tests/`: unit/integration tests and test data
- `tools/`: diagnostic tools
- `xr/openxr/`: OpenXR driver, action set, frame loop, haptics, instance, pose conversion, session, swapchain, quad layer, Meta Quest extension/capability code

## 3. Current CMake architecture (from the supplied VRRobotics/CMakeLists.txt)

The CMake file specifies:
- CMake minimum 3.16, C++17, position-independent code
- Linux-only platform backend for now; Windows backend is explicitly not implemented
- Dependencies found via `find_package`: gz-math7, yaml-cpp, OpenGL, OpenXR, X11 on Linux, Qt5 Core/Gui/Qml/Quick/QuickControls2, gz-gui8, gz-rendering8, gz-plugin2 register, gz-transport13, gz-msgs10, gz-sim8

Targets and responsibilities:

| Target | Role |
|---|---|
| `vr_core` (STATIC) | Core VR logic; links gz-math7; intended to stay simulator/headset/OS independent |
| `vr_config` (STATIC) | Settings, YAML profile loading, validation, requirement checks, legacy controls reader |
| `vr_platform` (STATIC, Linux only) | Linux graphics context/platform/runtime discovery/system telemetry; links OpenXR headers, OpenGL GL/GLX, X11, dl |
| `vr_graphics_gl` (STATIC) | OpenGL texture blit/validation/upload backend |
| `vr_xr` (STATIC) | OpenXR driver and device extension logic; links `OpenXR::openxr_loader` |
| `vr_dashboard` (STATIC) | Qt image/dashboard rendering; links vr_core and Qt Gui |
| `vr_gz_gui` (STATIC) | Gazebo GUI-side camera/raycast/visual/transport integration |
| `VRGrab` (SHARED) | Gazebo server system plugin; output in CMake build directory |
| `GazeboOpenXR` (SHARED) | Gazebo GUI plugin/composition root, no `main()`; output in CMake build directory |
| `TextureRenderingDiagnostic` (EXECUTABLE) | OpenGL/Gazebo texture diagnostic |
| Unit/integration test executables | Defined under `include(CTest)` when `BUILD_TESTING` is enabled |

Important plugin facts from CMake:
- `GazeboOpenXR` is a shared library and the Gazebo GUI plugin, not a standalone desktop app.
- The plugin target keeps its library name `GazeboOpenXR` and QML resource path to preserve compatibility with existing GUI config.
- `VRGrab` is a separate Gazebo server plugin.
- CMake sets `-Wl,--no-undefined` for `GazeboOpenXR`, so unresolved symbols should be caught at link time.
- Tests include core/config unit tests and integration tests for graphics, OpenXR driver, Gazebo frame/transport, VRGrab, telemetry/dashboard, GUI layout, coordinated rendering, and diagnostic behavior. Some tests use skip return code 77 and environment overrides.

## 4. OpenXR SDK build progress already achieved

Earlier on Ubuntu 22, configuring/building the OpenXR SDK source required resolving dependencies:

1. Initial CMake configure failed because GNU C++ compiler was not installed (`No CMAKE_CXX_COMPILER could be found`).
2. `build-essential` was recommended/installed; verify current machine rather than assuming.
3. Xlib backend configure then needed X11/OpenGL/Vulkan development dependencies. Packages discussed/installed included:

```bash
sudo apt update
sudo apt install -y \
  libx11-dev libxrandr-dev libxxf86vm-dev libgl1-mesa-dev \
  libvulkan-dev libx11-xcb-dev libxcb-dri2-0-dev libxcb-glx0-dev \
  libxcb-icccm4-dev libxcb-keysyms1-dev pkg-config mesa-common-dev
```

4. OpenXR SDK CMake configure later succeeded. Reported configuration included OpenGL, Vulkan 1.3.275, X11/pkg-config, Xlib headers, OpenXR 1.0.34. Missing optional `glslc`/`glslangValidator` were reported, but not fatal to configure. JsonCpp was missing but not fatal at that stage.
5. SDK build output reached 100%, including:
   - `hello_xr`
   - `XrApiLayer_api_dump`
   - `XrApiLayer_core_validation`
   - `loader_test` linked at 100%

This is evidence that the SDK build likely completed, but a final `echo $?` was not recorded in the handoff. Verify the current build directory and build result rather than assuming.
Previously reported SDK build directory:
`openxr_sdk_source/build/linux_release`

Important: building the OpenXR SDK source does NOT automatically configure or build the VRRobotics application/plugin. The application CMake separately uses `find_package(OpenXR REQUIRED)` and links `OpenXR::openxr_loader`. Check whether the SDK install/export/package path is discoverable; do not assume the SDK build folder itself is a CMake package installation.

## 5. Latest supplied VRRobotics CMakeLists.txt facts

The user supplied `openxr_ws/VRRobotics/CMakeLists.txt` (260 lines). Key details:
- `find_package(OpenXR REQUIRED)` appears among dependency declarations.
- `vr_xr` links `OpenXR::openxr_loader`.
- `vr_platform` links `OpenXR::headers`.
- Linux X11 is required.
- Gazebo Harmonic dependencies are explicitly versioned by target names as listed above.
- `GazeboOpenXR` links all project libraries plus Gazebo GUI/plugin and Qt targets.
- `VRGrab` links Gazebo sim/transport/messages/math and plugin registration.
- Build/test setup is in the same CMake file.

Do not claim that the OpenXR SDK build is already connected to VRRobotics. First test package discovery and inspect CMake cache/output.

## 6. Suggested next workflow

Start by inspecting project instructions and repository state:

```bash
cd <workspace-root>
pwd
git status --short
git submodule status
cat AGENTS.md
```

Then inspect relevant README/history and actual CMake files. Confirm paths and package versions.

Configure the refactored application:

```bash
cd <workspace-root>/openxr_ws/VRRobotics
cmake -S . -B build
```

If configure succeeds:

```bash
cmake --build build -j"$(nproc)"
```

Then check exit status immediately:

```bash
echo $?
```

Run tests if build succeeds:

```bash
ctest --test-dir build --output-on-failure
```

If OpenXR package discovery fails:
- Inspect the exact CMake error and `CMakeCache.txt`.
- Check whether OpenXR SDK was installed/exported and whether `OpenXR_DIR`, `CMAKE_PREFIX_PATH`, or loader/header package paths are appropriate.
- Inspect SDK's own CMake install/package target and VRRobotics dependency expectations before proposing a fix.
- Do not guess a path or force a cache value without confirming the package config exists.

If Gazebo/Qt or another dependency fails:
- Identify the exact missing CMake package/target and installed version.
- Check the CMake target naming/version expected by this project's file.
- Suggest only the package or CMake correction supported by evidence.

## 7. Runtime integration is a separate phase

A successful compile does not prove the plugin loads or that headset frames render correctly. After build:
1. Confirm output libraries exist (`GazeboOpenXR` and `VRGrab`) in the build directory.
2. Inspect Gazebo GUI plugin configuration and the project's README/docs for the intended load path.
3. Configure Gazebo plugin search paths using the project's documented approach.
4. Confirm the OpenXR runtime (e.g. WiVRn) is installed, active, and selected; inspect runtime discovery/profile requirements.
5. Launch Gazebo with the intended world and GUI config.
6. Validate plugin load logs, OpenXR instance/session startup, frame loop, swapchain, texture handoff, and controller actions in a staged manner.
7. Use diagnostic tools and tests already in the repository; do not fabricate a “working VR” result from build success alone.

## 8. What to do now

First, read `AGENTS.md`, the latest VRRobotics README/docs, and the current `CMakeLists.txt`. Then:
- Summarize the verified current state.
- Identify the next smallest step.
- Ask the user to run one exact command or provide one exact missing artifact if needed.
- Avoid making code changes until the current configure/build error or goal is clear.

The user's goal is to continue development and integration of the refactored Gazebo Harmonic + OpenXR VR robotics plugin, using WiVRn as part of the Linux VR setup. Treat this as ongoing work, not a greenfield rewrite.
