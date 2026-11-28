# Stage 8: reported encoder routes and separate diagnostic architecture

2026-11-28. **OFFLINE / COMPILE-ONLY. PHYSICAL CONTROL LOCKED.**
Responds to [Stage 7 review](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7246023370)
and [owner's six-wire routing confirmation](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7246206106).
Stage 7 was accepted in principle as offline evidence, without independent rerun
or full code audit by ChatGPT. Its existing application, optics and motion
fixtures are retained; this increment adds no plant simulation or GUI features.

## Reported connections are not electrical validation

Owner-reported physically connected routes are red→AO1, black→AO2,
green→commonGND, blue→the board 3.3 V pin beside GND on the D22 side,
yellow→D22/GPIO22, white→D23/GPIO23. Driver control 18/19/21 remains reported.
This supersedes the earlier 32/33 suggestions. Actual functions of the motor's
colored leads, encoder supply compatibility, output topology/voltage,
quadrature/decoder/counts remain UNKNOWN. No encoder power/test was reported.
Blue connected to 3.3 V does not prove that 3.3 V is suitable. The recovered legacy
sketch can reportedly start motion on reset. Preserve private original source;
no physical connection/reset, power, flash, port opening or movement occurred.

The canonical context and prior evidence retain their historical text and add
an attributed dated confirmation. The [board plan](board-integration-plan.md) and
[inspection / diagnostic procedure](encoder-inspection-and-diagnostic-plan.md)
record the new state and evidence gates. Primary Espressif references are linked
in the procedure; chip-level pin capabilities do not identify the actual board.

## Minimal input-only architecture, still unavailable physically

`firmware/board/encoder_diagnostic.hpp` records proposed board reservations and
UNKNOWN evidence fields. It checks duplicate routes, conservative excluded pins
and input-only/output-role conflicts. All five reported motor/encoder routes are
reserved; later bus/peripheral users must declare their pins. Tests include
GPIO22/I2C-SCL, GPIO23/SPI-MOSI and GPIO18/SPI-clock collisions. No current source
bus/peripheral initialization was found, but installed firmware and unreported
board-level conflicts remain UNKNOWN. An empty reservation list proves no more
than the supplied configuration.

Board/lead/supply/logic/isolation/decoder evidence all defaults UNKNOWN.
Hypothetical measured fields do not enable this build: physical allocation and
motor-enable support remain absent. The plan does not provide a supply, pullup,
level translator, glitch filter, CPR, controller gain or speed default.

A fixed-size, heap-free raw-count observer supplies a useful future adapter
boundary without assuming encoder scale. It accepts explicitly injected coherent
count/time/continuity samples, derives checked signed delta and latches faults
for invalid samples, timing contradiction/backwards time, continuity reset,
missing interval or signed subtraction overflow. Duplicate samples provide no
new evidence. The first reading is not a zero/reference. No angle, calibrated
velocity, quadrature decoder or physical direction is inferred. Maximum sample
gap must be explicitly supplied; zero rejects the policy. The test's 20 ms policy
is a synthetic value, not a future physical scheduling decision.

`UnavailableSource` always returns invalid. There are no driver headers, GPIO/
PCNT/UART/PWM allocation or motor-output APIs in the diagnostic source. It cannot
read A/B, power anything or communicate with the board. Real clock-domain,
continuity/counter-extension, decoder/filter and logging adapters remain future
reviewed work. This image and the Stage 7 mock are not operational firmware.

The separate `firmware/encoder-diagnostic` CMake project uses the pinned classic
ESP32/IDF 5.3.4 compile baseline. Exact development-board/flash settings remain
unidentified. `CONFIG_QWP_ENCODER_DIAGNOSTIC_COMPILE_ONLY` is mandatory; disabling
it fails configuration rather than selecting a live implementation. Console is
NONE. `app_main` contains synthetic self-checks and diagnostic summary variables
only; no image was executed or flashed. Compiler stack estimates are distinct
from measured task margin; heap-free application types do not establish that
the entire SDK runtime uses no heap.

## Verification

[Hosted run 46193326842](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/actions/runs/46193326842)
passed all three jobs for source `3aadc12a5c318813d323c468fea9f9eebe930807`.
Native diagnostic: **24 checks passed, zero failures**, ASan/UBSan; native
CountObserver is 64 bytes on the hosted x86-64 builder. Existing native controller/
motion conformance: **54273 passed, zero failures**. Both separate diagnostic and
Stage 7 mock ESP32 projects compiled/linked successfully. The disabled diagnostic
mode produced the expected configuration failure, and its generated configuration
explicitly has the compile-only option unset. No live image was selected.

All three downloaded ZIP digests matched GitHub metadata; all recorded native/
bin/ELF/map component SHA256s matched archive contents. Executables were not run
on the Pi. [Build evidence](build-evidence-stage8-20261128.json) preserves the
hashes, compiler/SDK versions, map and compiler stack estimates. Diagnostic .bin
is 156112 bytes (image 156008 before padding), ELF 2329272, map 2035154. Diagnostic
map IRAM 45182 and static DRAM 10616 bytes. Main-task configuration is the SDK
baseline 3584 bytes; largest recorded diagnostic frame 1152, app_main 128,
reservation review 96 and CountObserver::observe 32 bytes. Frames nest and runtime
stack margin/heap/latency remain unmeasured. The fixed-size observer has no heap
allocation; this is not a total SDK runtime RAM claim. The retained Stage 7 mock
remains 847168 .bin bytes and is not the diagnostic image.

All compilation and native executable runs occurred on hosted builders.
The workflow retains the original native/motion conformance and inhibited mock
compile. It adds native diagnostic checks under ASan/UBSan, a separate diagnostic
ESP32 build/map/size/stack artifact, and an expected configuration failure when
the diagnostic-only guard is disabled. No dependency or toolchain was installed
on the Pi; no current Python application code changed. Stage 7's 195 Pi tests are
historical same-day results, not a new full Pi test run for this increment.

## Next concrete evidence and architecture decisions

The unpowered procedure records exact labels/connector/PCB markings, each route,
matched encoder supply/output specification, board pin conflicts and independent
motor-energy isolation. Keep USB and motor power disconnected while pinout and
voltage requirements are unresolved. Later logic-only setup/measurement, flash,
port opening and any manual shaft movement require separate agreed prerequisites
and explicit authorization. No motion command is part of a logic-only diagnostic.

After evidence and separately approved movement, measure decoded counts per
gearbox-output revolution and electrical direction; apply actual V3.3 driven/
driver ratio 0.6 once and keep mesh sign separate. No 36000/21600 fixture scale,
nominal speed or gain becomes a physical default. Mechanics, independent inhibit,
motor current/thermal suitability and real timing/plant measurements precede
powered tuning. The minimal future operational path is a reviewed coherent
encoder adapter → existing admission/reference/control core → independently
inhibited output adapter, with bounded transport/clock/logging and measured
failure behavior. Those live adapters remain absent. PR stays draft; no merge.
