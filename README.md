# energy-pulse-monitor

Converts cumulative meter pulses into energy usage and estimated costs. The first reading establishes a baseline. This is not a billing-grade meter and does not persist data.

## Python tests

Python 3.10+; standard library only.

```bash
python -m unittest discover -s tests -v
```

## Arduino / ESP32 C++ implementation

The Python decimal-based prototype is preserved. The C++11 `EnergyPulseMonitor.h` provides monotonic pulse checks, baseline readings, accumulated pulse-to-kWh calculations, overflow checks and approximate tariff estimates. C++ floating-point calculations are not appropriate for financial billing.

`DebouncedPulseCounter.h` provides fixed-memory interrupt pulse capture, configurable minimum pulse spacing and unsigned `micros()` rollover handling. It now supports restoring a persisted count snapshot and explicitly reports saturation rather than allowing the uint32 counter to wrap to zero. Restore/reset/snapshot must be protected with the same board-specific critical section used for ISR access. The class itself is not a cross-core lock.

The PulseIndicator sketch uses Uno D2/D8 or classic ESP32 GPIO27/GPIO18. Calibrate pulse spacing to the meter manufacturer's output specification. Use only a certified isolated low-voltage pulse interface. **Never connect Arduino or ESP32 GPIO to live AC mains.**

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

GitHub Actions attempts GCC/Clang host tests and Uno/ESP32 firmware compilation. Multiple timer wraps between observations, persistent storage integrity, physical meter calibration and billing accuracy remain outside scope. No physical meter hardware has been tested.