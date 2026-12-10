#pragma once
#include <QObject>
#include <QTimer>
#include "dds/dds.hpp"
#include "VehicleState.hpp"

class TelemetryBridge : public QObject
{
	Q_OBJECT
		Q_PROPERTY(double speed READ speed NOTIFY speedChanged)
		Q_PROPERTY(bool publisherAlive READ publisherAlive NOTIFY publisherAliveChanged)

public:
	double speed() const { return m_speed; }
	void setSpeed(double value) {
		if (m_speed != value) {
			m_speed = value;
			emit speedChanged();
		}
	}

	bool publisherAlive() const { return m_publisherAlive; }
	void setPublisherAlive(bool value) {
		if (m_publisherAlive != value) {
			m_publisherAlive = value;
			emit publisherAliveChanged();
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
	void publisherAliveChanged();

private:
	static dds::sub::qos::DataReaderQos readerQos(const dds::sub::Subscriber& subscriber)
	{
		dds::sub::qos::DataReaderQos qos = subscriber.default_datareader_qos();
		qos << dds::core::policy::Liveliness::Automatic(dds::core::Duration::from_secs(1));
		return qos;
	}


	double m_speed = 0.0;
	bool m_publisherAlive = false;
	dds::domain::DomainParticipant m_participant{ 0 };
	dds::topic::Topic<Telemetry::VehicleState> m_topic{ m_participant, "VehicleState_Msg" };
	dds::sub::Subscriber m_subscriber{ m_participant };
	dds::sub::DataReader<Telemetry::VehicleState> m_reader{ m_subscriber, m_topic, readerQos(m_subscriber) };
	QTimer m_timer;

	void poll()
	{
		auto samples = m_reader.take();
		for (const auto& s : samples) {
			if (s.info().valid()) {
				setSpeed(s.data().speed());
			}
		}
		setPublisherAlive(m_reader.liveliness_changed_status().alive_count() > 0);
	}
};