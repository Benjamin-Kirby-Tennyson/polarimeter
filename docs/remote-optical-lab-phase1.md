# Remote optical laboratory — Phase 1 audit and architecture
Date: 2026-11-29 | Status: preliminary design, SIMULATION ONLY; physical control locked.

## Evidence and branch strategy
Audit baseline: main bd7fa031f1157eee0057dad0b7b26f3767588ab9; offline development snapshot 96e754d8e654f036b59220e70e804cf31e6dd258 (draft PR #2). New development/remote-optical-lab is based on the latter to reuse existing offline components. Neither main nor the Codex branch is changed or merged. Reconcile future upstream changes explicitly, preserving local dirty work. This is a source/interface audit, not full line-by-line safety certification; no test rerun, serial open, power, firmware flash, or hardware movement performed. Local Pi state and flashed firmware inaccessible.
Reviewed main AGENTS, README, acquisition source, health sampler/tests, hardware context; offline tree, Stage 8 report/checkpoint, hardware evidence, both firmware entrypoints, board diagnostic header, Python interface inventory, RotationSession implementation and proposed rev 0.2 protocol. Stage 7 reported 195 Python tests including 11 GUI; Stage 8 reported 24 native diagnostic and 54,273 controller/motion checks and compile-only images, not physical verification (CI 46193326842, source 3aadc12a5c318813d323c468fea9f9eebe930807). Not independently rerun here.
 
## Reuse
- Keep polarimeter.py, polarimeter_gui.py, polarimeter_rotation_gui.py and desktop-setup unchanged. Existing local GUI remains usable without internet; never run two hardware owners.
- Adapt RotationSession (explicit simulate=True, fixed 10/50 Hz fixtures, bounded 1000-point history, step/cancel/finish) and RotationWorker pattern; wrap rather than duplicate controller/plant/protocol. Existing session auto-starts virtual scan at construction, so construct only after admitted simulation request. Snapshot fields currently omit some required telemetry; extend via reviewed typed adapter, not truth-as-measurement.
- polarimeter_controller.py: OfflineController, Readiness, EncoderSample, simulated output. polarimeter_rotation.py: MemoryRotationLink and RotationHost. Protocol codec: payload <=1024, frame <=1050, chunk <=256, bounded parsing; use actual rev 0.2 contract and tests, never arbitrary serial strings. Proposed HELLO/CONFIGURE/ARM/HEARTBEAT/MOVE_TO/SET_VELOCITY/STOP/DISARM/CLEAR_FAULT are not installed-device commands. CRC is not authentication. Firmware main and encoder-diagnostic entrypoints compile-only, no live peripheral/output drivers. USBSerialBackend intentionally locked.
- OpticalAcquisition, OpticalClock, RotationLog: exposure-aware capture, association, metadata and logs. polarimeter_stokes.fit_records/analyze_csv: reuse fit and uncertainty with provenance and quality gates. Do not label synthetic arbitrary units watts. Do not silently clip nonphysical DoP; expose quality and uncertainty, separate any constrained estimate.
- desktop-setup/pi_health.py Sampler uses procfs, sysfs, bounded vcgencmd and standard library. Reuse via import adapter; no GUI import needed. Missing sensors remain null; simulation health is synthetic for public demo.

## Hardware evidence / blockers
Canonical sources: hardware-integration-context.md, hardware-evidence-20261128.md, offline-stage8.md, encoder-inspection-and-diagnostic-plan.md, physical-commissioning-checklist.md.
Reported routes PWMA GPIO18, AIN1 19, AIN2 21; yellow GPIO22, white GPIO23; red AO1, black AO2, green common GND, blue board 3.3 V. These are owner-reported connections, not electrical functions or safe voltage verification. STBY reported tied high; independent default-inhibited motor energy isolation absent/unverified. Encoder supply rating, logic voltage/topology, pullups/translation, A/B assignment, decoding and CPR unknown. Historical recovered Test1.ino reportedly uses 115200 and automatic full-drive bursts on boot, no configured PWM frequency or watchdog; actual flashed bytes unknown. USB opening/reset can cause motion if that sketch is installed. Keep energy and USB disconnected pending unpowered inspection and agreed independent isolation gate. Proposed 20 kHz is not verified. Stage 8 pins are reservations, not live allocations.
V3.3 source evidence reports driver 60 teeth / driven 36 (ratio 0.6), superseding older 36/60 description. Actual installed geometry unknown; assembly incomplete at evidence date. Synthetic 36000 counts/output turn, 21600 counts/QWP turn are fixture values only. Physical angle, zero, electrical/mesh signs, counts/rev, current, torque, safe RPM, stall and stop behavior unknown. Do not calculate physical RPM/angle from fixture counts. Calibrate at gearbox output and apply measured driven/driver ratio once. Historical detector PM103A+S122C, 795 nm, 0.1 s interval is documented not current interface; detector integration/exposure, timing, calibration, current chain unknown. No nominal speed as operating limit. Fourth-harmonic Nyquist requires f_sample > 8 f_rotation; real exposure/timing requires margin.
 
## Proposed architecture (not yet implemented)
```mermaid
flowchart TD
  Public[Public portfolio static simulation] --> BrowserSim[Browser-only synthetic model]
  Remote[Authorized remote browser] --> VPN[Private VPN and HTTPS]
  Local[Local browser] --> API
  VPN --> API[FastAPI single worker: REST + read-only WebSocket]
  API --> Auth[Role check and exclusive operator lease]
  Auth --> Engine[Single instrument owner / bounded command queue]
  Engine --> Sim[Existing simulation and rotation session]
  Engine --> Lock[Physical HAL: LOCKED]
  Lock -. future verified serial .-> ESP[ESP32 local safety controller]
  ESP -. reviewed outputs .-> Driver[TB6612FNG and QWP motor]
  Encoder[Encoder] -. verified feedback .-> ESP
  Estop[Independent energy isolation] -. hardware path .-> Driver
  Sim --> Acquisition[Acquisition and synchronized samples]
  Detector[Optical detector] -. future verified adapter .-> Acquisition
  Acquisition --> Science[Stokes fit, calibration, uncertainty]
  Acquisition --> Storage[CSV raw records + SQLite metadata]
  Science --> Engine
  Health[Pi health sampler] --> Engine
  Engine --> API
  Tk[Existing Tkinter standalone] -. future mutually exclusive client .-> Engine
```
Public demo has no credentials, private hostname, network path, or backend capable of real motor commands. Separate deployment; browser-only simulation or reviewed public replay files. Private API never accessible via public ingress. Local GUI remains standalone in initial release. Later local and remote clients share a single service owner; lock/mutual exclusion before hardware enable. Device watchdog independent of browser/backend/Pi; no automatic rearm or restart.
 
## Technology decisions (proposed)
FastAPI + Uvicorn one worker, standard-library queue/thread for single owner, REST versioning/OpenAPI and read-only WebSocket; no Celery/Redis/Kubernetes/Node runtime on Pi. Compare Flask (simpler HTTP, extra realtime stack) and Django (more full-stack machinery); FastAPI typed validation/ASGI fits requirements. Frontend static semantic HTML/CSS/ES modules, SVG/canvas plots and browser-side 3D sphere, no CDN runtime dependency; build outside Pi if needed. SQLite local metadata, single writer, short transactions, WAL only after installed-version/security/disk checks; raw CSV streamed, retention/quota and checksums. Systemd least-privilege service, venv --system-site-packages and prebuilt Debian packages/binary wheels only. Private overlay VPN e.g. Tailscale with explicit restrictive grants and HTTPS, app-level roles and CSRF/origin protection, no Funnel or forwarded public ports. Network choice not yet configured.
Reference: https://fastapi.tiangolo.com/advanced/websockets/ ; https://fastapi.tiangolo.com/deployment/concepts/ ; https://www.sqlite.org/wal.html ; https://tailscale.com/docs/features/access-control/grants/grants-explained .
 
Proposed measurable software budgets (not measured, not safety timings): <=150 MiB incremental combined service RSS target, <=5 Hz UI snapshots and 1 Hz health, per-client latest-only queue, 1000-point rolling display, bounded run time/sample count and disk retention. Start with one active experiment and four private viewers; benchmark on actual Pi alongside desktop, revise budgets from idle/peak RSS, CPU, swap, latency, thermal and dropped frames. Acquisition cadence independent of rendering; no silent sample drop in raw data. Offload fit/file I/O away from event loop; do not queue unbounded jobs. Hardware loop timing determined by verified firmware, not these UI settings.
 
## API v1 proposal (not implemented)
GET /api/v1/instruments (capabilities + mode + evidence)
GET /api/v1/instruments/{id}/state (freshness, source, null unknowns)
GET /api/v1/health; GET /api/v1/runs; GET /api/v1/runs/{id}; GET /api/v1/runs/{id}/csv
POST /api/v1/operator-lease (exclusive, expiring, authenticated)
POST /api/v1/instruments/{id}/runs (validated bounded simulation plan)
POST /api/v1/instruments/{id}/stop (priority, idempotent, cancels/revokes)
POST /api/v1/instruments/{id}/estop (latching software inhibit)
POST /api/v1/instruments/{id}/reset-fault (explicit, no restart)
POST /api/v1/instruments/{id}/calibrations (later approved workflow)
WS /api/v1/telemetry (read-only bounded snapshots; authenticated, origin checked).
Typed manual duty/direction/RPM controls only after adapter supports them; physical endpoints unavailable in initial build, not exposed by query parameter or environment toggle. Every snapshot has schema version, mode, instrument/run ID, sequence, monotonic time, UTC logging time, validity, freshness, units and explicit unknown fields. A command admission response is not motion completion; distinguish requested/acknowledged/observed/unknown. JSON rejects NaN/Inf/unknown keys/out-of-range values and stale leases. Use role viewer/operator/admin; admin cannot bypass hardware gates. CSRF protection, session expiry, origin checking, rate/body limits, audit log, no secrets in repo, no raw serial endpoint. Do not relay simulated heartbeats to hardware. Loss of remote lease leads to controlled stop/inhibit; device watchdog independently enforces validated timing. Disconnect never implies stopped; stale state UNKNOWN. STOP cannot clear latched fault. Independent physical emergency shutdown recommended and validated separately.
 
## Science and persistence
Store run ID, instrument ID, mode, code revision, schema, UTC/monotonic timing, clock mapping, calibration ID/hash, sampling period/exposure, geometry provenance, units, quality, raw detector and encoder records and fit diagnostics. Fit S0..S3 using exposure-aware model; normalized s=S/S0 only when valid positive S0, DoP=norm(s), DoLP=hypot(s1,s2), azimuth=atan2(s2,s1)/2, ellipticity=asin(s3/DoP)/2 for defined polarized component (sign convention verified). Mark azimuth undefined for circular or zero linear component; ellipticity undefined for zero polarized component. Report residuals, covariance/uncertainty and conditioning; distinguish fit uncertainty from systematic calibration errors. No physical estimates without valid calibration. Public demo must show synthetic data and truth vs estimate separately.
 
## Roadmap and acceptance gates
1. Phase 1: audit, branch, architecture and evidence register (this document). Reconcile local source, independent code review and run inherited tests before introducing changes.
2. Phase 2A: simulation-only vertical slice wrapping existing RotationSession, dashboard plots, stop/cancel, bounded telemetry and documented API. Fixed supported scan presets first; no invented physical PWM/RPM/encoder values. Unit, integration, browser responsive and adversarial input tests.
3. Phase 2B: science, history/export/metadata, Poincare sphere, uncertainty and diagnostics. Validate against known synthetic states, aliases, missing samples, invalid calibration, disk failure.
4. Phase 3: private auth/roles/lease, TLS, VPN, separate public static demo, systemd installation and resource profiling. Verify unauthorized requests/WS, cross-origin/CSRF, replay, disconnect, process restart, stale telemetry, disk full, slow clients, concurrent operators, no physical access.
5. Phase 4: only after independent review and owner approval: unpowered evidence, isolated logic diagnostics, safe firmware and transport verification, measured shutdown/stop timing, mechanically guarded supervised commissioning. No unattended test. Use existing commissioning checklist; record scope traces and acceptance criteria before enabling anything. No auto-restart or flash from web.
6. Phase 5: instrument registry and HAL for detector/TIA/oscilloscope/spectrum analyzer/optical power; capability discovery, independent calibration and safety envelope per instrument.
 
## Phase 1 completion and limitations
This commit adds documentation only. No dashboard, deployable API, new tests, authentication or hardware adapters claimed. Existing local GUI, source and both original branches unchanged. Next implement simulation vertical slice on this branch after baseline verification. No merge of draft PR or operational hardware authorization implied.
