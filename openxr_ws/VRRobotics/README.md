# $\color{#00c853}{\text{VRRobotics}}$

[gazebo_openxr_step46_VR_Interaction](../gz-harmonic/gazebo_openxr_step46_VR_Interaction) ကို [REFACTOR.md](../gz-harmonic/gazebo_openxr_step46_VR_Interaction/REFACTOR.md) Phase 1–8 အတိုင်း **Modular Monolith + Interface-based Backend** ပုံစံဖြင့် ပြန်ဖွဲ့ထားသော project ဖြစ်သည်။ Step 46 ကို မပြင်ပါ။ Quest ပေါ်က အပြုအမူ (stereo၊ controller၊ select/grab၊ haptic၊ dashboard၊ ခလုတ်များ) မပြောင်းပါ။

အသေးစိတ် refactor မှတ်တမ်း: [readme/gz-harmonic/47_VRRobotics_Refactor.md](../../readme/gz-harmonic/47_VRRobotics_Refactor.md)

## $\color{red}{\text{၁။ Quest USB ချိတ်ဆက်ခြင်း (ပထမဆုံးအဆင့်)}}$

VR session မစတင်မီ Quest headset ကို USB ဖြင့်ချိတ်ပြီး `adb` အလုပ်လုပ်ကြောင်း စစ်ပါ။ Wi-Fi ဖြင့်လည်း ချိတ်နိုင်သည်။

1. Quest ကို USB cable ဖြင့် PC နှင့် ချိတ်ပါ။ Quest Developer Mode ဖွင့်ထားရမည်။
2. ချိတ်ထားသော device ၏ vendor ID (`xxxx:yyyy` ထဲက `xxxx`) ကို ရှာပါ (Quest 3S = `2833`):

```bash
# CLI
lsusb
# ဥပမာ: Bus 001 Device 008: ID 2833:5013 Oculus VR, Inc. Quest 3S
```

3. udev rule ကို တစ်ကြိမ်တည်း ရေးပါ (`XXXX` ကို သင့် vendor ID ဖြင့် အစားထိုးပါ):

```bash
# CLI
echo 'SUBSYSTEM=="usb", ATTR{idVendor}=="XXXX", MODE="0666", GROUP="plugdev", TAG+="uaccess"' | sudo tee /etc/udev/rules.d/51-android.rules
```

> `tee -a` ဖြင့် ထပ်ရေးလျှင် line ထပ်နိုင်သဖြင့် တစ်ကြိမ်တည်း ရေးရန် `tee` ကို သုံးပါ။ `ATTR{idVendor}` သည် `2833` သာဖြစ်ရမည် (`2833:5013` မဟုတ်)။

4. udev rule ကို reload လုပ်ပါ:

```bash
# CLI
sudo udevadm control --reload-rules
sudo udevadm trigger --subsystem-match=usb
```

5. adb server ကို ပြန်စပြီး device စာရင်း စစ်ပါ:

```bash
# CLI
adb kill-server
adb start-server
adb devices -l
```

ရလဒ် (expected):
```text
List of devices attached
3487C10J610BTW         device usb:1-2 product:panther model:Quest_3S device:panther transport_id:1
```

- `unauthorized` ဖြစ်နေလျှင် headset မျက်နှာပြင်ပေါ်က **Allow USB debugging** ကို နှိပ်ပါ။
- `no permissions` ဖြစ်နေလျှင် udev rule ထဲက vendor ID ကို ပြန်စစ်ပြီး USB ကို ဖြုတ်ပြန်ချိတ်ပါ။

## $\color{red}{\text{Directory ဖွဲ့စည်းပုံ}}$

