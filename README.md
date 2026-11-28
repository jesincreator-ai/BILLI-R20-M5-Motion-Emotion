# M5 — Motion & Emotion

**BILLI R-20 · Native C++17 · ESP-IDF target · Offline-first**

Expression and animation state separated from display drivers. Real rendering requires verified display model, wiring and ESP-IDF adapter.

## Build and test on a computer

```sh
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Architecture rules
- All managers are local software components coordinated on one ESP32; they are not separate cloud agents.
- No runtime cloud API, online inference, Wi-Fi or internet dependency.
- Portable C++ core with host-side tests; ESP-IDF hardware adapters are separate.
- Hardware not currently owned must be represented by interfaces and mocks, never falsely reported as operational.
- The shared protocol is versioned and bounded for ESP32 memory constraints.
- Physical robot behaviour requires hardware-specific verification; a passing host test is not a hardware test.

## Repository status
This repository contains the initial software foundation. The full manager behaviour, verified ESP-IDF build, cross-manager integration and physical validation are ongoing milestones.
