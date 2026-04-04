# Plot Validator Review — custom_smear_v3

**Reviewer role:** Plot validator  
**Date:** 2026-04-04  
**Figures directory:** `phase4_validation/outputs/figures/`

---

## File Presence Check

| Expected file | Present? |
|---------------|----------|
| `residual_z.png` | Yes |
| `residual_phi.png` | Yes |
| `residual_r.png` | Yes |
| `hit_multiplicity.png` | Yes |

All four expected figures are present. No Category A file-missing issues here.

---

## Per-Figure Inspection

### 1. `residual_z.png` — z Residual (barrel)

- **Title:** "z Residual (barrel)" — present and descriptive.
- **X-axis label:** `z_smeared - z_true [mm]` — present, with units [mm].
- **Y-axis label:** `Hits / bin` — present.
- **Entries:** 5000 — histogram is well-populated, not empty.
- **Distribution:** Gaussian-like centred near zero, mean ~0.0008 mm, Std Dev ~0.10 mm. Physically reasonable for a ~100 µm smearing sigma.
- **Legend:** Single series; no legend required.
- **Issues:** None.

**Result: PASS**

---

### 2. `residual_phi.png` — rphi Residual (barrel)

- **Title:** "rphi Residual (barrel)" — present and descriptive.
- **X-axis label:** `rphi_smeared - rphi_true [mm]` — present, with units [mm].
- **Y-axis label:** `Hits / bin` — present.
- **Entries:** 5000 — histogram is well-populated, not empty.
- **Distribution:** Narrow Gaussian centred near zero, mean ~−0.001 mm, Std Dev ~0.050 mm. Physically consistent with a ~50 µm rphi smearing sigma.
- **Legend:** Single series; no legend required.
- **Issues:** None.

**Result: PASS**

---

### 3. `residual_r.png` — R Residual (barrel)

- **Title:** "R Residual (barrel)" — present and descriptive.
- **X-axis label:** `R_smeared - R_true [mm]` — present, with units [mm].
- **Y-axis label:** `Hits / bin` — present.
- **Entries:** 5000 — not empty in the sense that all 5000 entries are filled.
- **Distribution:** All 5000 entries fall in a single bin at exactly zero (Mean = 0, Std Dev = 0). This is a delta function at zero — the r-coordinate is not being smeared, which is physically correct for a cylindrical tracker where only rphi and z are smeared. The histogram is therefore not "empty"; it records a deliberate non-smearing result.
- **Legend:** Single series; no legend required.
- **Issues (Category B):** The delta-function appearance with no visible spread could confuse a reader unfamiliar with cylindrical geometry. A short axis title annotation or plot note clarifying "r not smeared by design" would improve readability. This is a presentation issue, not a data issue.

**Result: PASS (with Category B note)**

---

### 4. `hit_multiplicity.png` — Hit Multiplicity per Event

- **Title:** "Hit Multiplicity per Event" — present and descriptive.
- **X-axis label:** `Hits per event [hits]` — present, with units [hits].
- **Y-axis label:** `Events / bin` — present.
- **Entries:** 100 events, each with exactly 50 hits (Mean = 50, Std Dev = 0). Delta function at 50 hits/event.
- **Distribution:** Consistent with the TestSimHitProducer generating a fixed number of synthetic hits per event. Not empty; entries = 100 matches EvtMax.
- **Legend:** Single series; no legend required.
- **Issues (Category B):** The x-axis range extends to 200 while all data sits at 50, making the histogram appear sparse. A tighter axis range (e.g. 0–100) would improve readability. Minor presentation issue.

**Result: PASS (with Category B note)**

---

## Issue Summary

| ID | Category | Figure | Description |
|----|----------|--------|-------------|
| B1 | B | `residual_r.png` | Delta-function at zero with no annotation explaining r is not smeared by design; could mislead readers. Recommend adding a text note or adjusting axis range to make the zero-spread intentional. |
| B2 | B | `hit_multiplicity.png` | X-axis range (0–200) is too wide relative to the data range (all entries at 50); tighten the range to improve readability. |

No Category A issues found.

---

## Verdict

**PASS**

All four figures are present, non-empty, labelled with appropriate axis labels and units, and titled. The two Category B issues (B1, B2) are presentation-only and do not block correctness. They should be addressed before the final report.
