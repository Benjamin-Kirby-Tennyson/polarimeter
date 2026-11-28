// Execute only on a separate build machine/hosted CI, never compile on the Pi.
#include "../main/selftest.hpp"
#include <iostream>
int main(){
    std::cout<<"Native object bytes: Json="<<sizeof(qwp::Json)<<" Controller="<<sizeof(qwp::Controller)
             <<" Endpoint="<<sizeof(qwp::MemoryEndpoint)<<" RawSample="<<sizeof(qwp::RawSample)<<'\n';
    const auto result=qwp::selftest();
    const auto motion=qwp::motion_conformance();
    std::cout<<"Motion checkpoint max deltas: duty="<<motion.max_duty_delta<<" angle="<<motion.max_angle_delta<<" velocity="<<motion.max_velocity_delta<<'\n';
    std::cout<<"SIMULATED native conformance: passed="<<result.passed<<" failed="<<result.failed<<'\n';
    if(result.first_failure)std::cerr<<"first failure: "<<result.first_failure<<'\n';
    return result.failed?1:0;
}
