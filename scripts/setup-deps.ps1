# Downloads and builds Cyclone DDS and its C++ binding into .deps\install.
# Needs: git, CMake, Visual Studio 2022 with the C++ workload.
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$deps = "$root\.deps"
$install = "$deps\install" -replace "\\", "/"
$tag = "11.1.0"

New-Item -ItemType Directory -Force $deps | Out-Null
Set-Location $deps

if (-not (Test-Path cyclonedds)) { git clone --depth 1 --branch $tag https://github.com/eclipse-cyclonedds/cyclonedds.git }
if (-not (Test-Path cyclonedds-cxx)) { git clone --depth 1 --branch $tag https://github.com/eclipse-cyclonedds/cyclonedds-cxx.git }

cmake -S cyclonedds -B build-c -G "Visual Studio 17 2022" -A x64 "-DCMAKE_INSTALL_PREFIX=$install" -DBUILD_EXAMPLES=ON -DENABLE_SSL=OFF -DENABLE_SECURITY=OFF -DBUILD_TESTING=OFF
cmake --build build-c --config Release --target install --parallel

cmake -S cyclonedds-cxx -B build-cxx -G "Visual Studio 17 2022" -A x64 "-DCMAKE_INSTALL_PREFIX=$install" "-DCMAKE_PREFIX_PATH=$install" -DBUILD_EXAMPLES=ON -DBUILD_TESTING=OFF
cmake --build build-cxx --config Release --target install --parallel
