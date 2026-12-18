# $\color{#00c853}{\text{Ubuntu 24.04 Setup Log — VRRobotics}}$

Repo path: `openxr_ws/VRRobotics` — Host: Ubuntu 24.04.5 LTS (noble), x86_64။
ဤဖိုင်သည် timestamp ပါသော log ဖြစ်သဖြင့် `md_lists.md` ထဲ မထည့်ပါ။

## $\color{red}{\text{Phase 1 — Host Inspection (2026-12-18)}}$

### $\color{cyan}{\text{Commands နှင့် ရလဒ်}}$

```bash
cat /etc/os-release; uname -m; uname -r
lscpu | grep -E 'Model name|^CPU\(s\)|Architecture'
free -h; df -h /; lspci | grep -Ei 'vga|3d|display'
gcc --version; cmake --version
dpkg -l | grep -Ei 'gz-|gazebo|openxr|qtbase5|qtdeclarative|yaml-cpp'
```

| အချက် | ရလဒ် |
|---|---|
| OS | Ubuntu 24.04.5 LTS (Noble Numbat), codename `noble` |
| Kernel / Arch | 7.0.0-44-generic / x86_64 |
| CPU / RAM | Intel i7-8750H, 12 threads / 7.6 GiB RAM, 4 GiB swap |
| Disk | `/` 233G, 202G avail |
| GPU | Intel UHD 630 + NVIDIA GTX 1050 Ti Mobile (GP107M) |
| GPU driver | `nouveau` kernel module သာ load; `nvidia-smi` မရှိ; proprietary driver မတပ်ရသေး |
| Display | `DISPLAY=:0`, `WAYLAND_DISPLAY=wayland-0`, `XDG_SESSION_TYPE=wayland` |
| Compiler / CMake | gcc/g++ 13.3.0, CMake 3.28.3, make, pkg-config, git, wget, python3 ရှိ |
| build-essential | 12.10ubuntu1 installed |
| sudo | password လိုသည် (non-interactive မရ) |

### $\color{cyan}{\text{Installed vs Missing}}$

Installed (dpkg): `build-essential`, `libx11-dev`, `libgl1-mesa-dev`, `libglx-dev`, `libxkbcommon-x11-0`, Mesa 25.2.8။

Missing (dpkg): Gazebo/gz packages အားလုံး၊ `libyaml-cpp-dev`, `qtbase5-dev`, `qtdeclarative5-dev`, `qtquickcontrols2-5-dev`, `qml-module-qtquick2`, `qml-module-qtquick-controls2`, `qml-module-qtquick-layouts`, OpenXR loader/dev/runtime, `flatpak`, `adb`။

`openxr_ws/VRRobotics/tools/doctor.sh` baseline: **10 checks FAIL**
(NVIDIA driver, OpenXR loader, active runtime, wivrn-server, gz-sim8/gz-gui8/gz-rendering8/gz-transport13/gz-math7 pkg-config, Qt5 Quick, yaml-cpp)။

`openxr_ws/VRRobotics/build/CMakeCache.txt` (အဟောင်း): configure က `CMakeLists.txt:11 find_package(gz-math7 REQUIRED)` တွင် fail; artifact မရှိ။

### $\color{cyan}{\text{Gazebo Harmonic on Ubuntu 24.04}}$

- OSRF `packages.osrfoundation.org/gazebo/ubuntu-stable` ၏ `noble` repo ရရှိကြောင်း စစ်ပြီး (HTTP 200)။
- `gz-harmonic` version `1.0.0-1~noble` ရှိသည်။ ၎င်းသည် dev packages အားလုံးကို depend လုပ်သည်:
  `libgz-math7-dev 7.7.0`, `libgz-gui8-dev 8.5.0`, `libgz-rendering8-dev 8.3.0`,
  `libgz-plugin2-dev 2.0.4`, `libgz-transport13-dev 13.7.1`, `libgz-msgs10-dev 10.4.0`,
  `libgz-sim8-dev 8.16.0`, `gz-sim8-cli`, `gz-plugin2-cli`, `gz-transport13-cli`, `gz-launch7-cli`။
- မှတ်ချက်: `gz-math7` သည် CMake package အမည်သာ; apt package အမည်မှာ `libgz-math7-dev` ဖြစ်သည်။
- လက်ရှိ apt sources (`/etc/apt/sources.list.d/`) တွင် OSRF repo မရှိသေးပါ။

