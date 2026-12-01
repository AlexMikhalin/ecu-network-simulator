#include "ecu/Can.hpp"

#include <iostream>

int main()
{
    ecu::CanBus bus;
    ecu::CanNode engine(0x100U, bus);
    ecu::CanNode gateway(0x700U, bus);

    ecu::CanFrame telemetry{};
    telemetry.id = 0x123U;
    telemetry.dlc = 8U;
    telemetry.payload[0] = 42U;
    telemetry.payload[1] = 0x34U;

    if (!engine.transmit(telemetry)) {
        std::cerr << "Frame transmission failed\n";
        return 1;
    }

    ecu::CanFrame received{};
    if (!gateway.poll(received)) {
        std::cerr << "Gateway received no frame\n";
        return 1;
    }

    std::cout << "ECU network: gateway received CAN ID 0x"
              << std::hex << received.id << std::dec
              << ", CRC " << (ecu::validateCanFrame(received) ? "valid" : "invalid")
              << '\n';
    return 0;
}
