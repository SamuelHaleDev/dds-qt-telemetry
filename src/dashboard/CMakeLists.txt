qt_add_executable(dashboard main.cpp TelemetryBridge.h)

qt_add_qml_module(dashboard
    URI Dashboard
    VERSION 1.0
    QML_FILES Main.qml
)

target_link_libraries(dashboard PRIVATE Qt6::Quick CycloneDDS-CXX::ddscxx telemetry_types)
