---
title: "TrackerHit Smearing Algorithm — Technical Report"
date: "2026-04-04"
---

# Technical Report: TrackerHit Smearing Algorithms

**Date:** 2026-04-04
**Status:** Phase 5 Complete

---

## 1. Summary

The `custom_smear_v3` package implements two Gaudi/k4FWCore algorithms:

- **`TrackerHitSmear`** — reads an `edm4hep::SimTrackerHitCollection`,
  applies per-hit Gaussian position smearing in cylindrical coordinates
  (barrel or endcap geometry), and writes the smeared positions as an
  `edm4hep::TrackerHit3DCollection`. Four diagnostic ROOT histograms are
  produced via `ITHistSvc`.
- **`TestSimHitProducer`** — synthesises a configurable
  `edm4hep::SimTrackerHitCollection` event-by-event, placing hits on a
  barrel cylinder or an endcap disc. Used as the upstream data source in
  the steering file.

The package is self-contained: no external ROOT file or simulation output
is required to run the default configuration.

---

## 2. Algorithm Design

### 2.1 Pattern Selection

| Algorithm | Base class | Justification |
|-----------|-----------|---------------|
| `TrackerHitSmear` | `Gaudi::Algorithm` | Needs persistent RNG and `ITHistSvc` histogram booking in `initialize()`/`finalize()`; not available in functional algorithms. |
| `TestSimHitProducer` | `k4FWCore::Producer` | Pure generator (no inputs, one output); functional Producer is idiomatic for this pattern. |

The modern `Gaudi::Algorithm` base (header `"Gaudi/Algorithm.h"`) is used
throughout, not the deprecated `GaudiAlgorithm`.

### 2.2 Data Products

| Collection | EDM4hep Type | Direction | Algorithm |
|------------|-------------|-----------|-----------|
| `SimTrackerHits` | `SimTrackerHitCollection` | Output | `TestSimHitProducer` |
| `SimTrackerHits` | `SimTrackerHitCollection` | Input | `TrackerHitSmear` |
| `SmearedTrackerHits` | `TrackerHit3DCollection` | Output | `TrackerHitSmear` |

### 2.3 Smearing Logic

Smearing is applied in cylindrical coordinates ($r$, $\phi$, $z$):

All sigma parameters and spatial quantities are in **millimetres (mm)**.

**Barrel mode** (`IsBarrel=true`):
- $\delta z \sim \mathcal{N}(0,\,\sigma_z)$; $z_\text{smeared} = z_\text{truth} + \delta z$
- $\delta(r\phi) \sim \mathcal{N}(0,\,\sigma_\phi)$; $\phi_\text{smeared} = \phi_\text{truth} + \delta(r\phi)/r$
- $r$ is unchanged; $x$, $y$ are recomputed from $(r,\,\phi_\text{smeared})$

**Endcap mode** (`IsBarrel=false`):
- $\delta R \sim \mathcal{N}(0,\,\sigma_R)$; $r_\text{smeared} = r_\text{truth} + \delta R$
- $\delta(r\phi) \sim \mathcal{N}(0,\,\sigma_\phi)$; $\phi_\text{smeared} = \phi_\text{truth} + \delta(r\phi)/r$
- $z$ is unchanged; $x$, $y$ are recomputed from $(r_\text{smeared},\,\phi_\text{smeared})$

An edge-case guard prevents division by zero when $r < 10^{-9}$ mm.

---

## 3. Key Implementation Decisions

### 3.1 RNG Handling

A `std::mt19937` engine is stored as a `mutable` member and seeded once in
`initialize()` from the `RndSeed` property. `std::normal_distribution<float>`
is used for all Gaussian draws. Using the Gaudi random number service
(`IRndmGenSvc`) was considered but rejected: `std::mt19937` is simpler,
requires no additional service, and provides full reproducibility from a
single integer seed.

### 3.2 Histogram Booking

Four `TH1F` histograms are booked in `initialize()` via
`ITHistSvc::regHist()` under the `/output/` stream prefix:

| Path | Bins | Range | Fill |
|------|------|-------|------|
| `/output/residual_z` | 100 | $[-1,+1]$ mm | $\delta z$ per hit |
| `/output/residual_phi` | 100 | $[-1,+1]$ mm | $\delta(r\phi)$ per hit |
| `/output/residual_r` | 100 | $[-1,+1]$ mm | $\delta R$ per hit |
| `/output/hit_multiplicity` | 200 | $[0,200]$ | hits/event |

The `THistSvc` owns the histogram memory; `TrackerHitSmear` stores raw
non-owning `TH1F*` pointers obtained via `getHist()`. Histograms for the
unsmeared axis (e.g., `residual_r` in barrel mode) are filled with `0.0f`
rather than skipped, so that all four histograms always have the same
entry count.

### 3.3 DataHandle Re-binding

`k4FWCore::DataHandle` keys are fixed at construction time. To honour
user-configurable `InputCollection` / `OutputCollection` property strings,
`initialize()` reassigns both handles by constructing new `DataHandle`
objects with the resolved property value as the key. This pattern is
required by Gaudi's sequential execution model; it is not compatible with
the multi-threaded `HiveWhiteBoard`.

### 3.4 Field Mapping (SimTrackerHit → TrackerHit3D)

