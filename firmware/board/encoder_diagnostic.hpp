#pragma once
// Offline architecture only. No driver headers, I/O, pin allocation or motor API.
#include <array>
#include <cstdint>
#include <limits>
namespace qwp::diagnostic {
enum class Evidence { unknown, documented, measured };
enum class Decoder { unknown, x1, x2, x4 };
struct BoardPlan {
    // OWNER-REPORTED CONNECTED routing, not verified colored-lead functions.
    int motor_pwm=18, motor_in1=19, motor_in2=21;
    int proposed_a=22, proposed_b=23;
    std::array<int,8> other_reserved{{-1,-1,-1,-1,-1,-1,-1,-1}};
    Evidence exact_board=Evidence::unknown, lead_functions=Evidence::unknown;
    Evidence supply_compatibility=Evidence::unknown, output_levels=Evidence::unknown;
    Evidence independent_motor_isolation=Evidence::unknown;
    Decoder decoder=Decoder::unknown;
    // No supply voltage, pullup, filter, CPR, speed, gain or angle default.
};
enum Blocker : std::uint32_t {
    compile_only=1u, board_unknown=2u, leads_unknown=4u, supply_unknown=8u,
    logic_unknown=16u, isolation_unknown=32u, decoder_unknown=64u,
    pin_conflict=128u, invalid_pin=256u
};
constexpr bool candidate_pin_allowed(int p) noexcept {
    // Conservative policy excludes flash/PSRAM6..11/16/17, straps0/2/5/12/15,
    // JTAG12..15 and console UART1/3.
    // A chip-level policy only; exact module/development-board availability unknown.
    return p==4 || (p>=18 && p<=19) ||
           (p>=21 && p<=23) || (p>=25 && p<=27) || (p>=32 && p<=39);
}
inline std::uint32_t blockers(const BoardPlan& p) noexcept {
    std::uint32_t result=compile_only; // Deliberately never an allocation permit.
    if(p.exact_board!=Evidence::measured)result|=board_unknown;
    if(p.lead_functions!=Evidence::measured)result|=leads_unknown;
    if(p.supply_compatibility!=Evidence::measured)result|=supply_unknown;
    if(p.output_levels!=Evidence::measured)result|=logic_unknown;
    if(p.independent_motor_isolation!=Evidence::measured)result|=isolation_unknown;
    if(p.decoder==Decoder::unknown)result|=decoder_unknown;
    std::array<int,13> pins{{p.motor_pwm,p.motor_in1,p.motor_in2,p.proposed_a,p.proposed_b,
        p.other_reserved[0],p.other_reserved[1],p.other_reserved[2],p.other_reserved[3],
        p.other_reserved[4],p.other_reserved[5],p.other_reserved[6],p.other_reserved[7]}};
    for(unsigned i=0;i<pins.size();++i){
        if(i>=5 && pins[i]==-1)continue;
        if(!candidate_pin_allowed(pins[i]) || (i<3 && pins[i]>=34))result|=invalid_pin;
        for(unsigned j=0;j<i;++j)if(pins[i]==pins[j])result|=pin_conflict;
    }
    return result;
}
inline constexpr bool physical_allocation_supported=false;
inline constexpr bool motor_enable_supported=false;
struct Sample {std::uint64_t time_us,continuity;std::int64_t count;bool valid;};
struct UnavailableSource {
    Sample sample() const noexcept {return {0,0,0,false};}
};
enum class Fault { none, policy_unset, invalid_sample, clock, continuity, gap, count_overflow };
struct CountObserver {
    explicit CountObserver(std::uint64_t explicitly_supplied_max_gap_us) noexcept
        :max_gap_us(explicitly_supplied_max_gap_us) {
        if(!max_gap_us)fault=Fault::policy_unset;
    }
    const std::uint64_t max_gap_us; // Must be justified for future real scheduling.
    Fault fault=Fault::none;
    Sample last{0,0,0,false};
    bool has_sample=false, has_delta=false;
    std::int64_t delta=0;
    void observe(Sample s) noexcept {
        has_delta=false;
        if(fault!=Fault::none)return;
        if(!s.valid || !s.continuity){fault=Fault::invalid_sample;return;}
        if(has_sample){
            if(s.continuity!=last.continuity){fault=Fault::continuity;return;}
            if(s.time_us<last.time_us || (s.time_us==last.time_us && s.count!=last.count)){
                fault=Fault::clock;return;
            }
            if(s.time_us==last.time_us)return; // Identical read is not new evidence.
            if(s.time_us-last.time_us>=max_gap_us){fault=Fault::gap;return;}
            if((last.count>0 && s.count<std::numeric_limits<std::int64_t>::min()+last.count) ||
               (last.count<0 && s.count>std::numeric_limits<std::int64_t>::max()+last.count)){
                fault=Fault::count_overflow;return;
            }
            delta=s.count-last.count;
            has_delta=true;
        }
        last=s;has_sample=true;
    }
};
} // namespace qwp::diagnostic
