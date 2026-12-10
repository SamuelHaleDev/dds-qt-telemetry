import QtQuick

Window {
    width: 480
    height: 320
    visible: true
    title: "DDS Telemetry Dashboard"

    Column {
        anchors.centerIn: parent
        spacing: 12

        Text {
            text: "Speed: " + telemetry.speed
            font.pixelSize: 24
        }

        Text {
            text: telemetry.publisherAlive ? "Publisher: alive" : "Publisher: lost"
            font.pixelSize: 24
        }

        Text {
            text: "Steering Angle: " + telemetry.steeringAngle
            font.pixelSize: 24
        }

        Text {
            text: "Assist Mode: " + telemetry.assistMode
            font.pixelSize: 24
        }
    }
}