### $\color{cyan}{\text{Unresolved}}$

- NVIDIA proprietary driver မတပ်ရသေး (nouveau) — WiVRn/OpenXR performance အတွက် Phase 7 မတိုင်မီ ဆုံးဖြတ်ရမည်။
- OpenXR runtime / WiVRn / flatpak မရှိသေး — Phase 4 နှင့် Phase 7။
- VRRobotics configure/build/test မလုပ်ရသေး — Phase 5။

- Installed vs Missing (Phase 1 baseline)

## $\color{red}{\text{Phase 2 — Gazebo Harmonic Install (Verified)}}$

```bash
# CLI
sudo wget -qO /usr/share/keyrings/pkgs-osrf-archive-keyring.gpg \
  https://packages.osrfoundation.org/gazebo.gpg
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/pkgs-osrf-archive-keyring.gpg] http://packages.osrfoundation.org/gazebo/ubuntu-stable $(lsb_release -cs) main" \
  | sudo tee /etc/apt/sources.list.d/gazebo-stable.list > /dev/null
sudo apt-get update
sudo apt-get install -y gz-harmonic
```

Verification ရလဒ်:
- `gz sim --versions` → `8.16.0`
- `pkg-config --modversion gz-sim8 gz-gui8 gz-rendering8 gz-transport13 gz-math7`
  → `8.16.0`, `8.5.0`, `8.3.0`, `13.7.1`, `7.7.0`
- Installed packages: `gz-harmonic 1.0.0-1~noble`, `gz-sim8-cli 8.16.0-1~noble`,
  `libgz-math7-dev 7.7.0`, `libgz-gui8-dev 8.5.0`, `libgz-rendering8-dev 8.3.0`,
  `libgz-plugin2-dev 2.0.4`, `libgz-transport13-dev 13.7.1`, `libgz-msgs10-dev 10.4.0`,
  `libgz-sim8-dev 8.16.0`
- Server smoke test `gz sim --force-version 8 -v 3 -s -r --iterations 20` → exit 0, world initialized
- GUI smoke test `gz sim --force-version 8 -v 3` → `Gazebo Sim GUI v8.16.0` ပွင့်
  (Wayland မှ `QT_QPA_PLATFORM=xcb` သို့ auto ပြောင်း), timeout အထိ run နေ၊ fatal error မရှိ

## $\color{red}{\text{Phase 3 — Project Dependencies (Verified)}}$

gz-harmonic ၏ dependency များကြောင့် အောက်ပါတို့ အလိုအလျောက် ဝင်လာပြီး စစ်ပြီး:
- `qtbase5-dev 5.15.13`, `qtdeclarative5-dev 5.15.13`, `qtquickcontrols2-5-dev 5.15.13`
- QML modules: `qtquick2`, `qtquick-controls2`, `qtquick-layouts`, `qtquick-window2`, `qt-labs-settings`
- `libx11-dev`, `libgl1-mesa-dev`, `libglx-dev`, OpenGL/X11 CMake targets
- Scratch CMake test: `find_package` အားလုံး (gz 7 ခု၊ Qt5 ၅ ခု၊ OpenGL၊ X11) → `ALL_GZ_QT_DEPS_FOUND`

ကျန်နေသော dependency:
- `libyaml-cpp-dev` — `0.8.0+dfsg-6build1` installed ဖြစ်ပြီး၊ `pkg-config --modversion yaml-cpp` → `0.8.0`

## $\color{red}{\text{Phase 4 — OpenXR Setup (Verified)}}$

- Ubuntu noble archive မှာ `libopenxr-dev 1.0.20~dfsg1-1build2` ရှိသည် (မတပ်ထားပါ)။
- Repo ထဲမှာ OpenXR SDK source 1.0.34 ကို `openxr_sdk_source/build/linux_release` တွင် build ပြီးသား ရှိသည်
  (`src/loader/libopenxr_loader.so.1.0.34`, `OpenXRConfig.cmake`, `OpenXRTargets.cmake`)။
  ၎င်းသည် install-tree layout ကို မျှော်လင့်သော config ဖြစ်သဖြင့် **build tree ကို တိုက်ရိုက်
  `OpenXR_DIR` အနေနှင့် မသုံးနိုင်ပါ** — `build/include/` မရှိဘဲ configure fail ဖြစ်ကြောင်း စမ်းပြီး။
