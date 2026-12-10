import QtQuick

// TODO: replace the placeholder text with bindings to the bridge object
// (speed, steering, assist mode, and a "publisher alive" indicator).
Window {
    width: 480
    height: 320
    visible: true
    title: "DDS Telemetry Dashboard"

    Text {
        anchors.centerIn: parent
        text: "Speed: " + telemetry.speed
        font.pixelSize: 24
    }
}
