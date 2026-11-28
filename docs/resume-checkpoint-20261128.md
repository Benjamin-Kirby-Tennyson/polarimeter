# Current checkpoint — Stage 8 ready for review

2026-11-28. Offline diagnostic increment completed following Stage7 acceptance
and the owner's confirmed six-wire connection report. See [Stage8](offline-stage8.md),
[encoder inspection plan](encoder-inspection-and-diagnostic-plan.md) and
[build evidence](build-evidence-stage8-20261128.json).

Draft PR: https://github.com/Benjamin-Kirby-Tennyson/polarimeter/pull/2
Branch: codex/offline-rotation-lab-20261127
Verified source: 3aadc12a5c318813d323c468fea9f9eebe930807
Successful CI: https://github.com/Benjamin-Kirby-Tennyson/polarimeter/actions/runs/46193326842
Native diagnostic24/24 and retained controller/motion54273/54273 passed, ASan/UBSan.
Both ESP32 images compiled/linked; disabled-mode diagnostic configuration failed
as intended. ZIP/component hashes independently verified. Pi suite195 including11
GUI tests belongs to Stage7, not a new Stage8 run. No application/GUI changes.

Owner-reported connected routes: redAO1, blackAO2, greencommonGND, blueboard3.3V,
yellowGPIO22, whiteGPIO23. Lead electrical functions, supply compatibility, output
levels/topology, decoder/CPR and exact board remain UNKNOWN. Keep motor energy
and USB disconnected pending evidence; the recovered legacy sketch reportedly
auto-starts on reset. GPIO22/23 are proposed reservations, not live allocations.

The separate firmware/encoder-diagnostic project has unavailable input, no motor
backend, no CPR/angle defaults and a heap-free raw-count observer. No C++ compiler
or downloaded executable ran on the Pi; no port, power, flash, live peripheral
allocation or shaft/motor movement occurred. Next step: independent review and
unpowered checklist evidence, then separately agreed logic-only/commissioning
gates. No automatic merge. Preserve existing local dirty work and .git; publish
using expected-head GitHub Git-data operations without reset/stash/force-push.
