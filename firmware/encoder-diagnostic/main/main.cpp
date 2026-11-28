// Separate compile-only image; no GPIO/PCNT/UART/PWM or motor-output API.
#include "sdkconfig.h"
#ifndef CONFIG_QWP_ENCODER_DIAGNOSTIC_COMPILE_ONLY
#error "Only the offline diagnostic architecture is implemented"
#endif
#include "encoder_diagnostic_test.hpp"
extern "C" {
volatile unsigned qwp_encoder_diagnostic_passed=0;
volatile unsigned qwp_encoder_diagnostic_failed=0;
volatile unsigned qwp_encoder_diagnostic_blockers=0;
}
extern "C" void app_main(){
    const auto result=qwp::diagnostic::selftest();
    qwp_encoder_diagnostic_passed=result.passed;
    qwp_encoder_diagnostic_failed=result.failed;
    qwp_encoder_diagnostic_blockers=qwp::diagnostic::blockers(qwp::diagnostic::BoardPlan{});
}
