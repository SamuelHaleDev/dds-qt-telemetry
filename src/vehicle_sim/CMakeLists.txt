add_executable(vehicle_sim main.cpp)
target_link_libraries(vehicle_sim PRIVATE CycloneDDS-CXX::ddscxx telemetry_types)
