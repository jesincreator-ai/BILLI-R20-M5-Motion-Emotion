# M5 — Motion & Emotion

**BILLI R-20 · Native C++17 · ESP-IDF target · Offline-first**

Expression and animation state separated from display drivers. Real rendering requires verified display model, wiring and ESP-IDF adapter.

## Host build
```sh
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Rules
- Eight managers are local software components on one ESP32, not cloud agents.
- No cloud APIs or internet dependency at runtime.
- Portable C++ core; ESP-IDF hardware adapters are separate.
- Unavailable hardware must be represented by interfaces and mocks.
- Host tests do not prove physical hardware operation.

## Status
Initial software foundation committed. Full manager behaviour, cross-manager integration, verified ESP-IDF build and physical validation remain in progress.
