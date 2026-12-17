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

## $\color{red}{\text{Phase 2 — Gazebo Harmonic Install (Pending)}}$

Next command (user runs, sudo password required):

```bash
# CLI
sudo wget -qO /usr/share/keyrings/pkgs-osrf-archive-keyring.gpg \
  https://packages.osrfoundation.org/gazebo.gpg
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/pkgs-osrf-archive-keyring.gpg] http://packages.osrfoundation.org/gazebo/ubuntu-stable $(lsb_release -cs) main" \
  | sudo tee /etc/apt/sources.list.d/gazebo-stable.list > /dev/null
sudo apt-get update
sudo apt-get install -y gz-harmonic
```

Verification (expected):

```bash
# CLI
gz sim --versions          # expect: 8.16.0
pkg-config --modversion gz-sim8   # expect: 8.16.0
```
