# Stage 7: V3.3 assumed-installed closed-loop fixtures

Subsequent [Stage 8](offline-stage8.md) records owner-confirmed GPIO22/23
connections and the separate compile-only diagnostic architecture. This report
remains the pinned Stage7 motion/optical evidence snapshot.

2026-11-28. **SIMULATED / COMPILE-ONLY. PHYSICAL CONTROL LOCKED.**
Responds to [Stage 6 review](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7244398678)
and [recovered evidence and owner assumption](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7244931894).

## Geometry and source provenance

The owner reports incomplete mechanical installation. The current rotation lab
uses **ASSUMED_INSTALLED_SIMULATION** V3.3: driver 60, driven 36, ratio 0.6,
external mesh sign -1. `qwp = mesh_sign * gearbox_output / ratio`;
`counts_per_qwp_rev = actual_decoded_counts_per_gearbox_output_rev * ratio`.
The internal gearbox ratio is not applied twice. Encoder electrical sign is
independent of mesh sign. The invented 36000 decoded output counts gives 21600
QWP counts only in this fixture; it is not a calibrated encoder setting.
Older ratio-1.5 unit scenarios remain labelled historical fixtures.

[Evidence and corrections](hardware-evidence-20261128.md) preserve the archive,
original-sketch and detector-header provenance reported by ChatGPT. Codex did
not independently inspect that private archive. Installed firmware is UNKNOWN.
The recovered sketch reportedly auto-starts full-HIGH timed motion on reset;
verified motor-energy isolation is required before any later authorized USB
connection/reset/port opening. No original private sketch or personal paths are
published. The canonical hardware context retains its historical text and gains
a dated correction; its hash intentionally changes.

## Admission, reference and recovery corrections

Python and C++ now reset velocity-window history, stationary dwell and derived
velocity after an accepted configuration/reference change. New coherent raw
samples must establish readiness in the new coordinate system. No old velocity
is carried through a scale/sign change. Added traces include a long-window,
small nonzero velocity before a sign-changing reference and fresh dwell after it.

Preflight eligibility uses an immutable entry snapshot of boot/session, arm,
request cache and heartbeat sequence. A bounded whole batch is classified before
fault mutation; all distinct causes are collected and applied once in sorted
order. This is an explicit correction to the Python oracle's previous mutable
iteration behavior. MAX request ID, cached conflicts and current/stale heartbeat
permutations compare both causes and outcomes. Ordinary ACKs preserve valid
command order. Parser errors are separate whole-batch fault evidence, without
synthetic ACKs; queue overflow inhibits before command admission.

Travel/predicted-travel followed by feedback/reference loss is **intentionally
not recoverable in place**. Neither arbitrary re-zeroing nor FAULT_CLEAR can
hide the mechanical frame. A separately reviewed inhibited reset/recommissioning
procedure must supply independent mechanical-reference evidence, fresh authority
and configuration before motion. This increment provides no wire escape/reset
command. Reference history is bounded to 32 recent epochs; it does not guarantee
lifetime/global uniqueness. A future operational design needs an appropriate
boot/reference authority or durable anti-replay policy.

## Portable numeric loop and immutable motion

Accepted MOVE/SCAN captures a frozen motion record bound to boot/session/arm,
request/reference, endpoint, speed/acceleration/duration and plateau metadata.
Both loops consume that record. A bounded finite-dt trajectory ramps speed and
handles reversal dwell; speed PI limits demand and integrator with conditional
anti-windup. Inhibited/fault/reset paths reset demand/integrator. Measured mock
encoder position/velocity and dwell determine completion; the old explicit
`complete_fixture_only` trace hook is not used by these scan fixtures.

C++ signed `demand` is a numeric fixture result, separate from `MockOutputs`,
which remains permanently inhibited. Overspeed, feedback/timing loss, predicted
travel, stall/startup timeout, motion duration and settle checks can terminate
simulation. All plant constants, friction/load/backlash, gains, count noise,
braking and limits are invented. These are not physical tuning or containment
claims. The first-order plant has no validated current/thermal/electrical model.