- ဖြေရှင်းချက်: SDK ကို `/usr/local` သို့ install လုပ်မည်။
  - Staged dry-run `cmake --install openxr_sdk_source/build/linux_release --prefix /tmp/xr_prefix` → exit 0
  - Layout: `include/openxr/*.h`, `lib/libopenxr_loader.so.1.0.34`, `lib/cmake/openxr/OpenXRConfig.cmake`, `lib/pkgconfig/openxr.pc`
  - ထို prefix ဖြင့် scratch CMake (`CMAKE_BUILD_TYPE=Release`) က `find_package(OpenXR REQUIRED)` အောင်မြင်၊
    `OpenXR_VERSION=1.0.34`, `OpenXR::headers`, `OpenXR::openxr_loader` ကို compile+link အောင်မြင်။

Install လုပ်ပြီးသား (exit 0, configuration "Debug"):
`/usr/local/include/openxr/*.h`, `/usr/local/lib/libopenxr_loader.so.1.0.34`,
`/usr/local/lib/cmake/openxr/OpenXRConfig.cmake`, `/usr/local/lib/pkgconfig/openxr.pc`။
`ldconfig -p | grep openxr_loader` → `libopenxr_loader.so.1` ပေါ်။
`/usr/local/bin/openxr_runtime_list` သည် runtime မရှိသဖြင့် မျှော်လင့်အတိုင်း fail (Phase 7)။

## $\color{red}{\text{Phase 5 — Build VRRobotics (Verified)}}$

```bash
# CLI
cd /home/dolores/Desktop/Git/openxr_gazebo_plugin
unset PYTHONPATH PYTHONHOME
rm -rf openxr_ws/VRRobotics/build
cmake -S openxr_ws/VRRobotics -B openxr_ws/VRRobotics/build -DCMAKE_BUILD_TYPE=Release
cmake --build openxr_ws/VRRobotics/build -j"$(nproc)"
(cd openxr_ws/VRRobotics/build && ctest --output-on-failure)
```

ရလဒ်:
- Configure exit 0 (gz-sim8 8.16.0, gz-gui8 8.5.0, gz-rendering8 8.3.0, gz-transport13 13.7.1, gz-math7 7.7.0, OpenXR 1.0.34)
- Build exit 0; output: `openxr_ws/VRRobotics/build/libGazeboOpenXR.so` (1.3 MB), `libVRGrab.so` (328 KB)
- `ctest`: **18/18 passed** (unit 8 + integration 10, 0 failed)

## $\color{red}{\text{Phase 6 — Gazebo Plugin Integration (Verified)}}$

- `libGazeboOpenXR.so` နှင့် `libVRGrab.so` နှစ်ခုလုံး `ldd` တွင် missing dep မရှိ။
- Server plugin: `GZ_SIM_SYSTEM_PLUGIN_PATH` ဖြင့် `vr_interaction.sdf` ကို headless run →
  `[VRGrab] Ready on /xr/grab/{hold,release,eligible}` နှင့် `Loaded system [xr::VRGrabSystem]` ပေါ်၊ exit 0။
- GUI plugin: `GZ_GUI_PLUGIN_PATH` + `--gui-config` ဖြင့် run →
  `Loaded plugin [GazeboOpenXR] from path .../build/libGazeboOpenXR.so`၊
  `[GazeboOpenXR] Render event filter installed`၊
  `[Settings] profile quest3s_gazebo v1`၊
  `[Requirements] OK openxr.loader_min_version: want >= 1.0, have 1.0.34`။
  ကျန်သော requirement FAIL နှစ်ခု = `openxr.runtime` (wivrn မရှိသေး) နှင့် `gpu.vendor` (nvidia driver မတပ်ရသေး)။

## $\color{red}{\text{Phase 7 — OpenXR Runtime and WiVRn (Verified)}}$

### $\color{cyan}{\text{၁။ NVIDIA driver 580 (Verified)}}$

```bash
# CLI
sudo apt-get install -y nvidia-driver-580
sudo reboot
```

- `nvidia-smi` → `NVIDIA-SMI 580.196.07`, `GeForce GTX 1050 Ti`, 4096 MiB
- `/proc/driver/nvidia/version` → `Kernel Module  580.196.07` (GCC 13.3.0)
- Secure Boot disabled ဖြစ်သဖြင့် MOK signing မလို
- `tools/doctor.sh` ပြန်စစ်: NVIDIA driver, OpenXR loader, gz ၅ ခု, Qt5, yaml-cpp, cmake အားလုံး OK;
  ကျန်သည်မှာ `active OpenXR runtime` တစ်ခုသာ (FAIL)

