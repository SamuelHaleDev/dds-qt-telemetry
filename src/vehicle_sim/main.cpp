// vehicle_sim: publishes simulated vehicle state on a DDS topic.
//
// TODO: write the publisher. The steps, in order:
//   1. Create a dds::domain::DomainParticipant on domain 0.
//   2. Create a dds::topic::Topic<Telemetry::VehicleState> with a name.
//   3. Create a dds::pub::Publisher and a dds::pub::DataWriter for the topic.
//   4. In a loop, fill in a VehicleState sample and write() it, then sleep.
//
// Reference: .deps/cyclonedds-cxx/examples/helloworld/publisher.cpp

#include <iostream>

#include "dds/dds.hpp"
#include "VehicleState.hpp"

int main()
{
    std::cout << "vehicle_sim: not implemented yet" << std::endl;
    return 0;
}
