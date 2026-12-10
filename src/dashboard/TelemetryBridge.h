#pragma once
#include <QObject>
#include <QTimer>
#include "dds/dds.hpp"
#include "VehicleState.hpp"

class TelemetryBridge : public QObject
{
	Q_OBJECT
		Q_PROPERTY(double speed READ speed NOTIFY speedChanged)

public:
	double speed() const { return m_speed; }
	void setSpeed(double value) {
		if (m_speed != value) {
			m_speed = value;
			emit speedChanged();
		}
	}

	TelemetryBridge(QObject* parent = nullptr)
		: QObject(parent)
	{
		connect(&m_timer, &QTimer::timeout, this, &TelemetryBridge::poll);
		m_timer.start(100); // Poll every 100 ms
	}

signals:
	void speedChanged();

private:
	double m_speed = 0.0;
	dds::domain::DomainParticipant m_participant{ 0 };
	dds::topic::Topic<Telemetry::VehicleState> m_topic{ m_participant, "VehicleState_Msg" };
	dds::sub::Subscriber m_subscriber{ m_participant };
	dds::sub::DataReader<Telemetry::VehicleState> m_reader{ m_subscriber, m_topic };
	QTimer m_timer;

	void poll()
	{
		auto samples = m_reader.take();
		for (const auto& s : samples) {
			if (s.info().valid()) {
				setSpeed(s.data().speed());
			}
		}
	}
};