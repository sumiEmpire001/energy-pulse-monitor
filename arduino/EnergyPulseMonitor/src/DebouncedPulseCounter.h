#ifndef LORD_SUMI_DEBOUNCED_PULSE_COUNTER_H
#define LORD_SUMI_DEBOUNCED_PULSE_COUNTER_H
#include <stdint.h>
namespace energy {
// Fixed-memory ISR helper. Call on_pulse() only from the selected GPIO interrupt.
class DebouncedPulseCounter {
 public:
  explicit DebouncedPulseCounter(uint32_t min_interval_us)
    : min_interval_us_(min_interval_us), last_accepted_us_(0U),
      count_(0U), have_pulse_(false), valid_(min_interval_us > 0U &&
      min_interval_us < 0x80000000UL) {}
  bool configuration_valid() const { return valid_; }
  bool on_pulse(uint32_t now_us) {
    if (!valid_) return false;
    if (have_pulse_ && static_cast<uint32_t>(now_us - last_accepted_us_) < min_interval_us_)
      return false;
    last_accepted_us_ = now_us; have_pulse_ = true; ++count_; return true;
  }
  uint32_t snapshot() const { return count_; }
  void reset() { count_ = 0U; have_pulse_ = false; last_accepted_us_ = 0U; }
 private:
  uint32_t min_interval_us_, last_accepted_us_;
  volatile uint32_t count_;
  bool have_pulse_, valid_;
};
}
#endif
