# energy-pulse-monitor

Converts cumulative isolated meter pulses into energy and estimated cost. The Python Decimal implementation is preserved. The C++11 meter uses floating point and is not billing-grade.

## Debounced interrupt pulse capture

`DebouncedPulseCounter.h` adds a fixed-memory helper for GPIO interrupt capture. Configure a minimum pulse interval in microseconds, call `on_pulse(micros())` from the ISR, and read `snapshot()` with interrupts briefly disabled on single-core Arduino targets. The unsigned subtraction handles one 32-bit micros() rollover provided pulse events arrive more frequently than half the timer range. The counter itself is 32-bit and wraps naturally; consumers must take snapshots frequently enough to avoid ambiguous multiple wraps.

The debounce threshold must be calibrated to the meter's documented pulse width/rate. Too large a threshold silently drops legitimate pulses; too small a threshold allows contact bounce/noise. The helper is not thread-safe for arbitrary RTOS tasks; use a critical section or atomic snapshot on multicore ESP32 applications.

## Board example

The existing sketch uses Uno D2 / ESP32 GPIO27 for isolated logic-level pulses and Uno D8 / ESP32 GPIO18 for an LED. Never connect GPIO to mains. Use an appropriately rated, certified isolated pulse interface and verify voltage levels. Physical meter calibration, the cumulative meter timestamp now uses unsigned elapsed-time validation, and the sketch passes raw millis() so its 32-bit rollover is accepted when sampled at least once per 2^31 ms. Nonvolatile total storage, tamper detection and billing certification are out of scope.

## Tests

```sh
python -m unittest discover -s tests -v
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

Host tests do not verify electrical safety or hardware. The C++ tariff estimate is approximate; use decimal arithmetic and audited metering equipment for billing.
