# Phase 1 Design Review — Critical

## Verdict: PASS_WITH_MINOR

---

## Category A Issues (must fix before Phase 2)

None.

---

## Category B Issues (fix before PASS)

- **B1: `execute()` signature mismatch — `const` qualifier.**
  Section 12 correctly requires `execute()` to be declared `const`, and the
  conventions example (`Gaudi::Algorithm`) shows `StatusCode execute() override`
  without `const`. Modern Gaudi (≥ v36) does declare `execute() const` at the
  base-class level, but the conventions file example omits `const`. The design
  text (Section 12) is correct; Phase 2 implementer must follow Section 12, not
  the conventions snippet. No change needed in DESIGN.md itself — just flag for
  the implementer: use `StatusCode execute(const EventContext&) const override`
  (the modern signature) rather than bare `StatusCode execute() override`.
  Recommend adding the exact intended override signature to Section 12 to
  remove ambiguity.

- **B2: `DataHandle` re-initialisation rationale incomplete.**
  Section 2 states "DataHandle names must be re-bound in `initialize()` after
  property resolution" but the design never specifies *how* this re-binding is
  done (e.g., constructing a new `DataHandle` in `initialize()`, or using
  `DataHandle::updateKey()`). Phase 2 implementers may default to constructing
  `DataHandle` members with the literal string at declaration time, ignoring the
  property value entirely. Recommend adding a one-line implementation note
  (e.g., "Use `DataHandle::updateKey(m_inputCollection)` in `initialize()` or
  construct the handle in `initialize()` rather than at member-variable
  declaration.").

- **B3: `SimTrackerHit::quality` field omitted from field mapping.**
  The known-EDM4hep facts note that `SimTrackerHit` has a `quality` (int32)
  field. The field mapping table (Section 6) correctly sets
  `TrackerHit3D::setQuality(0)` but marks the SimTrackerHit side as
  "no equivalent". In modern EDM4hep (≥ 0.10) `SimTrackerHit` *does* have
  `getQuality()`. The design's choice to hard-code zero is valid (it is a
  reconstruction output, not a simulation quantity), but the table note is
  misleading. Recommend updating the note to: "SimTrackerHit has `getQuality()`
  in ≥ EDM4hep 0.10, but quality is set to 0 as a reconstruction convention."

- **B4: `TestSimHitProducer` — missing `operator()()` return type and
  `const`-correctness note in Section 12.**
  Section 12 mentions `operator()()` but does not state that in
  `k4FWCore::Producer` the operator must be `const` and return
  `edm4hep::SimTrackerHitCollection` by value. Since `m_rng` is `mutable`, this
  must be stated explicitly so the implementer does not accidentally declare a
  non-const operator or try to return a pointer. Recommend adding: "operator()()
  must be declared `edm4hep::SimTrackerHitCollection operator()() const override`
  and return by value."

---

## Category C Suggestions

- **C1: CovMatrix populated with zeros vs. smearing sigmas.**
  Section 6 notes "Set all elements to zero for simplicity unless a future
  review requests propagation of the smearing sigmas." Filling a covariance
  matrix with all zeros is technically valid but physically incorrect
  (it implies infinite precision). A simple diagonal fill with
  `sigma_x^2, 0, sigma_z^2 (or sigma_r^2), 0, 0, sigma_phi^2` would be more
  useful for downstream consumers. This is a suggestion, not a blocker.

- **C2: Histogram range may be too narrow for large sigma values.**
  All four residual histograms are booked with range [-1, +1] mm. The default
  `SigmaZ = 0.1 mm` and `SigmaPhi = 0.05 mm` fit comfortably, but if a user
  increases sigma (e.g., to 0.5 mm), ~32% of entries will overflow. Consider
  widening the default range to [-3, +3] mm or making the range configurable.

- **C3: No validation plan section in DESIGN.md.**
  The Phase 1 CLAUDE.md requires a "Validation plan" section (§8) describing
  what Phase 4 will check. DESIGN.md ends at Section 12 without a dedicated
  validation plan. This is a gap against the phase template, though Section 12
  partially serves this purpose. Recommend adding a brief Section 13 describing
  expected histogram shapes (Gaussian with sigma matching property values),
  expected hit counts (50 hits/event × 100 events = 5000 fills), and the
  pull-distribution check (mean ≈ 0, width ≈ 1 after normalising by sigma).

- **C4: `find_package(ROOT)` component list.**
  CMake section uses `find_package(ROOT REQUIRED COMPONENTS Hist)`. If
  `TH1F` is used, `Hist` is sufficient, but linking only `ROOT::Hist` may
  omit `ROOT::Core` on some installations. This is typically handled
  transitively, but an explicit `ROOT::Core` in `LINK_LIBRARIES` is
  belt-and-suspenders and avoids linker surprises.

- **C5: Steering file imports `from Configurables import THistSvc` — verify
  module path.**
  In some Gaudi versions `THistSvc` is imported as
  `from GaudiSvc.GaudiSvcConf import THistSvc`. The exact import depends on
  the installed Gaudi version; Phase 2 should verify this at build time and
  fall back if needed.

---

## Checklist

- [x] Pattern choice justified against alternatives
- [x] All collections have explicit EDM4hep types
- [x] All properties have defaults and docstrings
- [x] No invented API (every class/method corresponds to real Gaudi/k4FWCore/EDM4hep APIs)
- [x] CMake target and link libraries specified
- [x] TrackerHit3D field mapping is correct and complete (no phantom fields)
- [x] Random engine strategy is coherent (mutable member for const execute())
- [x] Histogram registration paths match THistSvc stream name (`/output/` matches stream `"output"`)

---

## Summary

The design is architecturally sound and internally consistent. All EDM4hep
types are real and correctly named. The field mapping accurately reflects
TrackerHit3D's actual fields (cellID, type, quality, time, eDep, eDepError,
position, covMatrix). No phantom fields are used. The `mutable` strategy for
both `m_rng` and histogram pointers is correct for a `const execute()`.
The histogram stream name `"output"` matches the `/output/` path prefix.
The CMake target and link libraries are complete and correct.

The four B-items are minor implementation-clarity gaps that should be resolved
in DESIGN.md before Phase 2 begins, but none of them indicate a fundamentally
wrong design decision. Advancement to Phase 2 is recommended after the B-items
are addressed (or accepted and passed to the implementer as explicit notes).
