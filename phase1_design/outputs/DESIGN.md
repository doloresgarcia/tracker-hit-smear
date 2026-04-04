# Phase 1 Design: TrackerHit Smearing Algorithms

**Project:** custom_smear_v3
**Date:** 2026-04-04
**Status:** Phase 1 Complete

---

## 1. Overview

`TrackerHitSmear` is a `Gaudi::Algorithm` that reads a collection of simulated tracker hits (`edm4hep::SimTrackerHitCollection`), applies position smearing via independent Gaussian distributions (barrel or endcap geometry), and writes the result as an `edm4hep::TrackerHit3DCollection`. It books four diagnostic histograms via `ITHistSvc` and uses a persistent `std::mt19937` random engine.

`TestSimHitProducer` is a `k4FWCore::Producer` that synthesises a realistic `edm4hep::SimTrackerHitCollection` event-by-event, placing hits either on a barrel cylinder or on a disc endcap geometry. It is the upstream data source used to exercise `TrackerHitSmear` in the steering file.

---

## 2. Pattern Selection

### TrackerHitSmear — `Gaudi::Algorithm`

| Requirement | Why `Gaudi::Algorithm` |
|---|---|
| Persistent random engine (`std::mt19937`) across events | Functional algorithms are stateless; a persistent member is not possible without `mutable` + `Gaudi::Algorithm` |
| `ITHistSvc` histogram booking in `initialize()`, filling in `execute()` | `ITHistSvc` is a service acquired in `initialize()`; functional algorithms do not have `initialize()`/`finalize()` lifecycle hooks |
| Configurable input/output collection names via `Gaudi::Property<std::string>` that drive `DataHandle` re-initialisation | `DataHandle` names must be re-bound in `initialize()` after property resolution |

The chosen base class is `Gaudi::Algorithm` (header `"Gaudi/Algorithm.h"`), **not** the deprecated `GaudiAlgorithm`.

### TestSimHitProducer — `k4FWCore::Producer`

| Requirement | Why `k4FWCore::Producer` |
|---|---|
| Produces one output collection, no input collections | `Producer<Collection()>` is the idiomatic k4FWCore pattern for pure generators |
| No histogram booking needed | Functional Producer is sufficient; no lifecycle hooks required beyond construction |
| Persistent `std::mt19937` needed for reproducible generation | Declared `mutable` — acceptable in functional k4FWCore patterns |

Base class template: `k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>`.

---

## 3. File Layout

```
custom_smear_v3/
├── CMakeLists.txt
├── src/
│   └── components/
│       ├── TrackerHitSmear.h
│       ├── TrackerHitSmear.cpp
│       ├── TestSimHitProducer.h
│       └── TestSimHitProducer.cpp
└── options/
    └── run_smear.py
```

All headers are placed alongside their translation units under `src/components/` for simplicity (no public install of headers is required for a plugin-only module).

---

## 4. Data Products Table

| Collection Name | EDM4hep Type | Direction | Algorithm |
|---|---|---|---|
| `SimTrackerHits` | `edm4hep::SimTrackerHitCollection` | Output | `TestSimHitProducer` |
| `SimTrackerHits` | `edm4hep::SimTrackerHitCollection` | Input | `TrackerHitSmear` |
| `SmearedTrackerHits` | `edm4hep::TrackerHit3DCollection` | Output | `TrackerHitSmear` |

The collection names shown above are the defaults; both are overridable via properties.

---

## 5. Property Tables

### 5.1 TrackerHitSmear Properties

| Property Name | C++ Type | Default | Description |
|---|---|---|---|
| `InputCollection` | `Gaudi::Property<std::string>` | `"SimTrackerHits"` | Name of the input `SimTrackerHitCollection` in the event store |
| `OutputCollection` | `Gaudi::Property<std::string>` | `"SmearedTrackerHits"` | Name of the output `TrackerHit3DCollection` in the event store |
| `IsBarrel` | `Gaudi::Property<bool>` | `true` | Selects smearing model: `true` = barrel (smear z + r*phi), `false` = endcap (smear R + r*phi) |
| `SigmaZ` | `Gaudi::Property<float>` | `0.1` | Longitudinal (z) resolution in mm; applied in barrel mode only |
| `SigmaPhi` | `Gaudi::Property<float>` | `0.05` | Azimuthal arc-length resolution in mm; applied in both modes |
| `SigmaR` | `Gaudi::Property<float>` | `0.1` | Radial resolution in mm; applied in endcap mode only |
| `RndSeed` | `Gaudi::Property<int>` | `42` | Seed for the `std::mt19937` random engine |

