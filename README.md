# dds-qt-telemetry

A small learning project: a simulated vehicle publishes its state over DDS, and a Qt Quick dashboard subscribes and shows it live.

I'm building this to learn two things I haven't used at work: DDS (brokerless publish/subscribe with per-topic quality of service) and Qt (QML front end on a C++ backend). It is a learning build, not a polished product.

## Status

Working end to end. `vehicle_sim` publishes a `VehicleState` sample ten times a second, and `dashboard` shows speed, steering angle and assist mode as they arrive.

- [x] `VehicleState` topic type in IDL
- [x] `vehicle_sim` publishes simulated speed, steering and assist mode
- [x] `dashboard` shows the values live
- [x] Liveliness: dashboard notices when the publisher dies
- [ ] Reliable vs best-effort comparison

## How it works

- The dashboard's `TelemetryBridge` class owns the DDS reader and exposes each value to QML as a `Q_PROPERTY` with a change signal.
- Samples arrive in a DDS listener callback, which runs on a DDS thread. The callback emits a Qt signal over a queued connection, so the values are applied on the GUI thread.
- Both sides set a one-second liveliness QoS. With the default settings the dashboard took about ten seconds to notice a killed publisher; with this setting it shows "Publisher: lost" in about one.

## Layout

| Path | What it is |
|---|---|
| `idl/VehicleState.idl` | Topic type, compiled to C++ by the Cyclone DDS IDL compiler |
| `src/vehicle_sim/` | C++ console program that publishes vehicle state |
| `src/dashboard/` | Qt Quick app: C++ backend subscribes, QML displays |
| `scripts/setup-deps.ps1` | Downloads and builds Cyclone DDS into `.deps/` |
| `scripts/env.ps1` | Puts the DDS and Qt DLLs on `PATH` for the current window |

## Stack

- C++17, CMake
- [Eclipse Cyclone DDS](https://github.com/eclipse-cyclonedds/cyclonedds) 11.1.0 with the [C++ binding](https://github.com/eclipse-cyclonedds/cyclonedds-cxx)
- Qt 6.8 (Qt Quick / QML)
- Windows, Visual Studio 2022 (MSVC x64)

## Build

Prerequisites: git, CMake 3.21+, Visual Studio 2022 with the C++ workload, and Qt 6.8 for MSVC 2022 64-bit at `C:\Qt\6.8.3\msvc2022_64` (edit `CMakePresets.json` if yours is elsewhere).

```powershell
.\scripts\setup-deps.ps1
cmake --preset default
cmake --build --preset default
```

## Run

```powershell
. .\scripts\env.ps1
.\build\Release\vehicle_sim.exe
.\build\Release\dashboard.exe
```
