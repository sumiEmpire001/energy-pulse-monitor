#include <cassert>
#include <cmath>
#include <limits>
#include "EnergyPulseMonitor.h"
#include "DebouncedPulseCounter.h"
int main(){
 using namespace energy;Meter m(1000,150);Report baseline=m.record(1,200);assert(baseline.valid&&baseline.energy_kwh==0);
 Report second=m.record(2,700);assert(second.valid&&second.delta_pulses==500);assert(fabs(second.energy_kwh-0.5)<1e-9&&fabs(second.estimated_cost-75.0)<1e-9);
 assert(!m.record(3,699).valid&&!m.record(2,701).valid);assert(m.record(4,700).valid);Meter bad(0);assert(!bad.record(1,100).valid);Meter neg(100,-1);assert(!neg.record(1,100).valid);Meter nan(100,std::numeric_limits<double>::quiet_NaN());assert(!nan.record(1,100).valid);
 DebouncedPulseCounter counter(5000U);assert(counter.configuration_valid());assert(counter.on_pulse(10000U));assert(!counter.on_pulse(12000U));assert(counter.on_pulse(15000U));assert(counter.snapshot()==2U);
 DebouncedPulseCounter wrap(11U);assert(wrap.on_pulse(0xFFFFFFF8UL));assert(!wrap.on_pulse(2U));assert(wrap.on_pulse(3U));assert(wrap.snapshot()==2U);assert(!DebouncedPulseCounter(0U).configuration_valid());
 DebouncedPulseCounter restored(10U);assert(restored.restore(UINT32_MAX,100U,true));assert(restored.snapshot()==UINT32_MAX&&restored.overflowed());assert(!restored.on_pulse(200U));restored.reset();assert(restored.snapshot()==0U&&!restored.overflowed());assert(restored.on_pulse(210U));
 assert(!restored.restore(1U,0U,false));
 Meter rollover(1000,0);assert(rollover.record(0xFFFFFF00UL,10U).valid);Report after_wrap=rollover.record(0x000002E8UL,11U);assert(after_wrap.valid&&after_wrap.delta_pulses==1U);
}