### $\color{cyan}{\text{၂။ Flatpak + WiVRn (Verified)}}$

```bash
# CLI
sudo apt-get install -y flatpak adb
flatpak remote-add --user --if-not-exists flathub https://flathub.org/repo/flathub.flatpakrepo
flatpak install --user -y flathub io.github.wivrn.wivrn
flatpak install --user -y flathub org.freedesktop.Platform.GL.nvidia-580-196-07
```

ရလဒ်:
- Flatpak 1.14.6, `adb` installed, `avahi-daemon` active
- `io.github.wivrn.wivrn` **26.11** (user installation, Flathub)
- `org.freedesktop.Platform.GL.nvidia-580-196-07` installed (driver 580.196.07 နှင့် ကိုက်)
- `openxr_runtime_list --list` မှာ `nvidia-580-196-07` ပါကြောင်း Flathub remote-ls ဖြင့် စစ်ပြီး

### $\color{cyan}{\text{၃။ Active OpenXR runtime (Verified)}}$

`flatpak info --show-location` သည် `<commit>` dir ကို ပြန်ပေးသဖြင့် ဟောင်း bash_vr ရဲ့
`$(dirname location)/active/files/...` သည် တကယ်မရှိသော path ဖြစ်သည် (ဒီ flatpak layout တွင်)။
ထို့ကြောင့် update-stable ဖြစ်သော `.../x86_64/stable/active/files/...` ကို သုံးသည်:

```bash
# CLI
WIVRN_APP_DIR="$HOME/.local/share/flatpak/app/io.github.wivrn.wivrn/x86_64/stable/active/files"
MANIFEST="$WIVRN_APP_DIR/share/openxr/1/openxr_wivrn.json"
mkdir -p "$HOME/.config/openxr/1"
ln -sfn "$MANIFEST" "$HOME/.config/openxr/1/active_runtime.json"
```

- `~/.config/openxr/1/active_runtime.json` → symlink (manifest တွေ့၊ `lib/wivrn/libopenxr_wivrn.so` ရှိ)
- `tools/doctor.sh` → **All required checks passed** (wivrn-server WARN သာ — dashboard မဖွင့်ရသေး)
- `openxr_runtime_list` → `comp_ipc` socket မရှိ error = server မဖွင့်သေးသဖြင့် မျှော်လင့်အတိုင်း

### $\color{cyan}{\text{၄။ WiVRn dashboard + Quest (Verified)}}$

```bash
# GUI
flatpak override --user --unset-env=LD_PRELOAD io.github.wivrn.wivrn
nohup flatpak run --unset-env=LD_PRELOAD io.github.wivrn.wivrn >/tmp/wivrn-dashboard.log 2>&1 &
sleep 5
pgrep -af wivrn
```

- Dashboard ပွင့်ပြီး `/app/bin/wivrn-server` run နေသည်; `nvidia-smi` တွင်
  `wivrn-server` ကို NVIDIA GPU (144 MiB) ပေါ်တွင် တွေ့သည်
- Quest 3S (`3487C10J610BTW`) ကို WiVRn app ဖြင့် ချိတ်ထားသည်

### $\color{cyan}{\text{၅။ Quest USB ချိတ်ဆက်ခြင်း (Verified)}}$

- `lsusb` → `ID 2833:5013 Oculus VR, Inc. Quest 3S` (vendor ID `2833`)
- `/etc/udev/rules.d/51-android.rules` → `2833` rule ရှိ (line ထပ်နေပြီး `2833:5013` rule တစ်ခု ပါဝင်သည် —
  ၎င်းသည် ဘာနှင့်မှ မကိုက်ဘဲ အန္တရာယ်မရှိ၊ သို့သော် မလိုအပ်ပါ)
- `adb devices -l` → `3487C10J610BTW device ... model:Quest_3S` (authorized)
- အသေးစိတ် instruction ကို `openxr_ws/VRRobotics/README.md` ၏ ပထမဆုံးအပိုင်း
  "၁။ Quest USB ချိတ်ဆက်ခြင်း (ပထမဆုံးအဆင့်)" မှာ ထည့်ထားသည်။

### $\color{cyan}{\text{၆။ VR session crash — Intel GL vs NVIDIA runtime (Root Cause, Verified)}}$