Fourteen independently integrated Python/C++ cases feed actual framed HELLO,
CONFIGURE, GET_STATUS, ARM, SCAN, heartbeat and STOP/reset through their parsers.
Raw count/time samples and explicit simulated reference APIs drive readiness;
no ready/running/angle state is assigned to manufacture agreement. Cases cover
forward/reverse, opposing load, sustained saturation, backlash both ways,
count noise, stall, STOP, HELLO reset, lease loss, feedback loss, missed tick and
an imposed overspeed. Shared summaries/checkpoints are in
[the motion fixture data](../firmware/shared/motion-fixtures.json).

Representative Python model outputs:

| Fixture | Outcome / virtual time | Mean estimated plateau speed | Endpoint error | Peak absolute motor demand | 1 s displacement after inhibit |
| --- | --- | --- | --- | --- | --- |
| Forward | COMPLETED / 38.535 s | +30 deg/s | -0.0667 deg | 0.1442 | +0.00218 deg |
| Reverse | COMPLETED / 38.535 s | -30 deg/s | +0.0667 deg | 0.1442 | -0.00218 deg |
| Opposing load 0.3 | COMPLETED / 38.660 s | +30 deg/s | -0.0667 deg | 0.43 | -73.9202 deg |
| Opposing load 0.75 | MOTION_DURATION fault / 45.075 s | +8.2655 deg/s | -700.35 deg | 0.8 | -191.7372 deg |
| Stall from 1 s | STALL fault / 1.595 s | No plateau samples | Incomplete | 0.798 | 0 deg |
| STOP at 1.5 s | CANCELLED / 1.5 s | No plateau samples | Incomplete | See data | +3.60008 deg |

The load remains applied after inhibition: large negative displacements are
**continued model backdrive under constant equivalent load**, not passive
ballistic coast or a measured stopping distance. Backlash can leave encoder and
optical/mechanical truth different despite a small estimated endpoint error.
Noise can trigger overspeed; imposed overspeed continues after inhibition in
this model. HELLO invalidates the old session. A missed model step records FAULT
with no asserted terminal completion. Fault/unknown results never become a
successful physical stop.

Cross-language tolerances are declared by quantity: end time one 5 ms step;
mean speed 0.002 deg/s; count-window ripple/checkpoint speed 0.85 deg/s; encoder
position 0.02 deg; truth checkpoint 0.025 deg; duty/integral 0.015; 1 s displacement
0.03 deg; saturation count two cycles. Oracle floats are rounded to eight decimal
places for ARM/x86 libm reproducibility, not measurement precision. Checkpoint
max deltas and exact pass counts are recorded in build evidence.

## Independent detector fixtures and analysis

Both directions were rerun at 50 Hz and historical-header-inspired 10 Hz, with
**assumed** 10 ms exposure, 30 deg/s QWP speed and explicit +5 degree fixture
optical zero. Exposure is not inferred from the historical 0.1 s sample interval.
All four sessions completed at 38.535 virtual seconds. At 50 Hz, 1199/1200
exposures were valid (718.8 degree contiguous midpoint coverage); at 10 Hz,
239/240 were valid (714 degrees). Each excluded one boundary exposure, received
all expected exposures and had no missing samples/temporal gaps. Full association
is correctly false because of the rejected exposure. Rank-4 exposure-averaged
fits had condition about 3.61 and retained FLAGGED_EXPOSURES_EXCLUDED. Full
metrics and hashed acquisition/analysis identities are in
[the optical results](v33-optical-fixture-results-20261128.json).

Mean estimated-minus-optical angle is about -5.0067 degrees forward and -4.9933
reverse. The supplied +5 degree zero is known only in the fixture. Small residuals
and conditional IID covariance exclude actual angle/clock/zero/retardance/gain
errors and do not certify calibration. Jones/Stokes results remain a.u., distinct
from historical detector W. The raw session's reconstruction=PENDING reflects
that reconstruction is saved in a separate analysis sidecar.

At the nominal unverified 80 gearbox-output rpm, V3.3 arithmetic gives 133.333
QWP rpm and a fourth harmonic of 8.889 Hz. That exceeds the 5 Hz Nyquist frequency
at a 10 Hz cadence. The strict theoretical condition is QWP rpm <75 for that
cadence, before practical margin/exposure/jitter constraints. The 30 deg/s fixture
is 5 rpm and a 1/3 Hz fourth harmonic. None is a physical speed recommendation.
CLI: `python -m polarimeter_rotation_session --simulate --direction -1
--detector-hz 10 --data-dir data`. Analyze remains an explicit CLI sidecar workflow.