### 5.2 TestSimHitProducer Properties

| Property Name | C++ Type | Default | Description |
|---|---|---|---|
| `OutputCollection` | `Gaudi::Property<std::string>` | `"SimTrackerHits"` | Name of the output `SimTrackerHitCollection` |
| `NHits` | `Gaudi::Property<int>` | `50` | Number of hits produced per event |
| `DetRadius` | `Gaudi::Property<float>` | `100.0` | Cylinder radius (barrel) or outer disc radius (endcap) in mm |
| `HalfLength` | `Gaudi::Property<float>` | `500.0` | Half-length of the barrel in z in mm (barrel mode only) |
| `InnerRadius` | `Gaudi::Property<float>` | `30.0` | Inner disc radius in mm (endcap mode only) |
| `EndcapZ` | `Gaudi::Property<float>` | `600.0` | Fixed z position of endcap hits in mm (endcap mode only) |
| `ProduceEndcap` | `Gaudi::Property<bool>` | `false` | If `true`, generates endcap-geometry hits; if `false`, generates barrel hits |
| `RndSeed` | `Gaudi::Property<int>` | `42` | Seed for the `std::mt19937` random engine |

---

## 6. Field Mapping Table

SimTrackerHit field (accessor) → TrackerHit3D field (setter)

| SimTrackerHit | TrackerHit3D | Notes |
|---|---|---|
| `getCellID()` → `uint64_t` | `setCellID(uint64_t)` | Direct copy |
| `getEDep()` → `float` | `setEDep(float)` | Direct copy |
| `getTime()` → `float` | `setTime(float)` | Direct copy |
| `getQuality()` → `int32_t` | `setQuality(0)` | SimTrackerHit does carry a `quality` field in EDM4hep ≥0.10; however, the smearing algorithm deliberately resets it to 0 in the output TrackerHit3D because the smeared hit represents a reconstructed measurement, not a simulation truth flag |
| `getPosition()` → `edm4hep::Vector3d` | `setPosition(edm4hep::Vector3d)` | **Smeared** position — see Section 7 |
| — (no equivalent) | `setType(0)` | No type information available; set to zero |
| — (no equivalent) | `setEDepError(0.0f)` | Not available; set to zero |
| — (no equivalent) | `setCovMatrix(...)` | Filled with smearing sigmas on diagonal (see note below) |
| `getMomentum()` | **not copied** | TrackerHit3D has no momentum field |
| `getPathLength()` | **not copied** | TrackerHit3D has no path-length field |
| MCParticle link | **not copied** | TrackerHit3D is a reconstructed type with no MC link |

**CovMatrix note:** `setCovMatrix` accepts `std::array<float,6>` representing the upper-triangle of a 3x3 symmetric matrix in order (xx, xy, xz, yy, yz, zz). Set all elements to zero for simplicity unless a future review requests propagation of the smearing sigmas.

---

## 7. Smearing Logic

### 7.1 Shared quantities (computed for every hit regardless of mode)

```
x_truth, y_truth, z_truth  ← hit.getPosition()
r      = sqrt(x_truth^2 + y_truth^2)   // transverse radius
phi    = atan2(y_truth, x_truth)        // azimuthal angle in [-pi, pi]
```

### 7.2 Barrel mode (IsBarrel = true)

```
// Draw smearing deltas
delta_z   ~ Normal(0, SigmaZ)       // longitudinal smear
delta_rphi ~ Normal(0, SigmaPhi)    // arc-length smear → becomes delta_phi = delta_rphi / r

// Smeared coordinates
phi_smeared = phi + delta_rphi / r
z_smeared   = z_truth + delta_z
x_smeared   = r * cos(phi_smeared)
y_smeared   = r * sin(phi_smeared)
// r is unchanged (barrel constraint)

// Residuals for histograms
fill "residual_z"   with (z_smeared - z_truth)   = delta_z
fill "residual_phi" with (r * (phi_smeared - phi)) = delta_rphi
fill "residual_r"   with 0.0   // barrel: no radial smear
```

### 7.3 Endcap mode (IsBarrel = false)

