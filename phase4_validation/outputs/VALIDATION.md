# Phase 4: Validation Report

**Date:** 2026-04-04
**Algorithm:** TrackerHitSmear (custom_smear_v3)
**Overall Verdict: PASS**

---

## 1. Histogram Inventory

Input file: `smear_output.root` (barrel run, 100 events × 50 hits = 5 000 entries).

| Histogram | Title | Entries | Present |
|-----------|-------|---------|---------|
| `residual_z` | z residual | 5 000 | Yes |
| `residual_phi` | rφ residual | 5 000 | Yes |
| `residual_r` | R residual | 5 000 | Yes |
| `hit_multiplicity` | Hit multiplicity | 100 | Yes |

All four histograms are present and non-empty. **Check: PASS**

---

## 2. Numeric Cross-Checks — Barrel Mode

Properties in effect: `IsBarrel=True`, `SigmaZ=0.1 mm`, `SigmaPhi=0.05 mm`, `SigmaR=0.1 mm`, 100 events, 50 hits/event.

### 2a. Residual distributions (smeared axes)

| Histogram | Mean [mm] | RMS [mm] | Expected RMS [mm] | Deviation | Status |
|-----------|-----------|----------|--------------------|-----------|--------|
| `residual_z` | 0.000813 | 0.100634 | 0.100 | 0.6 % | **PASS** |
| `residual_phi` | −0.001010 | 0.049600 | 0.050 | 0.8 % | **PASS** |

Both RMS values are within 1 % of the configured sigma — well inside the 20 % tolerance.
Statistical precision at 5 000 entries is ≈ 1/√(2×5000) ≈ 1 %, consistent with the observed deviations.

### 2b. Radial residual (unsmeared axis in barrel mode)

| Histogram | RMS [mm] | Fraction of entries at zero | Status |
|-----------|----------|-----------------------------|--------|
| `residual_r` | 0.000000 | 1.000 | **PASS** |

All 5 000 entries sit in the zero bin, confirming that the barrel smearing leaves the radial coordinate unchanged.

### 2c. Hit multiplicity

| Histogram | Mean [hits] | RMS | Status |
|-----------|-------------|-----|--------|
| `hit_multiplicity` | 50.00 | 0.00 | **PASS** |

All 100 events have exactly 50 hits, as configured by `NHits=50`.

---

## 3. Property Variation Check — Endcap Mode

Steering file: `options/run_smear_endcap.py`
Properties changed: `smear.IsBarrel=False`, `producer.ProduceEndcap=True`
Output file: `smear_endcap_output.root`

In endcap geometry the algorithm smears **r** (and φ) but leaves **z** unchanged.

| Histogram | RMS [mm] | Expected RMS [mm] | Deviation | Status |
|-----------|----------|--------------------|-----------|--------|
| `residual_r` | 0.100634 | 0.100 (SigmaR) | 0.6 % | **PASS** |
| `residual_phi` | 0.049600 | 0.050 (SigmaPhi) | 0.8 % | **PASS** |
| `residual_z` | 0.000000 | 0.000 (unsmeared) | — | **PASS** |

Endcap mode inverts the smearing axes as expected. **Check: PASS**

---

## 4. Generated Figures

All figures saved under `phase4_validation/outputs/figures/`.

| File | Description |
|------|-------------|
| [`figures/residual_z.png`](figures/residual_z.png) | z residual — Gaussian centred at 0, σ ≈ 0.1 mm |
| [`figures/residual_phi.png`](figures/residual_phi.png) | rφ residual — Gaussian centred at 0, σ ≈ 0.05 mm |
| [`figures/residual_r.png`](figures/residual_r.png) | R residual — delta spike at 0 (barrel mode, r unsmeared) |
| [`figures/hit_multiplicity.png`](figures/hit_multiplicity.png) | Hit multiplicity — single bin at 50 hits/event |

Each figure includes: title, x-axis label with units ([mm] for residuals, [hits] for multiplicity), y-axis label.

---

## 5. Summary

| Check | Result |
|-------|--------|
| All 4 histograms present and non-empty | PASS |
| `residual_z` RMS ≈ SigmaZ (0.1 mm), deviation < 20 % | PASS |
| `residual_phi` RMS ≈ SigmaPhi (0.05 mm), deviation < 20 % | PASS |
| `residual_r` RMS = 0 in barrel mode | PASS |
| `hit_multiplicity` = 50 for all events | PASS |
| Endcap mode: `residual_r` RMS ≈ SigmaR (0.1 mm) | PASS |
| Endcap mode: `residual_z` RMS = 0 | PASS |
| No A-category issues | — |

**Verdict: PASS**

No histogram is empty. No RMS deviates more than 50 % from expectation (maximum observed deviation: 0.8 %). Barrel and endcap modes both behave correctly.
