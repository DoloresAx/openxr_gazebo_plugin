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

## $\color{red}{\text{Phase 7 — OpenXR Runtime and WiVRn (Pending)}}$

စစ်ဆေးပြီးသော အခြေအနေ:
- `flatpak` မတပ်ရသေး (candidate `1.14.6-1ubuntu0.1`)။ apt ထဲတွင် wivrn package မရှိ။ Flathub ရရှိသည်။
- GPU driver: `nouveau` သာ load; `ubuntu-drivers devices` တွင် `nvidia-driver-470` recommended
  (non-free), `nvidia-driver-580` လည်း ရနိုင်သည် (old machine doctor ၏ flatpak GL runtime
  `nvidia-580-196-11` နှင့် ကိုက်ရန် 580 ကို ရွေးသင့်)။
- `adb` မတပ်ရသေး။ `vulkan-tools` မရှိ။
- Active OpenXR runtime မရှိ။

လုပ်ရန်လိုသေးသော အဆင့်များ (အစီအစဉ်):
1. NVIDIA proprietary driver install + reboot (`nvidia-smi` စစ်)
2. `flatpak` install + Flathub add + `io.github.wivrn.wivrn` install
3. `active_runtime.json` symlink (README `readme/gz-harmonic/00_openxr_setup.md`)
4. `flatpak install flathub org.freedesktop.Platform.GL.nvidia-...` (driver version နှင့်ကိုက်)
5. `tools/doctor.sh` အားလုံး OK
6. Quest ချိတ်၊ WiVRn session စတင်၊ `gz sim` run ၍ frame loop/swapchain/controller စမ်း

Unresolved: လက်ရှိ hardware (GTX 1050 Ti Mobile) ပေါ် NVIDIA 580 driver + Wayland + WiVRn
ဖြင့် ရလဒ် ဘယ်လိုဖြစ်မလဲ မစမ်းရသေး။ Secure Boot/MOK, reboot လိုအပ်နိုင်သည်။