```
// Draw smearing deltas
delta_R    ~ Normal(0, SigmaR)      // radial smear
delta_rphi ~ Normal(0, SigmaPhi)   // arc-length smear → delta_phi = delta_rphi / r

// Smeared coordinates
r_smeared   = r + delta_R
phi_smeared = phi + delta_rphi / r
x_smeared   = r_smeared * cos(phi_smeared)
y_smeared   = r_smeared * sin(phi_smeared)
z_smeared   = z_truth                           // z unchanged (endcap constraint)

// Residuals for histograms
fill "residual_z"   with 0.0    // endcap: no z smear
fill "residual_phi" with (r * (phi_smeared - phi)) = delta_rphi
fill "residual_r"   with (r_smeared - r) = delta_R
```

### 7.4 Edge case: r = 0

If `r < 1e-9 mm` (hit exactly on beam axis), set `phi = 0`, skip the `delta_rphi / r` division, and apply no azimuthal smear (this situation should not occur with realistic detector geometries but must be guarded against to avoid NaN/Inf).

### 7.5 Hit multiplicity

```
fill "hit_multiplicity" with number_of_hits_in_event
```
Filled once per event after the loop, always (barrel and endcap).

### 7.6 Debug logging

```
debug() << "TrackerHitSmear: processed " << nHits << " hits" << endmsg;
```

---

## 8. Histogram Specification

| Histogram Name | Registration Path | Bins | Range | Fill Condition | Fill Value |
|---|---|---|---|---|---|
| `residual_z` | `/output/residual_z` | 100 | [-1.0, +1.0] mm | Always (per hit) | `delta_z` (barrel) or `0.0` (endcap) |
| `residual_phi` | `/output/residual_phi` | 100 | [-1.0, +1.0] mm | Always (per hit) | `delta_rphi` |
| `residual_r` | `/output/residual_r` | 100 | [-1.0, +1.0] mm | Always (per hit) | `delta_R` (endcap) or `0.0` (barrel) |
| `hit_multiplicity` | `/output/hit_multiplicity` | 200 | [0, 200] | Once per event | Number of hits in collection |

All four histograms are of type `TH1F`. They are booked in `initialize()` using `ITHistSvc::regHist()`. The raw `TH1F*` pointers are owned by the `THistSvc`; the algorithm stores non-owning `mutable TH1F*` members.

Booking calls (illustrative):
```
m_histSvc->regHist("/output/residual_z",        new TH1F("residual_z",   "z residual;#Deltaz [mm];Hits",         100, -1.0, 1.0))
m_histSvc->regHist("/output/residual_phi",       new TH1F("residual_phi", "r#phi residual;#Deltar#phi [mm];Hits",100, -1.0, 1.0))
m_histSvc->regHist("/output/residual_r",         new TH1F("residual_r",   "R residual;#DeltaR [mm];Hits",        100, -1.0, 1.0))
m_histSvc->regHist("/output/hit_multiplicity",   new TH1F("hit_multiplicity","Hit multiplicity;N hits;Events",   200,  0.0, 200.0))
```

After `regHist()` succeeds, retrieve the pointer with `m_histSvc->getHist("/output/<name>", ptr)` to obtain the `TH1F*` for filling.

---

## 9. Steering File Outline

File: `options/run_smear.py`

### Structure

1. **Imports**
   - `from Gaudi.Configuration import ApplicationMgr, INFO`
   - `from Configurables import THistSvc, TestSimHitProducer, TrackerHitSmear`

2. **THistSvc configuration**
   - Create a `THistSvc()` instance.
   - Set `Output = ["output DATAFILE='smear_output.root' OPT='RECREATE'"]`.
   - The stream name `"output"` must match the `/output/` prefix used in histogram registration paths.

3. **Algorithm instances**
   - `producer = TestSimHitProducer("TestSimHitProducer")`
     - Uses all defaults (50 barrel hits, radius 100 mm, barrel geometry).
   - `smear = TrackerHitSmear("TrackerHitSmear")`
     - `smear.IsBarrel = True` (explicit, matches producer default geometry).
     - All other properties left at defaults.

4. **ApplicationMgr**
   - `TopAlg = [producer, smear]`
   - `EvtSel = "NONE"` (no input file; producer generates data)
   - `EvtMax = 100`
   - `ExtSvc = [histsvc]`
   - `OutputLevel = INFO`

### Data flow

```
TestSimHitProducer
  --> "SimTrackerHits" (SimTrackerHitCollection, event store)
        --> TrackerHitSmear
              --> "SmearedTrackerHits" (TrackerHit3DCollection, event store)
              --> histograms --> smear_output.root (via THistSvc)
```