```text
openxr_ws/VRRobotics/
├── app/                        gz-gui plugin = Composition Root (main မရှိ)
│   ├── GazeboOpenXRPlugin.*    Q_INVOKABLE -> CommandQueue, status/mode -> QML
│   ├── VRRenderLoop.*          Render thread frame loop
│   ├── CommandQueue.hh         UI -> render thread
│   ├── PluginStateMachine.hh   Idle / RuntimeChecked / SessionStarting / Running / Stopping / Error
│   └── qml/GazeboOpenXR.qml
├── config/                     Settings၊ ProfileLoader (YAML)၊ ProfileValidator၊ RequirementChecker၊ LegacyControlsConf
├── core/                       Simulator / headset / OS မမှီခိုသော logic (gz-math သာ)
│   ├── CoreEngine.*            frame တစ်ခုစာ manager များ ပေါင်းခေါ်
│   ├── controller/             Action၊ BindingSet၊ InteractionMode၊ ControllerManager
│   ├── interaction/            InteractionManager၊ SelectionLogic၊ InteractionState
│   ├── grasping/               GraspingManager၊ GrabLogic၊ ObjectGrab၊ ObjectTransform
│   ├── locomotion/             LocomotionManager၊ Locomotion (walk / turn / sprint)
│   ├── tracking/               CoordinateTransformer၊ ControllerMapper၊ TrackingOrigin၊ WorldAnchor၊ HmdCalibration
│   ├── haptics/                HapticManager (feedback policy)
│   ├── events/                 EventBus (Observer)
│   ├── timing/                 FrameCoordinator၊ SimulationClock
│   ├── visualization/          VisualizationManager၊ VisualizationState
│   │   └── dashboard/          Dashboard worker၊ DashboardRenderer (Qt သုံးသဖြင့် vr_dashboard သီးခြား)
│   └── types/                  EntityId၊ InputFrame၊ EyeView၊ DeviceProfile၊ Telemetry
├── interfaces/                 ISimulatorDriver၊ IXRDriver၊ IPlatform (+IGraphicsContext)၊ IGraphicsBackend
├── simulators/gazebo_harmonic/
│   ├── gui/                    GazeboDriver၊ GazeboScene၊ GazeboCamera၊ GazeboRaycast၊ GazeboVisualization၊ GazeboTransport
│   ├── server/                 VRGrabSystem (gz-sim server plugin)
│   ├── config/gui.config
│   └── worlds/vr_interaction.sdf
├── xr/
│   ├── openxr/                 OpenXRDriver၊ XRInstance၊ XRSession၊ XRSwapchain၊ XRFrameLoop၊ XRActionSet၊ XRHaptic၊ XRQuadLayer
│   └── devices/meta_quest/     QuestCapabilities၊ QuestExtensions
├── platform/linux/             LinuxPlatform၊ LinuxRuntimeDiscovery၊ LinuxGraphicsContext (GLX)၊ LinuxSystemTelemetry
├── graphics/opengl/            OpenGLBackend၊ TextureBlit၊ TextureValidation
├── profiles/                   app.yaml၊ requirements/linux.yaml၊ devices/meta_quest_touch.yaml၊ bindings/default.yaml
├── tools/                      doctor.sh၊ TextureRenderingDiagnostic.cc
└── tests/                      unit/၊ integration/၊ mock/၊ data/
```

## $\color{red}{\text{Library နှင့် Dependency}}$

CMake static library တစ်ခုစီက layer တစ်ခုဖြစ်ပြီး dependency rule ကို compiler က စစ်ပေးသည်။ ဥပမာ `vr_core` သည် gz-math ကိုသာ link လုပ်သဖြင့် OpenXR၊ gz-rendering၊ Qt header ပါလာလျှင် compile မဖြစ်ပါ။

| Library | Source | Link လုပ်သည် |
|---|---|---|
| `vr_core` | [core/](./core) | gz-math |
| `vr_config` | [config/](./config) | vr_core၊ yaml-cpp |
| `vr_dashboard` | [core/visualization/dashboard/](./core/visualization/dashboard) | vr_core၊ Qt5::Gui |
| `vr_platform` | [platform/linux/](./platform/linux) | vr_core၊ GL/GLX/X11 (Linux သာ) |
| `vr_graphics_gl` | [graphics/opengl/](./graphics/opengl) | OpenGL (GLX/WGL မပါ) |
| `vr_xr` | [xr/](./xr) | vr_core၊ OpenXR loader (GL/X11 မပါ) |
| `vr_gz_gui` | [simulators/gazebo_harmonic/gui/](./simulators/gazebo_harmonic/gui) | vr_core၊ gz-rendering၊ gz-transport |
| `VRGrab` (shared) | [simulators/gazebo_harmonic/server/](./simulators/gazebo_harmonic/server) | gz-sim |
| `GazeboOpenXR` (shared) | [app/](./app) | အထက်ပါ အားလုံး၊ gz-gui၊ Qt |

