#pragma once
#include "plant_fixture.hpp"
#include "../shared/motion-fixtures.hpp"
#include <cstdio>
namespace qwp {
inline std::string fixture_frame(const std::string& json){
    const auto covered="QWP1 "+std::to_string(json.size())+" "+json;
    char crc[16];
std::snprintf(crc,sizeof(crc)," %08X\n",static_cast<unsigned>(crc32(reinterpret_cast<const std::uint8_t*>(covered.data()),covered.size())));
    return covered+crc;
}
inline bool metric_close(double a,double b,double tolerance){return (std::isnan(a)&&std::isnan(b))||(std::isfinite(a)&&std::isfinite(b)&&std::abs(a-b)<=tolerance);
}
struct MotionCheckResult {unsigned passed=0,failed=0;
const char* first_failure=nullptr;
double max_duty_delta=0,max_angle_delta=0,max_velocity_delta=0;
};
inline MotionCheckResult motion_conformance(){
    MotionCheckResult result;
    auto check=[&](bool condition,const char* label){if(condition)++result.passed;
else{++result.failed;
if(!result.first_failure)result.first_failure=label;
}};
    {SpeedPI pi(PIConfig{.1,1,.5,.8,.02});
for(int i=0;
i<100;
++i)check(pi.step(100,0,.01)==.8&&pi.integral==0,"PI antiwindup");
check(pi.step(0,0,.01)==0,"PI recovery");
for(const double dt:std::array<double,5>{0.0,-.01,.03,NAN,INFINITY}){
    bool rejected=false;
    try{pi.step(1,0,dt);}catch(const std::exception&){rejected=true;}
    check(rejected,"PI rejects invalid dt");
}
    }
    {Trajectory t(-10,10,20,5,.1,100000,.08,2,.02);
double previous=5;
for(int i=0;
i<30;
++i){const double next=t.step(0,5,.01,static_cast<std::uint64_t>(i)*10000);
check(std::abs(next-previous)<=.200001&&next>=0,"trajectory ramp/reversal");
previous=next;
    }
    check(t.step(0,0,.01,300000)==0,"reversal stationary entry");
    check(t.step(0,0,.01,390000)==0,"reversal dwell not elapsed");
    check(t.step(0,0,.01,400000)==0&&t.reset_pi,"reversal dwell releases with PI reset");
    check(t.step(0,0,.01,410000)<0,"reversal ramps opposite demand after dwell");
    }
    for(const auto& expected:motion_cases){
        MemoryEndpoint endpoint(Policy{200000,200000,50000,20000,60000000},EncoderPolicy{.1,5e6,10000,20000},"00000000000000000000000000000064",102,50000);
        auto& c=endpoint.controller;
        PlantFixture plant(PlantFixtureConfig{180,.12,.6,.02,expected.backlash,5,.02,36000,-1,1});
        PortableLoop loop(PIConfig{.012,.08,.7,.8,.02},LoopConfig{2,.08,.2,200000,50000,200,1,.7,.1,500000,500000,20000});
        std::uint64_t now=0,last=0,rid=0,hb=0,done=0;
bool seen=false,ended=false;
        double duty=0,vsum=0,vmin=INFINITY,vmax=-INFINITY,max_duty=0,error=NAN,stop_angle=0,coast=0;
unsigned n=0,saturated=0;
        std::string final_state;
        std::set<std::string> faults_at_end;
        std::size_t checkpoint=0;
        auto send=[&](const std::string& kind,const std::string& extra=""){
            const bool heartbeat=kind=="HEARTBEAT";
const auto request=heartbeat?++hb:++rid;
            std::string m="{\"v\":1,\"mode\":\"SIMULATED\",\"type\":\""+kind+"\",\"request_id\":\""+std::to_string(request)+"\",\"boot_id\":";
            if(kind=="HELLO")m+="null,\"session_id\":null,\"host_nonce\":\"44444444444444444444444444444444\"";
            else m+="\""+c.boot+"\",\"session_id\":\""+c.session+"\"";
            if(kind!="HELLO"&&kind!="STOP"&&kind!="GET_STATUS")m+=",\"not_after_us\":\""+std::to_string(now+(heartbeat?200000:150000))+"\"";
            if(heartbeat)m+=",\"heartbeat_seq\":\""+std::to_string(request)+"\",\"arm_generation\":\""+std::to_string(c.generation)+"\"";
            m+=extra+"}";
const auto frame=fixture_frame(m);
            for(std::size_t pos=0;
pos<frame.size();
){const auto size=std::min(chunk_max,frame.size()-pos);
endpoint.feed(reinterpret_cast<const std::uint8_t*>(frame.data()+pos),size,now);
pos+=size;
            }
        };
        std::shared_ptr<const Motion> retained_motion;
        for(int iteration=0;
iteration<11000;
        ++iteration){
            if(expected.missed&&now==1500000)now+=30000;
            if(now==0)send("HELLO");
            if(now==25000)send("CONFIGURE",",\"config_generation\":\"0\",\"config\":{\"config_id\":\"88888888888888888888888888888888\",\"calibration_id\":\"99999999999999999999999999999999\",\"counts_per_qwp_rev\":21600,\"max_speed_deg_s\":60,\"max_acceleration_deg_s2\":100,\"min_angle_deg\":-1800,\"max_angle_deg\":1800}");
            if(now==65000)send("GET_STATUS");
            if(now==70000)send("ARM",",\"config_id\":\"88888888888888888888888888888888\",\"challenge\":\""+c.challenge+"\"");
            if(now==75000)send("SCAN",",\"arm_generation\":\""+std::to_string(c.generation)+"\",\"end_deg\":"+std::to_string(expected.direction*1080)+",\"speed_deg_s\":30,\"acceleration_deg_s2\":60,\"duration_us\":\"45000000\",\"plateau_start_deg\":"+std::to_string(expected.direction*180)+",\"plateau_end_deg\":"+std::to_string(expected.direction*900)+",\"plateau_speed_band_deg_s\":1");
            if(now==1500000&&expected.action[0])send(expected.action);
            if(now%50000==0&&(c.state=="ARMED"||c.state=="RUNNING")&&!(expected.lease_loss&&now>=1500000))send("HEARTBEAT");
            if(now>=1000000){plant.load=-expected.direction*expected.load;
plant.noise=expected.noise;
plant.stalled=expected.stall;
            }
            if(now==1500000&&expected.overspeed)plant.gearbox_velocity=-300;
            try{
                if(seen)plant.step((now-last)/1000000.0,duty);
last=now;
seen=true;
                endpoint.cycle(now,plant.sample(now,"00000000000000000000000000000065",!(expected.feedback_loss&&now>=1500000)));
                loop.step(c,now);
duty=-loop.demand;
                if(now==45000)check(c.establish_reference(Reference{"66666666666666666666666666666666","99999999999999999999999999999999",0,0,-1}),"fixture reference");
            }catch(const std::exception&){
                c.fault("SIMULATION_NUMERICAL");
duty=0;
done=now;
ended=true;
final_state=c.state;
faults_at_end=c.faults;
                error=c.fresh(true)?*c.encoder.angle-expected.direction*1080:NAN;
                stop_angle=plant.qwp;
for(int i=0;
i<200;
++i)plant.step(.005,0);
coast=plant.qwp-stop_angle;
break;
            }
            check(!c.output.active&&!endpoint.resource_failed,expected.name);
            if(c.motion)retained_motion=c.motion;
            if(c.state=="RUNNING"&&c.fresh(true)){
                const double angle=*c.encoder.angle,v=*c.encoder.velocity;
                if(std::abs(angle)>=200&&std::abs(angle)<=850){vsum+=v;
++n;
vmin=std::min(vmin,v);
vmax=std::max(vmax,v);
                }
                max_duty=std::max(max_duty,std::abs(duty));
saturated+=loop.pi.saturated;
            }
            if(checkpoint<expected.checkpoint_count&&now==expected.checkpoints[checkpoint].time){
                const auto& cp=expected.checkpoints[checkpoint++];
                const double angle=c.fresh(true)?*c.encoder.angle:NAN,v=c.encoder.velocity?*c.encoder.velocity:NAN;
                check(metric_close(angle,cp.angle,.02)&&metric_close(v,cp.velocity,.85)&&metric_close(duty,cp.duty,.015)&&metric_close(plant.qwp,cp.truth,.025)&&metric_close(loop.pi.integral,cp.integral,.015),expected.name);
                if(std::isfinite(angle)&&std::isfinite(cp.angle))result.max_angle_delta=std::max(result.max_angle_delta,std::abs(angle-cp.angle));
                if(std::isfinite(v)&&std::isfinite(cp.velocity))result.max_velocity_delta=std::max(result.max_velocity_delta,std::abs(v-cp.velocity));
                result.max_duty_delta=std::max(result.max_duty_delta,std::abs(duty-cp.duty));
            }
            if(!ended&&now>=75000&&c.state!="RUNNING"&&c.state!="ARMED"){
                ended=true;
done=now;
final_state=c.state;
faults_at_end=c.faults;
stop_angle=plant.qwp;
                error=c.fresh(true)?*c.encoder.angle-expected.direction*1080:NAN;
            }
            if(ended&&now-done>=1000000){coast=plant.qwp-stop_angle;
break;
            }
            now+=5000;
        }
        check(ended&&final_state==expected.state,expected.name);
        std::string fault_names;
        for(const auto& fault:faults_at_end){if(!fault_names.empty())fault_names+='|';fault_names+=fault;}
        check(fault_names==expected.faults&&checkpoint==expected.checkpoint_count,expected.name);
        check((c.terminal.present?c.terminal.outcome:"")==std::string(expected.terminal),expected.name);
        check(done>=expected.end_time?done-expected.end_time<=5000:expected.end_time-done<=5000,expected.name);
        check(metric_close(n?vsum/n:NAN,expected.mean_speed,.002)&&metric_close(n?vmax-vmin:NAN,expected.ripple,.85),expected.name);
        check(metric_close(error,expected.position_error,.02)&&metric_close(max_duty,expected.max_duty,.015)&&metric_close(coast,expected.coast,.03),expected.name);
        check(std::abs(static_cast<long long>(saturated)-expected.saturated)<=2,expected.name);
        check(retained_motion&&retained_motion->target==expected.direction*1080&&retained_motion->reference=="66666666666666666666666666666666"&&retained_motion->request==5&&retained_motion->scan&&retained_motion->plateau_start==expected.direction*180&&retained_motion->plateau_end==expected.direction*900&&retained_motion->speed==30&&retained_motion->duration==45000000,expected.name);
    }
    return result;
}
} // namespace qwp