---

## 10. CMake Target

**Module name:** `CustomSmearPlugins`

### CMakeLists.txt structure

```
cmake_minimum_required(VERSION 3.15)
project(CustomSmear VERSION 1.0)

find_package(Gaudi   REQUIRED)
find_package(k4FWCore REQUIRED)
find_package(EDM4HEP REQUIRED)
find_package(ROOT    REQUIRED COMPONENTS Hist)

file(GLOB _sources src/components/*.cpp)

gaudi_add_module(CustomSmearPlugins
  SOURCES ${_sources}
  LINK_LIBRARIES
    Gaudi::GaudiKernel
    k4FWCore::k4FWCore
    EDM4HEP::edm4hep
    ROOT::Hist
)

install(TARGETS CustomSmearPlugins
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY options
  DESTINATION ${CMAKE_INSTALL_DATADIR}/CustomSmear
)
```

### LINK_LIBRARIES rationale

| Target | Provides |
|---|---|
| `Gaudi::GaudiKernel` | `Gaudi::Algorithm`, `ITHistSvc`, `StatusCode`, `DataHandle`, properties |
| `k4FWCore::k4FWCore` | `k4FWCore::Producer`, event store integration |
| `EDM4HEP::edm4hep` | `edm4hep::SimTrackerHitCollection`, `edm4hep::TrackerHit3DCollection`, `edm4hep::Vector3d` |
| `ROOT::Hist` | `TH1F` |

No `find_package(podio)` is needed directly; `EDM4HEP::edm4hep` pulls in podio as a transitive dependency.

---

## 11. Services Required

| Service | Interface | Acquired by | Purpose |
|---|---|---|---|
| `THistSvc` | `ITHistSvc` | `TrackerHitSmear::initialize()` via `service<ITHistSvc>("THistSvc")` | Book and fill ROOT histograms |
| Event store (implicit) | — | Framework-managed | `DataHandle` read/write of EDM4hep collections |

No additional services (e.g., `IRndmGenSvc`) are needed because random number generation is handled by a self-seeded `std::mt19937` member variable rather than the Gaudi random number service.

---

## 12. Implementation Checklist for Phase 2

The following items must all be present in the generated code:

- [ ] `TrackerHitSmear.h`: class declaration with all properties, handles, `mutable` histogram pointers, `mutable std::mt19937 m_rng`, service pointer; `execute` declared as `StatusCode execute(const EventContext&) const override`
- [ ] `TrackerHitSmear.cpp`: `DECLARE_COMPONENT(TrackerHitSmear)`, `initialize()` re-binds DataHandles by constructing new `DataHandle<T>` instances (with the property string as key) and assigning them to the member variables, then seeds RNG with `m_rng.seed(m_rndSeed)`, acquires `ITHistSvc` via `service<ITHistSvc>("THistSvc")`, books 4 histograms; `execute(const EventContext&)` is `const`, reads collection, loops hits, applies smearing, fills histograms, writes output; `finalize()` calls `Gaudi::Algorithm::finalize()`
- [ ] `TestSimHitProducer.h`: class declaration inheriting `k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>`, all 8 properties, `mutable std::mt19937 m_rng`; `operator()` declared as `edm4hep::SimTrackerHitCollection operator()() const override`
- [ ] `TestSimHitProducer.cpp`: `DECLARE_COMPONENT(TestSimHitProducer)`, `operator()() const` returns by value a newly created `edm4hep::SimTrackerHitCollection`, generates hits according to barrel/endcap geometry, sets `EDep=0.001`, `time=0`, `momentum=(0,0,0)`, increments `cellID`
- [ ] `options/run_smear.py`: complete steering file as described in Section 9
- [ ] `CMakeLists.txt`: complete build as described in Section 10
- [ ] Guard against `r < 1e-9` before computing `delta_rphi / r`
- [ ] `setPosition` receives `edm4hep::Vector3d{x_smeared, y_smeared, z_smeared}` (double, not float)
- [ ] `execute()` declared `const` (modern Gaudi requirement); all mutable state via `mutable` members
- [ ] `std::normal_distribution<float>` used for Gaussian smears, **not** `std::uniform_real_distribution`
- [ ] Histogram fill for `residual_r` and `residual_z` fills `0.0f` in the mode where that dimension is not smeared (not skipped)
