# custom_smear_v3 — TrackerHit Smearing Algorithms

Gaudi/k4FWCore plugin providing Gaussian position smearing of simulated
tracker hits for both barrel and endcap detector geometries.

---

## Purpose

`TrackerHitSmear` reads an `edm4hep::SimTrackerHitCollection`, applies
independent Gaussian smearing in cylindrical coordinates, and writes the
result as an `edm4hep::TrackerHit3DCollection`.

- **Barrel mode** (`IsBarrel=true`): smears the longitudinal coordinate *z*
  (sigma configurable via `SigmaZ`) and the azimuthal arc-length *r·φ*
  (`SigmaPhi`). The transverse radius *r* is kept fixed.
- **Endcap mode** (`IsBarrel=false`): smears the transverse radius *R*
  (`SigmaR`) and *r·φ* (`SigmaPhi`). The *z* coordinate is kept fixed.

Four diagnostic histograms (z, r·φ, and R residuals plus hit multiplicity)
are booked via `ITHistSvc` and written to a ROOT file at job end.

`TestSimHitProducer` is the upstream data source: it synthesises a
configurable `edm4hep::SimTrackerHitCollection` event-by-event using either
barrel or endcap geometry.

---

## Pattern Choice

`TrackerHitSmear` inherits from **`Gaudi::Algorithm`** (not a functional
`k4FWCore::Transformer`) for two reasons:

1. A persistent `std::mt19937` random engine must survive across events.
   Functional algorithms are stateless; storing mutable engine state
   requires `Gaudi::Algorithm`.
2. `ITHistSvc` histograms must be booked in `initialize()` and filled in
   `execute()`. Functional algorithms do not expose `initialize()` /
   `finalize()` lifecycle hooks.

`TestSimHitProducer` uses **`k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>`**,
the idiomatic k4FWCore pattern for algorithms that produce one collection
with no inputs. Its `std::mt19937` engine is declared `mutable`, which is
acceptable in k4FWCore functional producers.

---

## Collections

| Collection Name | EDM4hep Type | Direction | Algorithm |
|-----------------|-------------|-----------|-----------|
| `SimTrackerHits` | `edm4hep::SimTrackerHitCollection` | Output | `TestSimHitProducer` |
| `SimTrackerHits` | `edm4hep::SimTrackerHitCollection` | Input | `TrackerHitSmear` |
| `SmearedTrackerHits` | `edm4hep::TrackerHit3DCollection` | Output | `TrackerHitSmear` |

Collection names are the defaults; both are overridable via properties.

---

## Properties

### TrackerHitSmear

| Property | Type | Default | Description |
|----------|------|---------|-------------|
| `InputCollection` | `string` | `"SimTrackerHits"` | Input `SimTrackerHitCollection` name in event store |
| `OutputCollection` | `string` | `"SmearedTrackerHits"` | Output `TrackerHit3DCollection` name in event store |
| `IsBarrel` | `bool` | `true` | `true` = barrel smearing (z + r·φ); `false` = endcap smearing (R + r·φ) |
| `SigmaZ` | `float` | `0.1` | Longitudinal z resolution [mm]; barrel mode only |
| `SigmaPhi` | `float` | `0.05` | Azimuthal arc-length resolution [mm]; both modes |
| `SigmaR` | `float` | `0.1` | Radial resolution [mm]; endcap mode only |
| `RndSeed` | `int` | `42` | Seed for `std::mt19937` random engine |

### TestSimHitProducer

| Property | Type | Default | Description |
|----------|------|---------|-------------|
| `OutputCollection` | `string` | `"SimTrackerHits"` | Output `SimTrackerHitCollection` name |
| `NHits` | `int` | `50` | Number of hits produced per event |
| `DetRadius` | `float` | `100.0` | Outer cylinder/disc radius [mm] |
| `HalfLength` | `float` | `500.0` | Barrel half-length in z [mm] |
| `InnerRadius` | `float` | `30.0` | Endcap inner disc radius [mm] |
| `EndcapZ` | `float` | `600.0` | Fixed z position of endcap hits [mm] |
| `ProduceEndcap` | `bool` | `false` | `true` = endcap geometry; `false` = barrel geometry |
| `RndSeed` | `int` | `42` | Seed for `std::mt19937` random engine |

---

## Build

```bash
# Set up Key4HEP environment (adjust release tag as needed)
source /cvmfs/sw.hsf.org/key4hep/setup.sh

mkdir build && cd build
cmake ..
make -j$(nproc)
make install
```

The CMake target is `CustomSmearPlugins` (a Gaudi plugin module). It links
against `Gaudi::GaudiKernel`, `k4FWCore::k4FWCore`, `EDM4HEP::edm4hep`, and
`ROOT::Hist`.

---

## Run

```bash
k4run options/run_smear.py
```

This runs 100 events. The job produces:

- **`smear_output.root`** — ROOT file containing four histograms:
  `residual_z`, `residual_phi`, `residual_r`, `hit_multiplicity`.
- Standard Gaudi job summary on stdout.

To run in endcap mode, use:

```bash
k4run options/run_smear_endcap.py
```

Output is written to `smear_endcap_output.root`.

### Data flow

```
TestSimHitProducer
  --> "SimTrackerHits"  (SimTrackerHitCollection)
        --> TrackerHitSmear
              --> "SmearedTrackerHits"  (TrackerHit3DCollection)
              --> histograms --> smear_output.root  (via THistSvc)
```

---

## Validation

The algorithm was validated on 100 events × 50 hits in both barrel and
endcap modes. All residual RMS values agreed with the configured sigma
values to within 1 %, well inside the 20 % acceptance tolerance.

See [`phase4_validation/outputs/VALIDATION.md`](phase4_validation/outputs/VALIDATION.md)
for full numeric cross-checks and residual distribution plots.