## Resource boundary and build modes

`CONFIG_QWP_MOCK_SELFTEST` explicitly selects the inhibited self-test image;
disabling it fails configuration. It is registered in `main/Kconfig.projbuild`.
There is no operational image/driver or real UART/PCNT/LEDC allocation. Native
jobs execute tests on a hosted builder; the ESP32 job only compiles/links.
Neither target execution nor flashing is authorized/performed.

The endpoint catches allocation failure at feed/cycle, first latches resource
failure, inhibits mock output/logical activity and latches parser failure,
then attempts diagnostic allocation. Subsequent calls refuse work. A direct
latch regression checks that behavior; real allocator exhaustion and fault
injection through every allocation point remain unverified. Strings/maps/vectors,
JSON decoding and shared motion records still use heap. Queue=8, chunk=256,
frame=1050, cache=16, epoch-history=32 and finite loops bound retention, but do
not prove deterministic latency, heap high-water or fragmentation safety.
C++ exceptions are explicitly enabled for this mock build. Heap allocation,
compiler stack estimates and the 32768-byte main task stack need separate target
measurement/review before any operational image. An exception handler cannot
establish physical safety without an independent energy inhibit circuit.

## Verification and next gate

Pi: **195 tests passed, zero failures/errors/skips**, including eleven mapped
GUI checks (33.152 s). Four explicit optical sessions and sidecar analyses passed.
Hosted native: **54273 checks passed, zero failures**, with address/undefined
behavior sanitizers; all 46 traces / 989 actions and fourteen motion cases retained.
Maximum compared checkpoint differences were about 3.34e-9 for angle, velocity
and duty. Native x86-64 object sizes: Json 8232, Controller 1424, Endpoint 6008,
RawSample 56 bytes; these are not ESP32 object sizes. Final hosted native/ESP32
resource/hash evidence is recorded in
[the build evidence](build-evidence-stage7-20261128.json).
Final hosted run [46187469039](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/actions/runs/46187469039)
passed native tests and ESP32 compile/link for source
`7820ed47187df0e00aeaf383712d962aeeff1ba6`. Both downloaded ZIP digests and
every component SHA256 entry were independently checked on the Pi; downloaded
executables were not run and the image was not flashed.

| Resource | Stage 6 | Stage 7 | Difference |
| --- | --- | --- | --- |
| Image bytes, before padding | 503200 | 847052 | +343852 |
| App .bin bytes | 503312 | 847168 | +343856 |
| Map IRAM bytes | 51538 | 45610 | -5928 |
| Map static DRAM bytes | 11080 | 10736 | -344 |

The expanded self-test image fits its existing 1048576-byte mock app partition
with 201408 bytes free. Size optimization affects these comparisons; lower
static DRAM does not establish lower total runtime RAM. ELF/map sizes and hashes,
SDK/toolchain identities and relevant compiler stack estimates are preserved in
the evidence JSON. Largest reported relevant frames: motion_conformance 6672,
admit_candidate 6640, selftest 5760, individual trace functions up to 5648 bytes.
The trace aggregator is 64 bytes; PortableLoop::step 176, Controller::cycle 528,
MemoryEndpoint::cycle 96, SpeedPI::step 64, Trajectory::step 96 bytes. Frames can
nest; none establishes a safe 32768-byte task stack or target high-water result.

Hosted checks caught the misplaced Kconfig file and an Xtensa literal-range
overflow in the monolithic generated trace function. Kconfig moved to the main
component; traces now use separate bounded functions without removing cases.
The linked expanded harness exceeded the original 1 MiB mock partition by
0xc4f0; size optimization was selected without enlarging that partition.
Xtensa text-section literals keep this generated mock translation unit within
its literal-addressing limits, as directed by the linker diagnostic.
Exact motion fault comparisons use termination time, before the separate coast
phase can introduce further faults. No C++ compiler ran on this Pi.

Use the [board-specific integration plan](board-integration-plan.md) and
[physical checklist](physical-commissioning-checklist.md). Next work is actual
unpowered board/encoder/energy/mechanics evidence and private source preservation,
not extra simulation features. All physical ports, flashing, power and motion
remain locked pending separately reviewed prerequisites and authorization.