- Host session (reboot ပြီးနောက်): X11 `DISPLAY=:1`, `XAUTHORITY=/run/user/1000/gdm/Xauthority`
  (`XDG_SESSION_TYPE=x11`; Phase 1 က Wayland `:0` ဖြစ်ခဲ့သည် — driver မတပ်မီ)
- လက္ခဏာ: `[GazeboOpenXR] OpenXR Session Created` အထိ အောင်မြင်ပြီး
  `XRRuntime::CreateSwapchains` ခေါ်ချိန် `xrCreateSwapchain` အတွင်း segfault ဖြစ်သည်။
  Crash stack: `XRSwapchain::Create` → `libopenxr_wivrn.so` (frames 8–5) → `libgallium` (frames 0–4)။
  ထို run ၏ log တွင် `OpenGL Vendor: Intel`, `OpenGL Renderer: Mesa Intel(R) UHD Graphics 630`.
- စစ်ဆေးချက် ၁ — WiVRn server ၏ GPU:
  ```bash
  # CLI
  nvidia-smi --query-compute-apps=pid,process_name,used_memory --format=csv
  # → 39215, /app/bin/wivrn-server, 144 MiB
  nvidia-smi --query-gpu=name,driver_version --format=csv
  # → NVIDIA GeForce GTX 1050 Ti, 580.196.07
  ```
- စစ်ဆေးချက် ၂ — host တွင် `glxinfo` မရှိသဖြင့် `/tmp/glxprobe.c`, `/tmp/glxext.c` ကို
  `gcc -lGL -lX11` ဖြင့် compile ပြီး စစ်သည်:
  - default (`DISPLAY=:1`) → `Vendor: Intel`, `Renderer: Mesa Intel(R) UHD Graphics 630`
  - `__NV_PRIME_RENDER_OFFLOAD=1 __GLX_VENDOR_LIBRARY_NAME=nvidia` →
    `Vendor: NVIDIA Corporation`, `Renderer: NVIDIA GeForce GTX 1050 Ti/PCIe/SSE2`,
    `4.6.0 NVIDIA 580.196.07`
  - vendor နှစ်ခုလုံးတွင် `GL_EXT_memory_object` နှင့် `GL_EXT_memory_object_fd` ရှိသည်
- စစ်ဆေးချက် ၃ — installed runtime binary (`.../active/files/lib/wivrn/libopenxr_wivrn.so`)
  ကို `strings` ဖြင့်စစ်ပြီး OpenGL swapchain လမ်းကြောင်းတွင်
  `glCreateMemoryObjectsEXT`, `glImportMemoryFdEXT`, `GL_EXT_memory_object_fd`,
  `Could not create OpenGL swapchain`, `Using GPU #%d with uuid %s suggested by runtime`
  ရှိကြောင်း အတည်ပြုသည်။
- အကြောင်းရင်း: Gazebo ၏ GLX context သည် **Intel Mesa** ပေါ်တွင် ရပြီး WiVRn server/runtime
  Vulkan သည် **NVIDIA** ပေါ်တွင် ဖြစ်သည်။ WiVRn ၏ OpenGL swapchain သည် Vulkan image ကို
  dma-buf FD အဖြစ် export လုပ်ပြီး app ၏ GL context ထဲတွင် `glImportMemoryFdEXT` ဖြင့်
  import လုပ်ရာ GPU နှစ်ခုမတူသဖြင့် Mesa Intel gallium ပြိုကျသည်။ Plugin code bug မဟုတ်ပါ။

### $\color{cyan}{\text{၇။ ဖြေရှင်းချက်နှင့် အတည်ပြုချက် (Fixed, Verified)}}$

ဖြေရှင်းချက်: `gz sim` ကို PRIME render offload env နှစ်ခုနှင့် run ခြင်း:

```bash
# CLI
cd /home/dolores/Desktop/Git/openxr_gazebo_plugin
unset PYTHONPATH PYTHONHOME
V=openxr_ws/VRRobotics
GZ_GUI_PLUGIN_PATH="$PWD/$V/build" \
GZ_SIM_SYSTEM_PLUGIN_PATH="$PWD/$V/build" \
__NV_PRIME_RENDER_OFFLOAD=1 __GLX_VENDOR_LIBRARY_NAME=nvidia \
nohup gz sim --force-version 8 -v 4 \
  --gui-config "$V/simulators/gazebo_harmonic/config/gui.config" \
  "$V/simulators/gazebo_harmonic/worlds/vr_interaction.sdf" > /tmp/gz_nvidia.log 2>&1 &
```

