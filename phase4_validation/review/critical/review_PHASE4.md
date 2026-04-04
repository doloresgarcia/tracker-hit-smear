# Phase 4 Critical Review — TrackerHitSmear (custom_smear_v3)

**Reviewer role:** Critical  
**Date:** 2026-04-04  
**Artifact reviewed:** `phase4_validation/outputs/VALIDATION.md`

---

## Checklist Evaluation

### 1. All expected outputs present and non-empty

| Histogram | Entries reported | File present | File non-empty |
|-----------|-----------------|--------------|----------------|
| `residual_z` | 5 000 | Yes | Yes (13 KB PNG) |
| `residual_phi` | 5 000 | Yes | Yes (12 KB PNG) |
| `residual_r` | 5 000 | Yes | Yes (11 KB PNG) |
| `hit_multiplicity` | 100 | Yes | Yes (12 KB PNG) |

All four required histograms are reported as present and non-empty with physically reasonable fill counts (5 000 = 100 events × 50 hits/event). **CHECK: PASS**

### 2. Numeric cross-checks with quantitative results

At least one quantitative cross-check is required. The report provides five:

| Check | Expected | Observed | Deviation | Verdict |
|-------|----------|----------|-----------|---------|
| `residual_z` RMS | 0.100 mm | 0.100634 mm | 0.6 % | PASS |
| `residual_phi` RMS | 0.050 mm | 0.049600 mm | 0.8 % | PASS |
| `residual_r` RMS (barrel) | 0.000 mm | 0.000 mm | 0 % | PASS |
| `hit_multiplicity` mean | 50.00 | 50.00 | 0 % | PASS |
| `residual_r` RMS (endcap) | 0.100 mm | 0.100634 mm | 0.6 % | PASS |

All deviations are well within the 20 % tolerance threshold. The statistical interpretation (≈1 % precision at 5 000 entries) is physically sound. **CHECK: PASS**

### 3. Property variation verified (endcap mode)

The report documents an independent run with `IsBarrel=False` and `ProduceEndcap=True` using `options/run_smear_endcap.py`. The axis inversion — r smeared in endcap, z unsmeared — is confirmed quantitatively:

- `residual_r` RMS = 0.100634 mm (expected 0.100 mm, +0.6 %)
- `residual_z` RMS = 0.000 mm (expected zero — axis not smeared)
- `residual_phi` RMS = 0.049600 mm (expected 0.050 mm, −0.8 %)

This constitutes a valid property-variation test. **CHECK: PASS**

### 4. Figures referenced in VALIDATION.md exist in figures/

All four figures referenced are confirmed present on disk:

| Referenced path | On disk | Size |
|-----------------|---------|------|
| `figures/residual_z.png` | Yes | 13 KB |
| `figures/residual_phi.png` | Yes | 12 KB |
| `figures/residual_r.png` | Yes | 11 KB |
| `figures/hit_multiplicity.png` | Yes | 12 KB |

No broken references. **CHECK: PASS**

---

## Issue Log

| Category | ID | Description | Resolution |
|----------|----|-------------|------------|
| — | — | No issues found | — |

No Category A, B, or C items identified.

---

## Verdict

**PASS**

All four checklist items are satisfied:
- All expected histograms are present and non-empty.
- Multiple quantitative cross-checks are documented with results within tolerance.
- Endcap mode is explicitly tested and its axis-inversion behaviour is confirmed numerically.
- All figures referenced in the report exist on disk and are non-empty.

Phase 4 validation is complete. The algorithm may advance to Phase 5.
