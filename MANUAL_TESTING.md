# Manual Testing Execution Log — SCPMS Phase 3 (Team 10)

| ID | Feature / FR | Steps Executed in `scpms` (`WebPortalView`) | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| MT-01 | University SSO Login (`FR01`) | Menu `1` -> `SSO-20255084` (Active Student) then `SSO-INACTIVE` | Active Student enters dashboard; Inactive denied | PASS |
| MT-02 | Visitor One-Time Token (`FR01/FR03`) | Menu `2` -> `TOKEN-GUEST-123` -> Plate `VIS101`; retry token | Issues active QR `VisitorPass`; reuse rejected | PASS |
| MT-03 | Vehicle Approval & Permit (`FR02`) | Student registers `ABC123` -> Admin `A1` approves -> Student applies for Semester permit | Vehicle approved, fee processed, Active QR issued | PASS |
| MT-04 | ANPR Gate & Guard Fallback (`FR05/FR06`) | Officer `O1` tests `G-1` with `ABC123` at `95%` then `60%` -> resolves manual review | `95%` auto-opens & decrements Zone A; `60%` flagged | PASS |
| MT-05 | Citations & Appeals (`FR07-FR09`) | Officer issues citation -> Student submits appeal -> Supervisor `SUP1` reduces fine to `100` | Fine updated to 100 EGP, duplicate appeal blocked | PASS |
| MT-06 | Capacity & CSV Persistence (`FR11`) | Admin `A1` updates `Z-B` capacity to `350` -> restart app | Capacity `350` reloaded cleanly from `scpms_zones.csv` | PASS |
