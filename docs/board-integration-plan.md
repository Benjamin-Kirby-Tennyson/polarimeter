# Proposed board-specific integration plan — UNKNOWN fields retained

2026-11-28. Offline design for review, not deployment or physical authorization.
The operational image/driver does not yet exist. Mock self-tests compile only
when CONFIG_QWP_MOCK_SELFTEST is enabled; disabling it fails the build. Real
UART/PCNT/LEDC/motor outputs remain unavailable, independent of simulation gains.

| Boundary | Current evidence | Required decision / blocker |
| --- | --- | --- |
| ESP32 board/flash | Chip family ESP32-D0WD-V3 reported; historical sketch inspected by ChatGPT | Exact development-board/module, flash size, boot strapping and partition plan UNKNOWN. No SDK defaults identify the actual board. |
| Existing firmware | Recovered Test1.ino reported with automatic full-HIGH timed motion on reset | Preserve original privately and verify provenance. Flashed bytes UNKNOWN. Verified motor-energy isolation before any later authorized connection/reset/port open. |
| Driver signals | GPIO18/19/21 in recovered source; STBY high reported | Physically verify carrier and pin-to-pin nets/unused inputs/decoupling. No actual GPIO assignment compiled into a live backend. |
| Energy isolation | Independent default-inhibited path UNKNOWN | Reviewed circuit must remove motor energy at boot/reset/disconnect/crash and permit independent manual stop. STBY hard-high/software STOP alone does not establish this. No arbitrary component/current limit selected. |
| Encoder PCNT | OWNER-REPORTED CONNECTED: yellow→GPIO22, white→GPIO23, blue→board3.3V, green→commonGND; red→AO1, black→AO2. Lead functions/supply compatibility/logic/decoder/CPR UNKNOWN. | GPIO22/23 reserved in compile-only BoardPlan, replacing32/33 suggestions. No live peripheral allocation. Resolve actual pinout, supply and levels first; inspect I2C/SPI conflicts. See the dated inspection/diagnostic plan. |
| Mechanical coordinates | V3.3 60→36, sign -1 assumed installed | Confirm actual teeth/fit/zero/backlash and independent mechanical-reference evidence. Combined travel+reference loss is intentionally not cleared by coordinate re-zero; requires reviewed inhibited reset/recommissioning. |
| Motor control | Portable simulated trajectory/PI, bounded signed demand | Physical plant/current/thermal/stopping/tuning remain UNKNOWN. No fixture gains/PWM/limits can be copied into an operational driver. Reversal velocity policy is not bridge truth-table/brake validation. |
| Clock/transport | Offline framed endpoint and raw timestamp contracts | Real baud/installed protocol, clock offset/drift/delay bounds UNKNOWN. Bootstrap new boot/session/reference; reject expired mappings and retain UNKNOWN on loss. No live serial adapter. |
| Optical input | PM103A/S122C/795 nm/10 Hz historical header reported | Current device/interface/exposure/calibration/zero UNKNOWN. Keep model a.u. distinct from historical W. Explicit detector/host clock association before real analysis. |
| SDK/CI | Pinned self-test build evidence only | Review supported patched SDK, action pins, board-specific config, heap/stack/WCET, OOM/reset/default outputs before a separate operational image or target execution. |

The next concrete handoff is the owner's unpowered checklist A evidence, plus
private preservation of the recovered sketch/archive. Logic-only and powered
commissioning remain separate reviewed approvals. Do not upload the old sketch,
open Serial Monitor, infer a baud or energize incomplete mechanics.


The [encoder inspection and diagnostic plan](encoder-inspection-and-diagnostic-plan.md)
records the owner's full six-wire routing confirmation and concrete unpowered
checklist. `firmware/encoder-diagnostic` is a separate compile-only raw-count
architecture with unavailable physical input and no motor backend. Unknown
board/lead/supply/logic/isolation/decoder fields remain explicit; neither this
image nor the Stage7 mock is an operational image. Actual flash, logic power,
port opening and any shaft movement require separately reviewed prerequisites.
