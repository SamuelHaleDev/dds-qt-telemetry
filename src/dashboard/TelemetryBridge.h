#pragma once
#include <QObject>
#include "dds/dds.hpp"
#include "VehicleState.hpp"

class TelemetryBridge : public QObject
{
	Q_OBJECT
		Q_PROPERTY(double speed READ speed NOTIFY speedChanged)
		Q_PROPERTY(bool publisherAlive READ publisherAlive NOTIFY publisherAliveChanged)
		Q_PROPERTY(double steeringAngle READ steeringAngle NOTIFY steeringAngleChanged)
		Q_PROPERTY(long assistMode READ assistMode NOTIFY assistModeChanged)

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

	double steeringAngle() const { return m_steeringAngle; }
	void setSteeringAngle(double value) {
		if (m_steeringAngle != value) {
			m_steeringAngle = value;
			emit steeringAngleChanged();
		}
	}

	long assistMode() const { return m_assistMode; }
	void setAssistMode(long value) {
		if (m_assistMode != value) {
			m_assistMode = value;
			emit assistModeChanged();
		}
	}

	TelemetryBridge(QObject* parent = nullptr)
		: QObject(parent)
	{
		connect(this, &TelemetryBridge::sampleReceived, this, &TelemetryBridge::applySample, Qt::QueuedConnection);
		connect(this, &TelemetryBridge::livelinessReceived, this, &TelemetryBridge::setPublisherAlive, Qt::QueuedConnection);

		m_reader.listener(&m_listener, dds::core::status::StatusMask::data_available() | dds::core::status::StatusMask::liveliness_changed());
	}

	~TelemetryBridge() {
		m_reader.listener(nullptr, dds::core::status::StatusMask::none());
	}

signals:
	void speedChanged();
	void publisherAliveChanged();
	void steeringAngleChanged();
	void assistModeChanged();
	void sampleReceived(double speed, double steeringAngle, int assistMode);
	void livelinessReceived(bool alive);

private:
	class Listener : public dds::sub::NoOpDataReaderListener<Telemetry::VehicleState>
	{
	public:
		explicit Listener(TelemetryBridge* bridge) : m_bridge(bridge) {}

		void on_data_available(dds::sub::DataReader<Telemetry::VehicleState>& reader) override
		{
			auto samples = reader.take();
			for (const auto& s : samples) {
				if (s.info().valid()) {
					emit m_bridge->sampleReceived(s.data().speed(), s.data().steeringAngle(), s.data().assistMode());
				}
			}
		}

		void on_liveliness_changed(dds::sub::DataReader<Telemetry::VehicleState>&,
			const dds::core::status::LivelinessChangedStatus& status) override
		{
			emit m_bridge->livelinessReceived(status.alive_count() > 0);
		}

	private:
		TelemetryBridge* m_bridge;
	};


	static dds::sub::qos::DataReaderQos readerQos(const dds::sub::Subscriber& subscriber)
	{
		dds::sub::qos::DataReaderQos qos = subscriber.default_datareader_qos();
		qos << dds::core::policy::Liveliness::Automatic(dds::core::Duration::from_secs(1));
		return qos;
	}

	double m_speed = 0.0;
	bool m_publisherAlive = false;
	double m_steeringAngle = 0.0;
	long m_assistMode = 0;
	dds::domain::DomainParticipant m_participant{ 0 };
	dds::topic::Topic<Telemetry::VehicleState> m_topic{ m_participant, "VehicleState_Msg" };
	dds::sub::Subscriber m_subscriber{ m_participant };
	dds::sub::DataReader<Telemetry::VehicleState> m_reader{ m_subscriber, m_topic, readerQos(m_subscriber) };
	Listener m_listener{ this };

	void applySample(double speed, double steeringAngle, int assistMode)
	{
		setSpeed(speed);
		setSteeringAngle(steeringAngle);
		setAssistMode(assistMode);
	}
};