- GUI ပေါ်ရှိ **Start VR Session** ကို click ရန် `xdotool` မရှိသဖြင့် `apt-get download xdotool libxdo3`
  ကို `/tmp` ထဲသာ download လုပ်ပြီး `dpkg-deb -x` ဖြင့် `/tmp/xdt` သို့ extract (system install မလုပ်)၊
  `xdotool mousemove <x> <y> click 1` ဖြင့် click သည်။ Screenshot ကို Python PIL `ImageGrab` ဖြင့် ယူသည်။
- အတည်ပြု ရလဒ် (`/tmp/gz_nvidia.log`):
  - `[XRRuntime] OpenGL Vendor: NVIDIA Corporation`
  - `[XRRuntime] OpenGL Renderer: NVIDIA GeForce GTX 1050 Ti/PCIe/SSE2`
  - `[XRRuntime] OpenXR Session Created Successfully`, session state `1 → 2 → 3 → 4 → 5 (FOCUSED)`
  - `[XRRuntime] Eye 0/1 | Resolution: 2198x2302 | Image count: 3 | Format: 0x8c43`
  - `[XRRuntime] Stereo Swapchains Ready`
  - `[GazeboOpenXR] VR Frame Loop Running`
  - `Frame: ... predictedHz: 90 | appHz: 30–45 | Submitted layers: ...` (log ၏ frame counter)
  - Quest screen အိပ်နေစဉ် `Tracking unavailable; projection skipped` / `Submitted layers: 0` ဖြစ်ခဲ့သည်
- Quest နှိုးခြင်း:
  ```bash
  # CLI
  adb -s 3487C10J610BTW shell input keyevent KEYCODE_WAKEUP
  adb -s 3487C10J610BTW shell dumpsys power | grep mWakefulness=   # → mWakefulness=Awake
  ```
  နှိုးပြီးနောက် log တွင် `[XRCamera] Tracking origin aligned to Gazebo world anchor ...`,
  `[XRRuntime] Stereo swapchain copy SUCCESS`, `[XRRuntime] Stereo projection layer submitted`,
  `[XRQuadLayer] Created 1024x640 swapchain with 3 images` (dashboard) ပေါ်လာသည်။
  Headset ကို မဝတ်ထားသဖြင့် ခဏအကြာ session state `5 → 4 → 3` ပြန်ကျပြီး `shouldRender: 0`
  ဖြစ်သည် (မျှော်လင့်အတိုင်း)။
- သတိပြုရန်: `[XRDevice] Expected meta_quest_3s but the runtime reports meta_quest_3` warning
  သည် session ကို မတားဆီးပါ။ Controller မကိုင်ထားချိန် `interaction profile: <none>`,
  `gripValid=0` ဖြစ်နေသည်။
- ပြောင်းထားသော ဖိုင်များ:
  - `openxr_ws/VRRobotics/README.md` — Run command တွင် PRIME env နှစ်ခုထည့်၊
    **Error ဖြေရှင်းနည်း** အပိုင်း (လက္ခဏာ/အကြောင်းရင်း/စစ်ဆေးနည်း/ဖြေရှင်းနည်း/အတည်ပြုနည်း) ထည့်
  - `readme/ubuntu24_setup_log_2026-12-18.md` — ဤ log ဖိုင်
- Temp artifacts (system ထဲ မထည့်ထား): `/tmp/glxprobe.c`, `/tmp/glxext.c`, `/tmp/xdt/`,
  `/tmp/root.png`, `/tmp/gz_nvidia.log`; run နေသော gz sim pid `53024` (server), `53025` (gui)။

### $\color{cyan}{\text{Unresolved}}$

- Frame rate / performance (90 Hz) baseline မတိုင်းရသေး (`-v 4` logging ကြောင့် appHz ~30–45)
- Controller input live (trigger/grab) စမ်းသပ်ရန် Quest controller နှိုး/ကိုင်ထားရန် လိုသည်
  (`interaction profile: <none>`, `gripValid=0` ဖြစ်နေသေးသည်)
- Quest ကို ဝတ်ထားစဉ် session state `FOCUSED` ဆက်ထိန်းနေကြောင်း နှင့် headset display
  ပေါ် မြင်ကွင်းမှန်ကန်မှုကို လူကိုယ်တိုင် စစ်ရန် လိုသည်
