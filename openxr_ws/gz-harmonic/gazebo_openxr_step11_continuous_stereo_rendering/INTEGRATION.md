# Step 32D: Quest AutoCalibration integration (AKM markers)

## Files inspected
- The uploaded `XRRuntime.cc` is available and has `LocateStereoViews` returning `ViewLocationResult::Ready`.
- `GazeboOpenXR.hh`, `GazeboOpenXR.cc`, `GazeboOpenXR.qml`, `CMakeLists.txt`, `XRRuntime.hh`, and `XRPoseConverter.hh` were **not** supplied in this turn. This package includes integration snippets instead of guessing full replacement files.

## 0. Preserve the working VR implementation

```bash
cp -a gazebo_openxr_step11_continuous_stereo_rendering gazebo_openxr_before_calibration
```

## 1. Install new files
- `include/QuestCalibration.hh` -> project's `include/`
- `src/QuestCalibration.cc` -> project's `src/`
- Keep `XRPoseConverter.hh` with the **existing** OpenXR-to-FLU mapping: position `{-p.z,-p.x,p.y}` and basis quaternion `(0.5,0.5,-0.5,-0.5)`.

## 2. `XRRuntime.hh` new tracking callback

Add these includes at the top (no duplicates):

```cpp
// AKM ADD
#include <functional>
// AKM END
```

In public section:

```cpp
// AKM ADD
void SetCalibrationPoseObserver(std::function<void(const XrPosef&)> cb)
{
    calibrationPoseObserver_ = std::move(cb);
}
// AKM END
```

In private section:

```cpp
// AKM ADD
std::function<void(const XrPosef&)> calibrationPoseObserver_;
// AKM END
```

Add `<utility>` if needed for std::move. All calls are performed on same rendering thread as `LocateStereoViews`.

## 3. `XRRuntime.cc`: observer call after tracking-validity check

In `XRRuntime::LocateStereoViews`, immediately after:

```cpp
if ((state.viewStateFlags & required) != required)
{
    return ViewLocationResult::TrackingUnavailable;
}
```

add:

```cpp
// AKM ADD
if (calibrationPoseObserver_)
{
    // Stereo eye midpoint gives approximate HMD center position.
    // Use left eye orientation; typically the two view orientations coincide.
    XrPosef head = views[0].pose;
    head.position.x = 0.5f * (views[0].pose.position.x + views[1].pose.position.x);
    head.position.y = 0.5f * (views[0].pose.position.y + views[1].pose.position.y);
    head.position.z = 0.5f * (views[0].pose.position.z + views[1].pose.position.z);
    calibrationPoseObserver_(head);
}
// AKM END
```

IMPORTANT: call the observer only **after** the validity-bit check. The callback currently samples `LOCAL` tracking space, as established in the uploaded XRRuntime.cc. `LOCAL` may recenter; cancel and restart calibration if the runtime recenters.

## 4. `GazeboOpenXR.hh`: expose buttons and polling

Add to includes:

```cpp
// AKM ADD
#include "QuestCalibration.hh"
// AKM END
```

Add under existing `public:` section (do not add a second `Q_OBJECT`):

```cpp
// AKM ADD
Q_INVOKABLE void calibirateQuest();
Q_INVOKABLE void calibrationReady();
Q_INVOKABLE void calibrationCancel();
Q_INVOKABLE void calibrationUiTick();
Q_INVOKABLE QString calibrationInstruction() const;
Q_INVOKABLE QString calibrationStatus() const;
Q_INVOKABLE QString calibrationPhase() const;
Q_INVOKABLE int calibrationStateNumber() const;
Q_INVOKABLE int calibrationSeconds() const;
Q_INVOKABLE QString calibrationReportPath() const;
// AKM END
```

Add under `private:`:

```cpp
// AKM ADD
QuestCalibration calibration_;
// AKM END
```

## 5. `GazeboOpenXR.cc`: method implementations

