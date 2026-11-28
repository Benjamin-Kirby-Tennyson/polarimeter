// Hosted build machine only, never compile on the Pi.
#include "../board/encoder_diagnostic_test.hpp"
#include <iostream>
int main(){
    const auto r=qwp::diagnostic::selftest();
    std::cout<<"COMPILE_ONLY encoder diagnostic: passed="<<r.passed<<" failed="<<r.failed<<'\n';
    std::cout<<"CountObserver object bytes="<<sizeof(qwp::diagnostic::CountObserver)<<'\n';
    if(r.first_failure)std::cerr<<r.first_failure<<'\n';
    return r.failed?1:0;
}
