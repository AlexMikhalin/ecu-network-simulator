#include "ecu/Can.hpp"

#include <iostream>

namespace {

int failures = 0;

void expect(bool condition, const char* name)
{
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    } else {
        std::cout << "PASS: " << name << '\n';
    }
}

} // namespace

int main()
{
    ecu::CanBus bus;
    ecu::CanNode engine(0x100U, bus);
    ecu::CanNode gateway(0x700U, bus);

    ecu::CanFrame frame{};
    frame.id = 0x123U;
    frame.payload[0] = 42U;
    frame.dlc = 8U;

    expect(engine.transmit(frame), "engine transmits frame");

    ecu::CanFrame received{};
    expect(gateway.poll(received), "gateway receives frame");
    expect(received.id == 0x123U, "CAN arbitration ID is preserved");
    expect(ecu::validateCanFrame(received), "CAN frame CRC is valid");

    received.payload[0] ^= 0xffU;
    expect(!ecu::validateCanFrame(received), "CAN frame CRC rejects corruption");

    ecu::RingBuffer<2U> ring;
    expect(ring.push(frame), "ring accepts first frame");
    expect(ring.push(frame), "ring accepts second frame");
    expect(!ring.push(frame), "ring rejects overflow");
    expect(ring.dropped() == 1U, "ring counts dropped frame");

    return failures == 0 ? 0 : 1;
}
