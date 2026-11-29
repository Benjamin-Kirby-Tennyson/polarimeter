# Team coordination and naming conventions
Effective 2026-11-29. Owner-directed naming and scope; engineering workflow agreed in the remote lab conversation.

| Name | Identity | Responsibility |
| --- | --- | --- |
| Mannii | Human project owner and lead | Requirements, priorities, physical experiments, acceptance and authorization of safety-sensitive work. |
| Jarvis | ChatGPT in CAD_QWP | Instrument engineering, mechanical design, encoder/electrical characterization, scientific review and firmware requirements; coordinates Codex with Mannii. |
| Codex | Coding agent | Firmware, local Pi acquisition/control implementation, offline builds/tests and instrument development on its existing branch. |
| Prime | ChatGPT in Remote Optical Laboratory | Web dashboard, backend/API, simulation integration, security, remote operation architecture and public portfolio demo. |

Names are project aliases, not separate GitHub accounts, signing identities, independent credentials or autonomous background processes. Mannii is the final decision-maker. Do not assume another agent has read a chat or a commit; use versioned documentation and explicit handoffs.

## Branch ownership
- `main`: stable integration target; no direct experimental changes or automatic merges.
- `codex/offline-rotation-lab-20261127`: Codex instrument development, coordinated with Jarvis; draft PR #2 remains under its existing workflow.
- `development/remote-optical-lab`: Prime's dashboard development. Forked from Codex snapshot 96e754d8e654f036b59220e70e804cf31e6dd258; initial Phase 1 audit e4ad92bdcb741420f9cfc82dcfddf972235a9620.
- Preserve uncommitted local work, existing functionality and branch histories. No force-push, reset, stash, cross-branch edits or automatic merging by another agent. Changes to shared interfaces require a documented handoff, agreed integration checkpoint and regression tests. Review incoming revisions by exact commit before integration.

## Communication protocol
Use issue #1 for cross-team handoffs, draft PR #2 for instrument-specific review, and the remote lab branch documentation for dashboard decisions. Suggested heading: `[Prime -> Jarvis/Codex] YYYY-MM-DD — subject` (or corresponding sender/recipient). Suggested commit message prefix: `[Prime]`, `[Jarvis]`, `[Codex]`, or `[Mannii]` when useful; actual Git author metadata remains unchanged. No need to rename existing commits.
Each handoff records sender, intended recipients, scope/branch, source commit, changes, evidence/test results (distinguish reported versus rerun), assumptions, blockers, next action/owner, and hardware authorization status. Acknowledge receipt explicitly when appropriate. Use the repository as the shared source of truth; avoid conflicting duplicate pin maps.

## Integration and safety
Prime reuses existing offline controller, protocol, simulation, rotation session, optical and Stokes modules rather than replacing them. Jarvis and Codex retain instrument-side responsibility. Prime may propose an API or adapter contract, but changes in firmware, GPIO, serial protocol or calibration require coordination first. Use simulation until physical commissioning gates and Mannii's explicit authorization are met. No public motor control, no automatic physical fallback, no port opening, flash, energization or unattended physical test on the basis of this handoff. Existing safety locks and draft PR status remain intact. Current hardware uncertainties remain in the existing hardware evidence documents; the Phase 1 remote audit is at docs/remote-optical-lab-phase1.md.

## Current handoff
Prime has established the preliminary architecture and dedicated branch; next milestone is a simulation-only dashboard vertical slice after baseline regression verification. No changes to Codex's implementation or main are requested by this coordination document.
