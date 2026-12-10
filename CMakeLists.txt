cmake_minimum_required(VERSION 3.21)
project(dds_qt_telemetry LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CycloneDDS-CXX REQUIRED)
find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
qt_standard_project_setup(REQUIRES 6.5)

# Runs the IDL compiler on the topic types and wraps the generated C++ in a
# library target that both programs link against.
idlcxx_generate(TARGET telemetry_types FILES idl/VehicleState.idl WARNINGS no-implicit-extensibility)

add_subdirectory(src/vehicle_sim)
add_subdirectory(src/dashboard)