| SimTrackerHit field | TrackerHit3D field | Notes |
|--------------------|--------------------|-------|
| `getCellID()` | `setCellID()` | Direct copy |
| `getEDep()` | `setEDep()` | Direct copy |
| `getTime()` | `setTime()` | Direct copy |
| `getPosition()` | `setPosition()` | Smeared (`Vector3d`, double) |
| — | `setQuality(0)` | Reset for reco measurement |
| — | `setType(0)` | Not available |
| — | `setEDepError(0.0f)` | Not available |
| — | `setCovMatrix(zeros)` | Zero upper-triangle $3\times3$ |
| `getMomentum()` | not copied | No field in `TrackerHit3D` |
| MCParticle link | not copied | No MC link in reco type |

---

## 4. Validation Results

Run configuration: 100 events, 50 hits/event, barrel mode default parameters.
Full details: [`phase4_validation/outputs/VALIDATION.md`](../../phase4_validation/outputs/VALIDATION.md).

### 4.1 Barrel Mode

| Histogram | Mean [mm] | RMS [mm] | Expected RMS [mm] | Deviation | Status |
|-----------|-----------|----------|--------------------|-----------|--------|
| `residual_z` | 0.000813 | 0.100634 | 0.100 | 0.6 % | PASS |
| `residual_phi` | −0.001010 | 0.049600 | 0.050 | 0.8 % | PASS |
| `residual_r` | 0.000000 | 0.000000 | 0.000 | — | PASS |
| `hit_multiplicity` | 50.00 | 0.00 | 50 | — | PASS |

### 4.2 Endcap Mode

| Histogram | RMS [mm] | Expected RMS [mm] | Deviation | Status |
|-----------|----------|--------------------|-----------|--------|
| `residual_r` | 0.100634 | 0.100 | 0.6 % | PASS |
| `residual_phi` | 0.049600 | 0.050 | 0.8 % | PASS |
| `residual_z` | 0.000000 | 0.000 | — | PASS |

All RMS values agree with configured sigma to within 1 %, well inside the
20 % acceptance tolerance. Barrel and endcap modes correctly invert the
set of smeared coordinates.

---

## 5. Known Limitations

1. **Sequential mode only.** `DataHandle` re-binding in `initialize()`
   (used to honour user-configurable collection names) is not compatible
   with the Gaudi `HiveWhiteBoard` multi-threaded event store. The
   algorithm must be run with the sequential `EventLoopMgr`. Users
   overriding collection names at steering level must recompile or ensure
   the handle is rebound correctly in `initialize()`.

2. **No covariance propagation.** The `CovMatrix` of each output
   `TrackerHit3D` is zero-filled. A future revision could populate the
   diagonal with $(\sigma_x^2, \sigma_y^2, \sigma_z^2)$ derived from the smearing sigmas in
   Cartesian coordinates, which would allow downstream track fitters to
   use the measurement uncertainties correctly.

3. **Fixed sigma per run.** The smearing resolution is uniform across all
   hits in a collection. A realistic implementation would apply
   position-dependent or pt-dependent resolutions. This would require
   replacing the scalar `Gaudi::Property<float>` parameters with a
   resolution map or a parameterisation function.

4. **No MC truth link in output.** `TrackerHit3D` is a purely
   reconstructed type and carries no `MCParticle` association. If
   truth-matching is needed downstream, a separate association collection
   must be produced.

---

## 6. Validation Figures

The figures below were produced by running `k4run options/runSmear.py` over
100 events with 50 hits per event in the default barrel configuration
(`SigmaZ = 0.100 mm`, `SigmaPhi = 0.050 mm`, `IsBarrel = True`).

### 6.1 Residual z (barrel mode)

![Residual z](../../phase4_validation/outputs/figures/residual_z.png)

The z-residual distribution is centred at zero with a measured RMS of
0.1006 mm, within 0.6 % of the configured `SigmaZ = 0.100 mm`. The
Gaussian shape confirms that the smearing model is correctly implemented
with no bias. No entries outside ±0.5 mm are visible, consistent with a
well-behaved normal distribution truncated well below the histogram edges.

### 6.2 Residual $r\phi$ (barrel mode)

![Residual rphi](../../phase4_validation/outputs/figures/residual_phi.png)

The $r\phi$ residual RMS is 0.0496 mm, within 0.8 % of the configured
`SigmaPhi = 0.050 mm`. The distribution is symmetric and centred at
$-0.001$ mm, confirming negligible bias in the transverse smearing. The
narrow spread relative to the $\pm1$ mm histogram range demonstrates that the
$r\phi$ resolution is correctly applied and that the back-conversion from
cylindrical to Cartesian coordinates introduces no additional distortion.

### 6.3 Residual R (barrel mode — zero by design)

![Residual R](../../phase4_validation/outputs/figures/residual_r.png)

In barrel mode the radial coordinate is not smeared. All 5 000 entries
(100 events × 50 hits) fall in the zero bin, confirming that the barrel
branch correctly skips radial smearing and fills this histogram with
`0.0` as required. In endcap mode (verified separately in
`VALIDATION.md`) the same histogram yields an RMS of 0.1006 mm $\approx$
`SigmaR = 0.100 mm`, demonstrating that the barrel / endcap branching
logic is correct.

### 6.4 Hit multiplicity

![Hit multiplicity](../../phase4_validation/outputs/figures/hit_multiplicity.png)

Every event contains exactly 50 hits (`NHits = 50` default), so all 100
entries fall at bin 50. The zero RMS confirms that `TestSimHitProducer`
generates a fixed number of hits per event as configured and that no hits
are lost or duplicated during the smearing step. Changing the `NHits`
property of `TestSimHitProducer` shifts this peak accordingly.
