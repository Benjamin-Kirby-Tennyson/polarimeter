#pragma once
#include "encoder_diagnostic.hpp"
namespace qwp::diagnostic {
struct TestResult {unsigned passed=0,failed=0;const char* first_failure=nullptr;};
inline TestResult selftest() noexcept {
    TestResult r;
    const auto check=[&](bool ok,const char* name){
        if(ok)++r.passed;else{++r.failed;if(!r.first_failure)r.first_failure=name;}
    };
    BoardPlan p;
    check(blockers(p)==127u,"reported routing retains all evidence blockers");
    check(!physical_allocation_supported&&!motor_enable_supported,"no physical backend exists");
    p.other_reserved[0]=22;
    check((blockers(p)&pin_conflict)!=0,"I2C SCL reservation conflicts with proposed A");
    p.other_reserved[0]=23;
    check((blockers(p)&pin_conflict)!=0,"SPI MOSI reservation conflicts with proposed B");
    p.other_reserved[0]=18;
    check((blockers(p)&pin_conflict)!=0,"SPI clock conflicts with reported PWM");
    p.other_reserved[0]=-1;p.proposed_b=p.proposed_a;
    check((blockers(p)&pin_conflict)!=0,"A/B cannot share a pin");
    p=BoardPlan{};p.proposed_a=6;
    check((blockers(p)&invalid_pin)!=0,"flash pin rejected");
    p.proposed_a=24;
    check((blockers(p)&invalid_pin)!=0,"nonexistent GPIO rejected");
    p=BoardPlan{};p.motor_pwm=34;
    check((blockers(p)&invalid_pin)!=0,"input-only pin rejected for output role");
    p=BoardPlan{};p.exact_board=p.lead_functions=p.supply_compatibility=p.output_levels=p.independent_motor_isolation=Evidence::measured;
    p.decoder=Decoder::x4;
    check(blockers(p)==compile_only,"hypothetical evidence does not enable this image");
    UnavailableSource source;
    check(!source.sample().valid,"no actual encoder read");
    CountObserver unset(0);unset.observe({0,1,0,true});
    check(unset.fault==Fault::policy_unset&&!unset.has_sample,"timing policy is required");
    CountObserver c(20000);c.observe({0,1,100,true});
    check(c.has_sample&&!c.has_delta,"first raw sample is not a zero or angle reference");
    c.observe({5000,1,110,true});
    check(c.has_delta&&c.delta==10,"positive raw delta");
    c.observe({10000,1,105,true});
    check(c.has_delta&&c.delta==-5,"negative raw delta without physical direction claim");
    c.observe({10000,1,105,true});
    check(!c.has_delta&&c.fault==Fault::none,"duplicate sample supplies no new evidence");
    c.observe({10000,1,106,true});
    check(c.fault==Fault::clock&&!c.has_delta,"contradictory same time");
    c.observe({15000,1,105,true});
    check(c.fault==Fault::clock&&c.last.time_us==10000,"fault cannot auto recover");
    CountObserver reset(20000);reset.observe({0,1,0,true});reset.observe({5000,2,1,true});
    check(reset.fault==Fault::continuity,"counter reset invalidates continuity");
    CountObserver gap(20000);gap.observe({0,1,0,true});gap.observe({20000,1,1,true});
    check(gap.fault==Fault::gap,"sample gap equality rejected");
    CountObserver back(20000);back.observe({100,1,0,true});back.observe({99,1,1,true});
    check(back.fault==Fault::clock,"backwards clock");
    CountObserver invalid(20000);invalid.observe(source.sample());
    check(invalid.fault==Fault::invalid_sample&&!invalid.has_sample,"unavailable source is invalid");
    for(const int sign:std::array<int,2>{{-1,1}}){
        CountObserver overflow(20000);
        const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
        overflow.observe({0,1,sign>0?lo:hi,true});overflow.observe({1,1,sign>0?hi:lo,true});
        check(overflow.fault==Fault::count_overflow&&!overflow.has_delta,"signed delta overflow");
    }
    return r;
}
} // namespace qwp::diagnostic
