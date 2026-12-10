// dashboard: Qt Quick window that will show live vehicle state from DDS.
//
// TODO: add a QObject "bridge" class that
//   1. owns the DDS participant, topic, subscriber and DataReader,
//   2. exposes the latest values to QML with Q_PROPERTY and NOTIFY signals,
//   3. gets samples onto the Qt GUI thread safely (DDS listeners run on a
//      DDS thread, QML objects live on the GUI thread).
// Then make it available to QML and bind to it in Main.qml.

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "TelemetryBridge.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, [] { QCoreApplication::exit(1); }, Qt::QueuedConnection);
	TelemetryBridge bridge;
    bridge.setSpeed(0.0); // Initialize speed to 0.0
    engine.rootContext()->setContextProperty("telemetry", &bridge);
    engine.loadFromModule("Dashboard", "Main");

    return app.exec();
}
