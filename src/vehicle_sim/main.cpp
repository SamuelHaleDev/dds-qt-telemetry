// vehicle_sim: publishes simulated vehicle state on a DDS topic.

#include <chrono>
#include <iostream>
#include <thread>

#include "dds/dds.hpp"
#include "VehicleState.hpp"

int main()
{
	try {
		dds::domain::DomainParticipant participant(0);

		dds::topic::Topic<Telemetry::VehicleState> topic(participant, "VehicleState_Msg");

		dds::pub::Publisher publisher(participant);
		dds::pub::qos::DataWriterQos qos = publisher.default_datawriter_qos();
		qos << dds::core::policy::Liveliness::Automatic(dds::core::Duration::from_secs(1));
		dds::pub::DataWriter<Telemetry::VehicleState> writer(publisher, topic, qos);

		double speed = 50.0;

		while (true) {
			Telemetry::VehicleState sample;
			
			speed = speed + 1 > 120 ? 0.0 : speed + 1; // Reset speed to 0 if it exceeds 120

			sample.speed(speed);
			sample.steeringAngle(10.0); 
			sample.assistMode(1);

			writer.write(sample);
			std::cout << "Published VehicleState: speed=" << sample.speed()
				<< ", steeringAngle=" << sample.steeringAngle()
				<< ", assistMode=" << sample.assistMode() << std::endl;

			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}

		return 0;

	}
	catch (const dds::core::Exception& e) {
		std::cerr << "=== [Publisher] Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}
}
