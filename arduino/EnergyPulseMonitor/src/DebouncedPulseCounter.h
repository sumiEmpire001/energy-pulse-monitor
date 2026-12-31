#ifndef LORD_SUMI_DEBOUNCED_PULSE_COUNTER_H
#define LORD_SUMI_DEBOUNCED_PULSE_COUNTER_H
#include <stdint.h>
namespace energy {
// Fixed-memory ISR helper. Protect restore/reset/snapshot according to the board's
// interrupt model; on dual-core boards use a platform critical section.
class DebouncedPulseCounter {
 public:
  explicit DebouncedPulseCounter(uint32_t min_interval_us):min_interval_us_(min_interval_us),last_accepted_us_(0U),count_(0U),have_pulse_(false),valid_(min_interval_us>0U&&min_interval_us<0x80000000UL),overflowed_(false){}
  bool configuration_valid()const{return valid_;}
  bool on_pulse(uint32_t now_us){
    if(!valid_||overflowed_)return false;
    if(have_pulse_&&static_cast<uint32_t>(now_us-last_accepted_us_)<min_interval_us_)return false;
    if(count_==UINT32_MAX){overflowed_=true;return false;}
    last_accepted_us_=now_us;have_pulse_=true;++count_;return true;
  }
  uint32_t snapshot()const{return count_;}
  bool overflowed()const{return overflowed_;}
  // Restore a persisted counter snapshot while interrupts are disabled.
  bool restore(uint32_t count,uint32_t last_accepted_us,bool have_pulse){
    if(!valid_||(!have_pulse&&count!=0U))return false;
    count_=count;last_accepted_us_=last_accepted_us;have_pulse_=have_pulse;overflowed_=(count==UINT32_MAX);return true;
  }
  // Call only inside the same critical section used by the ISR on the target board.
  void reset(){count_=0U;have_pulse_=false;last_accepted_us_=0U;overflowed_=false;}
 private:uint32_t min_interval_us_,last_accepted_us_;volatile uint32_t count_;bool have_pulse_,valid_,overflowed_;
};
}
#endif
