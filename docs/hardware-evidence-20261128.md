# Dated hardware/design evidence correction — 2026-11-28

Status: **ASSUMED_INSTALLED_SIMULATION**, not as-built. The owner states that the
gears/mechanical assembly are incomplete and authorizes simulating V3.3 as if
installed. No physical connection, motion or firmware change is authorized.
Source: [ChatGPT archive-inspection handoff](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7244931894).

Codex did not independently open the private recovered archive on this Pi; a
metadata-only file-name search in accessible project/Downloads/Desktop locations
found no matching archive/sketch/verification file. The following are **reported
source inspections by ChatGPT**, with supplied hashes, not newly verified files
or measurements by Codex. Preserve the original archive/sketch privately; do not
publish personal paths or device serial numbers.

## V3.3 CAD supersedes the earlier gearing description

The handoff reports `verification.json` SHA256:
`7d2975c16ab8d0922f0828b7d5f0388188ce1a0b78bfd8ff4bd1b11891728d45`.
CAD design: **driver 60 teeth, driven 36 teeth**, module 1.5 mm, pressure angle
20°, face 8 mm, center distance 72 mm, driver axis 56 mm / QWP axis 40 mm.
These are design/source evidence, not proof of fabricated fit or installed parts.
The older 36-driver/60-driven handoff and 10-tooth prototype are historical.

For the simulation convention:

```text
ratio magnitude = driven / driver = 36/60 = 0.6
qwp angle = external_mesh_sign * gearbox output angle / 0.6
external_mesh_sign = -1 for this external-mesh coordinate convention
counts/QWP turn = 0.6 * actual decoded counts/gearbox-output turn
reference direction = mechanical mesh sign * encoder electrical sign
```

Mechanical mesh sign and encoder electrical sign are independent. Do not apply
the internal 75:1 nominal gearbox ratio a second time to counts already measured
at gearbox output. Actual decoded count scale/electrical sign remain UNKNOWN.
New default demo uses V3.3 geometry and 21600 counts/QWP turn from an **invented
36000 decoded counts/output turn** fixture. That count is not a motor specification.
Older `Scenario` fixtures using ratio 1.5 are retained as historical software
regressions, not current CAD.

Ideal kinematics from the reported nominal 80 gearbox RPM: QWP magnitude
133.333 RPM (800°/s), ideal torque multiplication magnitude 0.6 before losses.
These are arithmetic consequences of assumed teeth; no measured/load-rated
speed, torque, stiffness, efficiency, fit or safe operating setting is established.
The illustrative dynamic plant instead uses gain 180 gearbox degrees/s per unit
demand, time constant 0.12 s and other explicit fixture values; it is not fitted
to nominal 80 RPM or physical measurements.

## Recovered historical sketch

Reported inspected `Test1.ino` SHA256:
`769e0c238fcd0e5be964444b8288c12650bc257cf015517413d1269a049be12f`.
It defines PWMA 18, AIN1 19, AIN2 21 and Serial 115200. Its setup stops outputs,
waits three seconds and automatically applies full HIGH forward/reverse drive
in fixed timed bursts, then stops; loop is empty. There is human-readable status
but no encoder, feedback/PID, structured protocol, watchdog, PWM frequency
configuration or STBY control. Angle comments assume instantaneous gearbox
80 RPM, not measured QWP rotation. This source is historical and does not identify
currently flashed bytes or present wiring.

**If installed, reset/USB connection can start automatic motion.** Verified motor
energy isolation must precede any later separately authorized board connection.
Do not run/upload/monitor this sketch or reproduce its auto-start in replacement
code. Its 115200 is a historical source value, not permission/default for opening
an unidentified installed device.

## Historical optical chain and cadence

The handoff reports a May 28, 2026 acquisition header: **Thorlabs PM103A + S122C**,
795 nm setting, Optical Parameter Monitor v7.0.5319.1035, nominal interval 0.1 s,
power in W. This supersedes PA100USB as the historical chain. Current detector,
connection to Pi, actual exposure duration, calibration and optical zero remain
UNKNOWN. The original header itself was not independently inspected by Codex.

A separate 10 Hz simulation uses that **sample interval only**. Its 10 ms exposure
is an explicit invented fixture, not recovered instrument integration time. Jones
intensity remains uncalibrated a.u.; no simulated W calibration is inferred.
The existing 50 Hz fixture remains separate.

For rotating ideal QWP polarimetry, highest modeled harmonic is four times
rotation frequency. At ideal 133.333 RPM it is 8.889 Hz, above the 5 Hz Nyquist
limit of 10 Hz sampling. Nominal alias-free condition is strictly below 75 QWP
RPM at 10 Hz, with practical margin/exposure/timestamp behavior still to verify.
The 25/30°/s slow examples are explicit software fixtures, not approved physical
speeds. Maximum kinematic speed is not a useful polarimetry scan setting.

## Still UNKNOWN / next evidence

Actual installed gear teeth/fit, board/flash, flashed binary, motor current and
thermal suitability, encoder colors/pins/supply/output logic/decoded counts,
independent default-inhibited energy isolation, present detector interface and
optical fast-axis calibration. GPIO32/33 and 3.3 V encoder supply remain suggestions
only. STBY tied high remains reported, not physically verified. Use the
[commissioning checklist](physical-commissioning-checklist.md) and the
[proposed board integration plan](board-integration-plan.md); all real adapters
remain locked and PR remains draft.


## Owner-confirmed encoder connections — 2026-11-28

[Owner confirmation via ChatGPT](https://github.com/Benjamin-Kirby-Tennyson/polarimeter/issues/1#issuecomment-7246206106)
reports physically connected colored leads: red→TB6612FNG AO1, black→AO2,
green→common GND, blue→the ESP32 3.3 V pin beside GND on the D22 side,
yellow→D22/GPIO22, white→D23/GPIO23. These are OWNER-REPORTED PHYSICALLY
CONNECTED routes, not verification of colored-lead electrical functions.
GPIO22/23 replace older GPIO32/33 encoder suggestions; driver18/19/21 remains
reported. Encoder supply compatibility, lead pinout, output topology/voltage,
quadrature/decoder and counts/revolution remain UNKNOWN. No power/test was reported.

Keep USB and motor energy disconnected pending pinout/supply/logic verification;
independent motor-energy isolation is required before any later authorized reset
because the recovered legacy sketch can auto-start. No flash, port opening,
peripheral allocation or shaft/motor actuation follows from connection confirmation.
Use the [unpowered inspection and later diagnostic plan](encoder-inspection-and-diagnostic-plan.md).
