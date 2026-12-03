# energy-pulse-monitor

Converts cumulative meter pulses into energy usage and estimated costs using decimal arithmetic. First reading establishes baseline; resets are rejected. This is not a billing-grade meter and does not persist data.

## Requirements and tests

Python 3.10+; standard library only.

```bash
python -m unittest discover -s tests -v
```

The Python Decimal implementation remains the reference for exact tariff arithmetic.

## Arduino / ESP32 C++ implementation

The C++11 `arduino/EnergyPulseMonitor/src/EnergyPulseMonitor.h` provides baseline handling, accumulated pulse-to-kWh calculations, overflow checks and approximate tariff estimates. It now accepts a wrapping 32-bit monotonic seconds clock using unsigned elapsed-time arithmetic, while rejecting duplicate and ambiguous/backward intervals of at least half the counter range. The cumulative pulse input is still 64-bit and must be extended safely by the ISR/application; a raw 32-bit ISR counter can wrap and must not be passed as an ever-increasing 64-bit count without a wrap adapter.

The `PulseIndicator` sketch counts isolated logic-level pulses (Uno D2; ESP32 GPIO27) and displays activity on an LED (Uno D8; ESP32 GPIO18). Use only a safely isolated pulse output or test button. **Never connect GPIO to live AC mains.** Debouncing, persistent counters, metering calibration and hardware validation remain required. C++ uses floating point, unlike Python Decimal, so its tariff is approximate and not suitable for billing.

```sh
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure
```

Host tests cover normal accumulation, invalid counters, duplicate/backward timestamps and 32-bit clock rollover. Firmware and metering hardware require separate board/device validation.