```mermaid
flowchart TD
    APP["GazeboOpenXR plugin: app/"]
    CFG["vr_config"]
    CORE["vr_core"]
    DASH["vr_dashboard"]
    XR["vr_xr"]
    PLAT["vr_platform"]
    GFX["vr_graphics_gl"]
    GZ["vr_gz_gui"]
    SRV["VRGrab server plugin"]
    IF["interfaces: ISimulatorDriver / IXRDriver / IPlatform / IGraphicsBackend"]
    APP --> CFG
    APP --> CORE
    APP --> DASH
    APP --> XR
    APP --> PLAT
    APP --> GFX
    APP --> GZ
    CFG --> CORE
    DASH --> CORE
    XR --> CORE
    PLAT --> CORE
    GZ --> CORE
    CORE -.-> IF
    XR -.-> IF
    PLAT -.-> IF
    GFX -.-> IF
    GZ -.-> IF
    GZ <-. "gz-transport" .-> SRV

    classDef cls fill:#1565c0,stroke:#0d47a1,color:#ffffff
    classDef iface fill:#bdbdbd,stroke:#616161,color:#000000
    class APP,CFG,CORE,DASH,XR,PLAT,GFX,GZ,SRV cls
    class IF iface
```

## $\color{red}{\text{Build နှင့် Test}}$

```bash
cd "$(git rev-parse --show-toplevel)"
unset PYTHONPATH PYTHONHOME
cmake -S openxr_ws/VRRobotics -B openxr_ws/VRRobotics/build -DCMAKE_BUILD_TYPE=Release
cmake --build openxr_ws/VRRobotics/build -j"$(nproc)"
```

```bash
cd "$(git rev-parse --show-toplevel)"
unset PYTHONPATH PYTHONHOME
(cd openxr_ws/VRRobotics/build && ctest --output-on-failure)
```

Test ၁၈ ခု (unit ၈၊ integration ၁၀) ရှိသည်။ X11 display မရှိလျှင် GPU test များက skip (exit 77) ဖြစ်သည်။

## $\color{red}{\text{Run}}$

```bash
# GUI - Gazebo VR run (WiVRn dashboard ဖွင့်ထားရန်)
cd "$(git rev-parse --show-toplevel)"
unset PYTHONPATH PYTHONHOME
source ~/.bash_vr
pgrep -f wivrn-dashboard >/dev/null || { flatpak run --unset-env=LD_PRELOAD io.github.wivrn.wivrn >/dev/null 2>&1 & sleep 5; }
V=openxr_ws/VRRobotics
GZ_GUI_PLUGIN_PATH="$V/build" \
GZ_SIM_SYSTEM_PLUGIN_PATH="$V/build${GZ_SIM_SYSTEM_PLUGIN_PATH:+:$GZ_SIM_SYSTEM_PLUGIN_PATH}" \
__NV_PRIME_RENDER_OFFLOAD=1 __GLX_VENDOR_LIBRARY_NAME=nvidia \
gz sim --force-version 8 -v 4 \
  --gui-config "$V/simulators/gazebo_harmonic/config/gui.config" \
  "$V/simulators/gazebo_harmonic/worlds/vr_interaction.sdf"
```

> **Hybrid GPU (Intel + NVIDIA) စက်များတွင် မဖြစ်မနေ လိုအပ်သည်။** အသေးစိတ်ကို အောက်ရှိ
> **Error ဖြေရှင်းနည်း** အပိုင်းတွင် ကြည့်ပါ။

```bash
# CLI - environment doctor (requirements/linux.yaml ကိုဖတ်ပြီး စစ်)
cd "$(git rev-parse --show-toplevel)"
unset PYTHONPATH PYTHONHOME
./openxr_ws/VRRobotics/tools/doctor.sh           # စစ်ရုံ
./openxr_ws/VRRobotics/tools/doctor.sh --build   # စစ် -> build -> ctest -> launch command
```

