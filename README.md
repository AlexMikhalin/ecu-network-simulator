# ECU Network Simulator

A hardware-independent C++17 simulator for a network of embedded control units.
The project models CAN traffic, fixed-size queues, fault injection, OTA-style
firmware transfer, and bootloader rollback.

## Build

Requirements: CMake 3.20+ and a C++17 compiler.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\app\Debug\ecu_sim.exe
```

## Roadmap

1. Simulated CAN bus and ECU nodes
2. Ring-buffer receive and transmit queues
3. OTA chunk protocol and acknowledgements
4. Dual-slot firmware storage
5. CRC validation and automatic rollback
6. Deterministic fault injection and stress tests
