# Encoder routing, unpowered inspection and later diagnostic gates

2026-11-28. **OFFLINE PLAN / COMPILE-ONLY SOFTWARE. NO PHYSICAL TEST AUTHORIZATION.**
Source: [ChatGPT review](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7246023370)
and [owner connection confirmation](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7246206106).
Codex has not inspected or electrically tested the assembly. The owner reports
connections, not powering/testing the encoder. The legacy sketch may auto-start
on reset; keep USB and motor energy disconnected until the prerequisites below
are reviewed. No flash, port opening, GPIO allocation, shaft movement or motor
command is authorized by these reports.

## Connected routes and evidence boundary

| Colored lead | Owner-reported physically connected destination | What is still unverified |
| --- | --- | --- |
| Red | TB6612FNG AO1 | Actual motor lead function and direction |
| Black | TB6612FNG AO2 | Actual motor lead function and direction |
| Green | Common GND | Whether this is the encoder's ground lead |
| Blue | ESP32 3.3 V pin beside GND on the D22 side of the development board | Whether this is encoder VCC and whether 3.3 V is an allowed supply |
| Yellow | D22 / GPIO22, proposed A | Actual lead function, logic level and quadrature phase |
| White | D23 / GPIO23, proposed B | Actual lead function, logic level and quadrature phase |

Driver control GPIO18/PWMA, GPIO19/AIN1, GPIO21/AIN2 and STBY high remain reported.
GPIO22/23 supersede the older GPIO32/33 encoder suggestions. A reported 3.3 V
connection does **not** establish encoder voltage compatibility. Colors do not
establish the manufacturer's pinout. No regulator, pullup, level shifter, filter,
count scale or decoder mode is selected from this routing alone.

## Pin reservations and conflict audit

The proposed `BoardPlan` reserves {18,19,21,22,23} and accepts up to eight explicit
other reservations. It rejects duplicates, excluded candidate pins and an
input-only pin assigned to an output role. Unknown board/electrical evidence
remains blocking even when the reservation check finds no conflict. This is a
software reservation audit, not proof about unidentified board traces or modules.

ESP32 GPIO routing is configurable through the matrix. GPIO22 can conflict with
an I2C SCL assignment; an I2C SDA assignment on21 conflicts with AIN2. A SPI3/VSPI
IO-MUX assignment uses23/MOSI,19/MISO,18/SCLK, overlapping proposed B and motor
control. GPIO22 also has a VSPIWP alternate function. Do not initialize such buses
on these routes. Explicitly review every later display/sensor/library allocation,
including buses remapped through the matrix. No current project GPIO/I2C/SPI/
PCNT/UART driver initialization was found in the source audit. This does not
identify the board's installed firmware or what it initializes.