```cpp
// AKM ADD
void GazeboOpenXR::calibirateQuest()
{
    // Start only if the VR session is alive and tracking is available.
    if (!runtime_.IsSessionRunning()) {
        PostStatus("Please start VR Session before calibration");
        return;
    }
    calibration_.calibirateQuest();
}
void GazeboOpenXR::calibrationReady() { calibration_.ReadyForState(); }
void GazeboOpenXR::calibrationCancel() { calibration_.Cancel(); }
void GazeboOpenXR::calibrationUiTick() { calibration_.Tick(); }
QString GazeboOpenXR::calibrationInstruction() const
{ return QString::fromStdString(calibration_.GetSnapshot().instruction); }
QString GazeboOpenXR::calibrationStatus() const
{ return QString::fromStdString(calibration_.GetSnapshot().status); }
QString GazeboOpenXR::calibrationPhase() const
{ return QString::fromStdString(calibration_.GetSnapshot().phase); }
int GazeboOpenXR::calibrationStateNumber() const
{ return calibration_.GetSnapshot().state; }
int GazeboOpenXR::calibrationSeconds() const
{ return calibration_.GetSnapshot().seconds; }
QString GazeboOpenXR::calibrationReportPath() const
{ return QString::fromStdString(calibration_.GetSnapshot().resultPath); }
// AKM END
```

Register the observer ONCE, **after** `GazeboOpenXR` and its member `calibration_` have been constructed, e.g. inside the existing constructor body (the exact location depends on your current class):

```cpp
// AKM ADD
runtime_.SetCalibrationPoseObserver([this](const XrPosef& headPose) {
    calibration_.AddOpenXRPose(headPose);
});
// AKM END
```

Do **not** access QML objects in this observer: it runs on the rendering thread.

## 6. QML

Add the contents of `qml/AutoCalibrationPanel.qml.txt` DIRECTLY under the **STOP CONTINUOUS TEST** button, inside its existing ColumnLayout / layout container. The snippet assumes that QML calls its plugin object `GazeboOpenXR`; replace this object name with the exact object used in your existing button bindings. Do not add an extra top-level QML root. Text shown in QML and terminal is English for reliable code examples; replace `Step::label` strings with Burmese text if preferred.

State instructions are emitted *before* the state begins. The user moves to the requested pose, presses READY, then the 0-to-30 second counter begins. The engine automatically finishes the state at 30 seconds, emits the next instruction in terminal and QML, and waits for another READY. Without READY, no time is counted. This prevents contaminating the sample window with walking/turning.

## 7. CMakeLists.txt

Add the source file to the **existing** `add_library(GazeboOpenXR ...)` source list:

```cmake
# AKM ADD
src/QuestCalibration.cc
# AKM END
```

If `gz-math7` is not already linked on `GazeboOpenXR`, add:

```cmake
# AKM ADD
find_package(gz-math7 REQUIRED)
# AKM END
```

and in its existing `target_link_libraries(GazeboOpenXR PRIVATE ...)` add:

```cmake
# AKM ADD
gz-math7::gz-math7
# AKM END
```

Ensure the project builds with **C++17** for std::filesystem:

```cmake
# AKM ADD
set_target_properties(GazeboOpenXR PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
# AKM END
```

Keep explicit MOC for `GazeboOpenXR.hh` as your existing project already does. `QuestCalibration` is plain C++, does **not** need MOC.

## 8. Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j8
```

## 9. Output storage

`$XDG_CONFIG_HOME/gazebo_openxr/quest_calibration.json` or, by default, `~/.config/gazebo_openxr/quest_calibration.json`.

A previous successful JSON is backed up as `quest_calibration.json.bak` before replacement; failed runs go into `quest_calibration_last_attempt.json`, leaving the successful file intact. Stores 24 mean tracking poses (FLU), measured axis deltas, sample counts, stability, validity, LOCAL tracking-space label, timestamp, and pass/fail. No raw sensor history or user ID is saved. A failed report is also persisted for debugging in `quest_calibration_last_attempt.json` and is marked `passed:false`. Nothing is automatically applied to the Gazebo camera; further transform estimation and verification are required.

## 10. Safety and accuracy

- 24 holds x 30 seconds = **12 minutes**, excluding travel / repositioning time.
- ±90-degree head pitch/roll and ±1m vertical movement can be physically impractical or risky. Do not force these poses, especially while standing and wearing the headset. If unsafe, cancel and revise the desired target amplitudes or use controllers/room-scale references instead.
- Exact 90 degrees and 1m are requested targets; test acceptance currently requires at least 65% of the target magnitude and 1.2x dominance along the expected axis, as well as stable holds and neutral returns. Tune tolerances only after real-world validation; passing does not mean a full arbitrary coordinate transform has been learned.
- Headset tracking `LOCAL` origin can be reset/recentered; calibration must restart after reset.
- Rotation and position stages are collected, validated and stored. The program deliberately does NOT auto-correct invalid handedness or change camera matrices. This is a **calibration capture + quality check** stage, not a fully solved 6DoF alignment estimator.