Panel ထဲက ခလုတ်များသည် Step 46 အတိုင်းဖြစ်ပြီး **Reload Bindings** နှင့် **Mode indicator** (subtitle ဘေး) ထပ်တိုးထားသည်။

## $\color{red}{\text{Error ဖြေရှင်းနည်း}}$

### $\color{cyan}{\text{၁။ xrCreateSwapchain အတွင်း segfault (Intel GL + NVIDIA WiVRn)}}$

လက္ခဏာ: `Start VR Session` နှိပ်ပြီး session စပြီး swapchain ဖန်တီးချိန်တွင် အောက်ပါအတိုင်း
crash ဖြစ်သည်။

```text
[XRRuntime] OpenGL Vendor: Intel
[XRRuntime] OpenGL Renderer: Mesa Intel(R) UHD Graphics 630 (CFL GT2)
...
[XRCamera] Framebuffer Blit SUCCESS
Segmentation fault (Address not mapped to object [0x8])
SignalHandler.cc:142  Received signal[2]
```

Crash stack သည် `XRSwapchain::Create` → `xrCreateSwapchain` → `libopenxr_wivrn.so` →
`libgallium` ဖြစ်သည်။

အကြောင်းရင်း: Hybrid GPU စက်တွင် Gazebo ၏ OpenGL/GLX context သည် **Intel iGPU** ပေါ်တွင် ရပြီး
WiVRn server/runtime ၏ Vulkan device သည် server သတ်မှတ်သည့်အတိုင်း **NVIDIA dGPU** ပေါ်တွင်
ဖြစ်သည်။ WiVRn ၏ OpenGL swapchain သည် NVIDIA Vulkan image ၏ dma-buf ကို
`glImportMemoryFdEXT` (`GL_EXT_memory_object_fd`) ဖြင့် app ၏ GL context ထဲသို့ import လုပ်ရာတွင်
GPU နှစ်ခုမတူသဖြင့် Mesa Intel gallium ပြိုကျသည်။

စစ်ဆေးနည်း:

```bash
# CLI - wivrn-server ဘယ် GPU ပေါ်တွင် run နေသည်ကို စစ်
nvidia-smi --query-compute-apps=pid,process_name,used_memory --format=csv
# ရလဒ်: /app/bin/wivrn-server, 144 MiB

# CLI - Gazebo log ထဲက GL vendor ကို စစ် (env မထည့်ထားလျှင် Intel ဖြစ်နေမည်)
grep -aE "OpenGL Vendor|OpenGL Renderer" /tmp/gz.log
```

ဖြေရှင်းနည်း: Gazebo ကို PRIME render offload ဖြင့် NVIDIA GL ပေါ်တွင် run ပါ။ Run command
ထဲတွင် အောက်ပါ env နှစ်ခုကို ထည့်ထားပြီးဖြစ်သည်။

```bash
# GUI - ရိုးရှင်းသော launch
__NV_PRIME_RENDER_OFFLOAD=1 __GLX_VENDOR_LIBRARY_NAME=nvidia gz sim ...
```

အောင်မြင်ကြောင်း စစ်ဆေးနည်း (log ထဲတွင် ဤသို့ မြင်ရမည်):

```text
[XRRuntime] OpenGL Vendor: NVIDIA Corporation
[XRRuntime] OpenGL Renderer: NVIDIA GeForce GTX 1050 Ti/PCIe/SSE2
[XRRuntime] Eye 0 | Resolution: 2198x2302 | Image count: 3 | Format: 0x8c43
[XRRuntime] Stereo Swapchains Ready
[XRRuntime] Stereo swapchain copy SUCCESS
[XRRuntime] Stereo projection layer submitted
```

သတိပြုရန်:
- Quest screen အိပ်/ပိတ်နေလျှင် tracking မရသဖြင့် `Submitted layers: 0` နှင့်
  `[XRInput] ... interaction profile: <none>`, `gripValid=0` ဖြစ်နိုင်သည်။ Quest ကို နှိုးပါ
  (power button သို့မဟုတ် `adb -s <serial> shell input keyevent KEYCODE_WAKEUP`)။
- `[XRDevice] Expected meta_quest_3s but the runtime reports meta_quest_3` warning သည်
  session ကို မတားဆီးပါ။

## $\color{red}{\text{Configuration}}$

