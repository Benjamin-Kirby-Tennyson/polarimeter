#pragma once
// Explicit SIMULATED numeric kernels. Signed demand is never a GPIO/PWM output.
#include "endpoint.hpp"
#include <cmath>
#include <stdexcept>
namespace qwp {
inline double finite(double x){if(!std::isfinite(x))throw std::runtime_error("nonfinite fixture");
return x;
}
inline double clamp(double x,double lo,double hi){return std::min(hi,std::max(lo,x));
}
struct PIConfig{double kp,ki,integral_limit,duty_limit,max_dt;
};
struct SpeedPI {
    explicit SpeedPI(PIConfig value):p(value){
        if(finite(p.kp)<0||finite(p.ki)<0||finite(p.integral_limit)<=0||finite(p.duty_limit)<=0||p.duty_limit>1||finite(p.max_dt)<=0)throw std::runtime_error("PI fixture limits");
    }
    PIConfig p;
double integral=0;
bool saturated=false;
    void reset(){integral=0;
saturated=false;
    }
    double step(double target,double measured,double dt){
        if(finite(dt)<=0||dt>p.max_dt)throw std::runtime_error("PI dt");
        const double error=finite(finite(target)-finite(measured));
        const double candidate=clamp(finite(integral+p.ki*error*dt),-p.integral_limit,p.integral_limit);
        const double trial=finite(p.kp*error+candidate);
        if(std::abs(trial)<=p.duty_limit||(trial>p.duty_limit&&error<0)||(trial<-p.duty_limit&&error>0))integral=candidate;
        const double raw=finite(p.kp*error+integral);
saturated=std::abs(raw)>p.duty_limit;
        return clamp(raw,-p.duty_limit,p.duty_limit);
    }
};
struct Trajectory {
    double target,speed,acceleration,command,velocity_band,position_band,position_gain,max_dt;
    std::uint64_t reversal_dwell;
    int direction=0,pending=0;
    std::optional<std::uint64_t> stationary_since;
    bool reset_pi=false;
    Trajectory(double target,double speed,double acceleration,double initial,double vband,std::uint64_t dwell,double pband,double gain,double dt)
        :target(finite(target)),speed(finite(speed)),acceleration(finite(acceleration)),command(finite(initial)),velocity_band(finite(vband)),position_band(finite(pband)),position_gain(finite(gain)),max_dt(finite(dt)),reversal_dwell(dwell){
        if(speed<=0||acceleration<=0||vband<0||pband<=0||gain<=0||dt<=0)throw std::runtime_error("trajectory fixture");
        direction=command>0?1:command<0?-1:0;
    }
    double step(double angle,double velocity,double dt,std::uint64_t now){
        if(finite(dt)<=0||dt>max_dt)throw std::runtime_error("trajectory dt");
        const double error=finite(target-finite(angle));
const int requested=error>0?1:error<0?-1:0;
        double desired=requested*std::min({speed,std::sqrt(finite(2*acceleration*std::abs(error))),finite(position_gain*std::abs(error))});
        if(std::abs(error)<=position_band)desired=0;
        reset_pi=false;
        if(requested&&direction&&requested!=direction){
            if(pending!=requested){stationary_since.reset();
pending=requested;
}desired=0;
            if(std::abs(finite(velocity))<=velocity_band&&std::abs(command)<=velocity_band){
                if(!stationary_since)stationary_since=now;
                if(now-*stationary_since>=reversal_dwell){direction=requested;
stationary_since.reset();
reset_pi=true;
                }
            }else stationary_since.reset();
        }else if(requested){direction=requested;
stationary_since.reset();
pending=0;
        }
        else{stationary_since.reset();
pending=0;
        }
        command=finite(command+clamp(finite(desired-command),-acceleration*dt,acceleration*dt));
return command;
    }
};
struct LoopConfig{double position_gain,position_band,velocity_band;
std::uint64_t settle,reversal;
double braking,margin,stall_duty,stall_velocity;
std::uint64_t stall,startup,max_dt;
};
struct PortableLoop {
    PortableLoop(PIConfig pi,LoopConfig policy):pi(pi),p(policy){
        if(finite(p.position_gain)<=0||finite(p.position_band)<=0||finite(p.velocity_band)<0||finite(p.braking)<=0||finite(p.margin)<0||finite(p.stall_duty)<=0||p.stall_duty>1||finite(p.stall_velocity)<0||!p.max_dt)throw std::runtime_error("loop fixture");
    }
    SpeedPI pi;
LoopConfig p;
double demand=0,requested_speed=0;
    std::optional<Trajectory> trajectory;
    std::optional<std::uint64_t> last,generation,started,stall_since,settled_since;
    bool completed=false;
    void step(Controller& c,std::uint64_t now){
        completed=false;
        try{
            if(last&&now<=*last)throw std::runtime_error("loop time");
            const auto elapsed=last?now-*last:0;
last=now;
            if(elapsed>p.max_dt)throw std::runtime_error("loop missed tick");
            const double dt=elapsed/1000000.0;
            if(c.fresh(true)){
                const double angle=*c.encoder.angle,velocity=*c.encoder.velocity;
                const double distance=velocity>0?c.config.maximum-angle:angle-c.config.minimum;
                const double stopping=finite(velocity*velocity/(2*p.braking)+p.margin);
                if(std::abs(velocity)>c.config.speed)c.fault("OVERSPEED");
                else if(std::abs(velocity)>p.velocity_band&&distance<=stopping)c.fault("TRAVEL_PREDICTED");
            }
            if(c.state=="RUNNING"&&dt>0){
                if(!c.motion||!c.fresh(true)||c.motion->boot!=c.boot||c.motion->session!=c.session||c.motion->arm!=c.generation||c.motion->request!=c.motion_id||c.motion->reference!=c.encoder.reference->epoch)throw std::runtime_error("motion reference");
                const auto motion=c.motion;
                const double angle=*c.encoder.angle,velocity=*c.encoder.velocity;
                if(!generation||*generation!=c.generation){
                    generation=c.generation;
started=now;
stall_since.reset();
settled_since.reset();
pi.reset();
                    trajectory.emplace(motion->target,motion->speed,motion->acceleration,velocity,p.velocity_band,p.reversal,p.position_band,p.position_gain,p.max_dt/1000000.0);
                }
                const int direction=motion->target>angle?1:-1;
                const double distance=direction>0?c.config.maximum-angle:angle-c.config.minimum;
                if(motion->target!=angle&&distance<=p.margin)c.fault("TRAVEL_PREDICTED");
                else{
                    if(c.inside()&&std::abs(angle-motion->target)<=p.position_band&&std::abs(velocity)<=p.velocity_band){
                        if(!settled_since)settled_since=c.encoder.feedback->time;
                        if(c.encoder.feedback->time-*settled_since>=p.settle){c.stop();
completed=true;
                        }
                    }else settled_since.reset();
                    if(c.state=="RUNNING"){
                        requested_speed=trajectory->step(angle,velocity,dt,now);
                        if(trajectory->reset_pi)pi.reset();
                        demand=pi.step(requested_speed,velocity,dt);
                        if(now-*started>=p.startup&&std::abs(demand)>=p.stall_duty&&std::abs(velocity)<=p.stall_velocity){
                            if(!stall_since)stall_since=now;
else if(now-*stall_since>=p.stall)c.fault("STALL");
                        }else stall_since.reset();
                    }
                }
            }
            if(c.state!="RUNNING"){demand=0;
requested_speed=0;
pi.reset();
generation.reset();
stall_since.reset();
settled_since.reset();
            }
            c.settle_terminal(now,completed);
c.output.inhibit();
        }catch(const std::exception&){demand=0;
requested_speed=0;
pi.reset();
c.fault("SIMULATION_NUMERICAL");
c.settle_terminal(now,false);
        }
    }
};
} // namespace qwp