Primary references: [ESP-IDF 5.3.4 GPIO restrictions/matrix](https://docs.espressif.com/projects/esp-idf/en/v5.3.4/esp32/api-reference/peripherals/gpio.html),
[SPI IO-MUX routing](https://docs.espressif.com/projects/esp-idf/en/v5.3.4/esp32/api-reference/peripherals/spi_master.html),
[I2C pin configuration](https://docs.espressif.com/projects/esp-idf/en/v5.3.4/esp32/api-reference/peripherals/i2c.html)
and [ESP32 chip pin functions](https://documentation.espressif.com/esp32_datasheet_en.html).
These chip documents do not certify the development-board header or motor leads.
The conservative candidate policy also excludes flash/PSRAM6–11/16/17, straps,
JTAG12–15 and console1/3; GPIO34–39 can be inputs only, with pullups still a
separate electrical decision. A future board-specific review may differ; this
code never allocates any candidate pin.

## A. Concrete unpowered evidence collection

All sources disconnected; no USB/reset/Serial Monitor, test supply, powered
measurement, shaft rotation or mechanical forcing in this step.

1. Record the exact motor/encoder and development-board labels, manufacturer,
   revision and connector/PCB markings. Preserve original photos and matching
   manufacturer connector diagrams. A similar six-wire color chart is insufficient.
2. Record both ends of every lead in the table, header labels/orientation, rail
   breaks, common-ground routing, driver carrier markings and STBY connection.
   Distinguish connection observed by the owner from inferred electrical role.
3. Obtain the exact encoder supply range, output topology (e.g. push-pull/open
   collector), high/low limits, current and pullup requirements from its matched
   specification. If unavailable, mark UNKNOWN; do not infer them from blue/green.
4. Identify the exact board's GPIO voltage limits and any devices already using
   18/19/21/22/23. Determine whether pullups exist and which rail supplies them;
   any level translation or resistor choice needs the actual signal specification.
5. Document independent physical motor-energy isolation and how it will be
   verified before any later USB/reset. STBY tied high and software STOP do not
   provide that evidence. Record motor startup/stall current, driver/carrier and
   supply ratings without deliberately stalling or powering the motor.
6. Preserve/hash the recovered original sketch privately and identify its source
   provenance. Installed match remains UNKNOWN; do not upload it or run its reset
   sequence to find out. Record installed mechanical state, guards and planned
   independent reference method without moving the assembly.

Use a dated evidence sheet with fields: observer; exact part/revision; colored
lead; connector position/marking; destination; source document/page; status
UNKNOWN/OWNER-REPORTED/DOCUMENT-VERIFIED/MEASURED; instrument and value if later
approved. Missing documentation is a blocker, not an invitation to energize.

## B. Proposed later logic-only verification — separate approval required

This is a review procedure, not an instruction to perform it now.

- Accept A evidence and a specific electrical diagram first. Resolve encoder
  lead roles/supply, output limits, common reference and any appropriate pullups/
  level shifting **before** connecting unverified signals to ESP32 GPIO. Confirm
  independent motor-energy isolation with an agreed method. Specify instruments,
  allowable ranges, supply/current limiting and abort conditions from the matched
  parts; no values are invented here.
- Separately approve the exact powered logic setup, any USB connection/reset,
  firmware preservation/replacement, flash and port opening. A successful mock
  build authorizes none of these. Review boot/reset behavior of both current and
  proposed firmware before connection. Do not guess installed baud/protocol.
- An eventual live diagnostic must be a reviewed input-only implementation with
  no motor backend, explicit decoder/filter/clock policy, coherent signed wider
  count/time samples, overflow and reset continuity, and bounded output logging.
  Its board configuration must match the measured setup. The current compile-only
  project does **not** contain that GPIO/PCNT/transport implementation.
- After authorized logic power, verify actual encoder supply and A/B levels with
  appropriate instrumentation and compare against component limits. Record raw
  waveforms, transition order, noise, timestamps and sign conventions. Stationary
  levels alone do not establish quadrature, direction or counts/revolution.
- Any manual shaft movement requires its own agreed mechanical prerequisites and
  approval; do not back-drive an incomplete gearbox/gear/QWP assembly merely to
  create pulses. If later authorized, record the known direction and observed A/B
  phase/count direction; reversal and illegal/missed transitions need evidence.
- Verify stop of data on disconnect/reset, stale timestamp and continuity handling,
  counter extension/overflow and logging bounds. Preserve raw evidence and actual
  settings. A count observer's synthetic test pass proves none of these physically.

## C. Minimal later commissioning path

With accepted A/B evidence and separately approved movement, measure decoded
counts over a documented number of gearbox-output revolutions and both directions;
record decoder xN, instrument/reference, repeatability and uncertainty. For actual
60-driver/36-driven teeth, counts/QWP turn = measured decoded counts/gearbox-output
turn ×0.6. Apply the gearbox ratio only if starting from motor-shaft counts, never
twice. External mesh sign -1 is a coordinate convention separate from electrical
A/B sign. Mechanical zero and optical fast-axis zero require distinct evidence.
No 36000/21600 fixture CPR is copied into physical configuration.

When mechanics are installed, review current/thermal and independent default
energy inhibit, then separately authorize a bounded powered commissioning plan.
A future minimal operational architecture would connect a coherent input adapter
and reviewed board/electrical configuration to the existing admission/reference/
numeric-control core, with an independently inhibited output adapter and explicit
transport/clock contracts. No motor backend is currently provided. Measure plant,
stop/coast, timing, current and thermal behavior before choosing control gains or
limits. Fixture gains, nominal speed and simulated braking are not defaults.

## Current compile-only architecture

```mermaid
flowchart LR
    Report[Owner-reported route plan] --> Review[Reservation and UNKNOWN-field review]
    Input[Unavailable input adapter] --> Observer[Fixed-size raw-count observer]
    Synthetic[Explicit synthetic test samples] --> Observer
    Observer --> Result[Raw delta or latched fault]
    Review --> Blocked[Physical allocation unsupported]
```

`firmware/encoder-diagnostic` is a separate guarded CMake project. Its SDK baseline
is classic ESP32/IDF5.3.4 for compile evidence, not identified board/flash settings.
`UnavailableSource` always returns invalid; no GPIO, PCNT, UART or motor driver
header/API is imported. The guard cannot be disabled to get operational firmware.
The raw observer uses fixed-size values and no heap. Caller-supplied maximum gap
has no physical default (unset rejects data). Samples require validity/continuity;
backwards/contradictory time, gap, continuity change and signed delta overflow
latch faults. Duplicate samples are not fresh evidence. First count is an absolute
raw reading, not a coordinate zero. It produces no angle, velocity, calibrated
CPR or proof of quadrature; later live clock/continuity adapters remain blockers.

See [Stage 8 report](offline-stage8.md) for actual hosted build/test evidence.
No extra plant simulation or GUI features were added.
