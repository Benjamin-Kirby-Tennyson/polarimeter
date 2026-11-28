#pragma once
// ASSUMED_INSTALLED_SIMULATION plant; invented motor constants, not device I/O.
#include "motion.hpp"
namespace qwp {
struct PlantFixtureConfig {double gain,tau,ratio,friction,backlash,offset,max_dt;
std::int64_t counts;
int mesh_sign,encoder_sign;
};
struct PlantFixture {
    explicit PlantFixture(PlantFixtureConfig p):p(p){if(p.ratio<=0||p.tau<=0||p.counts<=0||p.max_dt<=0||(p.mesh_sign!=1&&p.mesh_sign!=-1)||(p.encoder_sign!=1&&p.encoder_sign!=-1))throw std::runtime_error("plant fixture");
    }
    PlantFixtureConfig p;
double gearbox_angle=0,gearbox_velocity=0,qwp=0,load=0;
bool stalled=false;
    std::uint32_t random_state=12;
int noise=0;
    void step(double dt,double duty){
        if(finite(dt)<=0||dt>p.max_dt||std::abs(finite(duty))>1)throw std::runtime_error("plant dt/duty");
        if(stalled){gearbox_velocity=0;
return;
        }
        const double net=finite(duty-load);
const double drive=std::copysign(std::max(0.0,std::abs(net)-p.friction),net);
        const double target=p.gain*drive,decay=std::exp(-dt/p.tau),old=gearbox_velocity;
        gearbox_velocity=finite(target+(old-target)*decay);
        gearbox_angle=finite(gearbox_angle+target*dt+(old-target)*p.tau*(1-decay));
        const double ideal=p.mesh_sign*gearbox_angle/p.ratio;
        qwp=clamp(qwp,ideal-p.backlash/2,ideal+p.backlash/2);
    }
    RawSample sample(std::uint64_t now,const std::string& continuity,bool valid=true){
        const double scaled=std::nearbyint(finite(gearbox_angle*p.counts/360));
        if(scaled<=static_cast<double>(std::numeric_limits<std::int64_t>::min())||scaled>=static_cast<double>(std::numeric_limits<std::int64_t>::max()))throw std::runtime_error("plant count range");
        random_state=random_state*1664525u+1013904223u;
        const int n=noise?static_cast<int>(random_state%static_cast<unsigned>(2*noise+1))-noise:0;
        return RawSample{now,p.encoder_sign*static_cast<std::int64_t>(scaled)+n,continuity,valid,valid};
    }
};
} // namespace qwp