Settings ဖတ်သည့်အစဉ်: **code default → [profiles/app.yaml](./profiles/app.yaml) → `GZ_OPENXR_*` environment**။ `GZ_OPENXR_*` ကို [config/Settings.cc](./config/Settings.cc) တစ်နေရာတည်းမှာသာ ဖတ်ပြီး plugin စချိန်တွင် `[Settings]` log အဖြစ် တစ်ကြိမ်ထုတ်သည်။

| Environment variable | Profile key | မူလတန်ဖိုး |
|---|---|---|
| `GZ_OPENXR_PROFILE` | — (app.yaml path) | `profiles/app.yaml` |
| `GZ_OPENXR_BINDINGS` | `xr.bindings` | `bindings/default.yaml` |
| `GZ_OPENXR_CONTROLS` | — (Step 46 `controls.conf`၊ legacy) | မရှိ |
| `GZ_OPENXR_RENDER_SCALE` | `graphics.render_scale` | 1.0 |
| `GZ_OPENXR_FOV_OVERSCAN` | `graphics.fov_overscan` | 0.15 |
| `GZ_OPENXR_MSAA` | `graphics.msaa` | 4 |
| `GZ_OPENXR_REFRESH_HZ` | `graphics.refresh_hz` | 90 |
| `GZ_OPENXR_VSYNC` | `graphics.vsync` | false |
| `GZ_OPENXR_RAY_DISTANCE` | `interaction.ray_distance` | 10 m |
| `GZ_OPENXR_DASHBOARD_MODE` | `visualization.dashboard_mode` | wrist |
| `GZ_OPENXR_DASHBOARD_SOURCE` | `visualization.dashboard_source` | sample |
| `GZ_OPENXR_DASHBOARD_MODEL` | `visualization.dashboard_model` | robot |
| `GZ_OPENXR_SELECT_DEBUG` | `logging.level: debug` | off |
| `GZ_OPENXR_DUMP_DIR` | — | မရှိ |

### $\color{cyan}{\text{ခလုတ် mapping ပြောင်းနည်း}}$

- Controller mapping သည် ၂ ဆင့်ဖြစ်သည်: [devices/meta_quest_touch.yaml](./profiles/devices/meta_quest_touch.yaml) (OpenXR path → logical input) နှင့် [bindings/default.yaml](./profiles/bindings/default.yaml) (logical input → action၊ mode အလိုက်)။
- Bindings ပြင်ပြီး panel ထဲက **Reload Bindings** နှိပ်ပါ။ VR session ပြန်စရန်မလိုပါ။ Device profile ပြောင်းမှသာ session ပြန်စရသည်။
- Mode အသစ်ထည့်ရန် `modes:` အောက်မှာ section ထည့်ပြီး `global:` မှာ `stick_click_right: cycle_mode` ကဲ့သို့ ချိတ်ပါ။ လက်ရှိ mode ကို panel နှင့် VR dashboard မှာ `MODE NAVIGATE` ပုံစံပြသည်။
- Step 46 `controls.conf` ကို `GZ_OPENXR_CONTROLS` ဖြင့် ဆက်သုံးနိုင်သည် (bindings သို့ အလိုအလျောက် ပြောင်းဖတ်၊ warning ထုတ်)။

### $\color{cyan}{\text{Requirements}}$

[profiles/requirements/linux.yaml](./profiles/requirements/linux.yaml) ကို plugin ([config/RequirementChecker.cc](./config/RequirementChecker.cc)) နှင့် [tools/doctor.sh](./tools/doctor.sh) နှစ်ခုလုံး ဖတ်သည်။ `enforce: error` ထားလျှင် requirement မပြည့်ပါက **Start VR Session** ကို ငြင်းသည်။ တန်ဖိုးများသည် နမူနာသာဖြစ်ပြီး project owner က သတ်မှတ်ရမည်။

References:
- [REFACTOR.md](../gz-harmonic/gazebo_openxr_step46_VR_Interaction/REFACTOR.md)
- [readme/gz-harmonic/47_VRRobotics_Refactor.md](../../readme/gz-harmonic/47_VRRobotics_Refactor.md)
- [CMakeLists.txt](./CMakeLists.txt)
