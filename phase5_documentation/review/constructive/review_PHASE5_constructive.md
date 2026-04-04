# Phase 5 Constructive Review

**Reviewer role:** Constructive (B-level clarity and completeness)
**Date:** 2026-04-04
**Files reviewed:**
- `README.md`
- `phase5_documentation/outputs/REPORT.md`

**Overall verdict: B items present — fix before PASS**

---

## Summary

Both documents are technically accurate and well-structured. The README
covers build, run, properties, and data flow correctly. The REPORT
accurately describes the algorithm design, implementation choices, and
validation results. However, several B-level gaps make it harder for a
physicist unfamiliar with the codebase to use and understand the package
independently. The most significant gap is that REPORT.md contains no
embedded figures and no Usage section, both of which are required by the
Phase 5 specification.

---

## Findings

### B1 — REPORT.md: No embedded figures (REPORT.md, Section 4)

**Classification:** B

**Location:** `phase5_documentation/outputs/REPORT.md`, Section 4
(Validation Results)

**Issue:** Section 4 reports numeric results for all four histograms in
tables, but does not embed any of the four validation figures. The Phase 5
specification (`phase5_documentation/CLAUDE.md`) explicitly requires that
every figure from Phase 4 be included in the report with an explanatory
paragraph. The four PNG files exist at
`phase4_validation/outputs/figures/` and are referenced in VALIDATION.md
but are absent from REPORT.md.

**Impact:** A physicist reading the report PDF cannot see the residual
distributions. Numeric tables alone do not convey the Gaussian shape of the
distributions or identify unexpected structure (e.g. tails, bimodality).

**Suggested fix:** Add a "Figures" subsection (or subsections 4.3 and 4.4)
within Section 4. For each of the four histograms, embed the figure using
a Markdown image link relative to the report location, and write 2-4
sentences explaining: (a) what the figure shows, (b) the expected shape,
(c) whether the algorithm passes.

Example:
```markdown
### 4.3 Residual Distributions (Barrel Mode)

![z residual](../../phase4_validation/outputs/figures/residual_z.png)

Figure 1 shows the z-coordinate residual distribution for 5 000 barrel
hits (100 events x 50 hits). The distribution is a Gaussian centred at
zero with a measured RMS of 0.101 mm, consistent with the configured
SigmaZ = 0.1 mm to within 0.6 %. No tails or asymmetry are visible,
confirming that the smearing is unbiased.
```

Repeat for `residual_phi.png`, `residual_r.png`, and `hit_multiplicity.png`.

---

### B2 — REPORT.md: No Usage / Build / Run section

**Classification:** B

**Location:** `phase5_documentation/outputs/REPORT.md` — missing section

**Issue:** The Phase 5 specification requires a "Usage" section containing
build instructions, the run command, and a configuration table of all
properties. REPORT.md ends at Section 5 (Known Limitations) with no
build or run instructions. A physicist reading only the report PDF cannot
run the algorithm without also consulting the README.

**Impact:** The report is not self-contained as a standalone document.

**Suggested fix:** Add a Section 6 "Usage" with three subsections:

```markdown
## 6. Usage

### 6.1 Build

```bash
source /cvmfs/sw.hsf.org/key4hep/setup.sh
mkdir build && cd build
cmake ..
make -j$(nproc)
make install
```

### 6.2 Run

```bash
# Barrel mode (default)
k4run options/run_smear.py

# Endcap mode
k4run options/run_smear_endcap.py
```

### 6.3 Configuration

| Property | Algorithm | Default | When to change |
|----------|-----------|---------|----------------|
| `IsBarrel` | TrackerHitSmear | `true` | Set `false` for endcap sub-detectors |
| `SigmaZ` | TrackerHitSmear | `0.1 mm` | Tune to detector z resolution |
| `SigmaPhi` | TrackerHitSmear | `0.05 mm` | Tune to detector azimuthal resolution |
| `SigmaR` | TrackerHitSmear | `0.1 mm` | Tune to detector radial resolution (endcap only) |
| `RndSeed` | TrackerHitSmear | `42` | Change for independent statistical samples |
| `NHits` | TestSimHitProducer | `50` | Adjust hit density for test studies |
| `ProduceEndcap` | TestSimHitProducer | `false` | Must match `IsBarrel` in TrackerHitSmear |
```

---

### B3 — README.md: No example output figures referenced

**Classification:** B

**Location:** `README.md`, "Validation" section

**Issue:** The Validation section summarises numeric results but does not
embed or link any of the four figures from
`phase4_validation/outputs/figures/`. The Phase 5 specification explicitly
states the README must "reference at least one figure from Phase 4."
Currently the section contains only a text summary and a link to
`VALIDATION.md`, giving users no visual indication of what correct output
looks like.

**Suggested fix:** Embed at least one representative figure in the
Validation section, for example the z residual plot, with a brief caption:

```markdown
![z residual](phase4_validation/outputs/figures/residual_z.png)

*Figure: z-coordinate residual for 5 000 barrel hits. The Gaussian shape
centred at zero with RMS ≈ 0.1 mm confirms correct smearing behaviour.*
```

---

### B4 — README.md: Build section does not mention the cmake -G Ninja option or install prefix

**Classification:** B

**Location:** `README.md`, "Build" section

**Issue:** The build instructions use `make` but the CMakeLists.txt
produced in Phase 2 supports Ninja, which is the standard build system in
Key4HEP environments and is appreciably faster. New users following the
README will not know Ninja is available. Additionally, `make install` is
listed but there is no note about what directory the plugin is installed
into (e.g. `CMAKE_INSTALL_PREFIX`) or that the installed path must be on
`LD_LIBRARY_PATH` / `GAUDIPATH` for `k4run` to find it. Without this note,
a user who skips the install step or uses a custom prefix will see a
plugin-not-found error at runtime.

**Suggested fix:** Extend the Build section:

```markdown
```bash
source /cvmfs/sw.hsf.org/key4hep/setup.sh

mkdir build && cd build

# Recommended: use Ninja (faster, available in Key4HEP environment)
cmake -G Ninja ..
ninja install

# Alternative: GNU make
cmake ..
make -j$(nproc)
make install
```

`make install` / `ninja install` copies the plugin library to
`CMAKE_INSTALL_PREFIX/lib/` (default: `build/` local install). For
`k4run` to find the plugin, ensure this directory is on `LD_LIBRARY_PATH`
or set `CMAKE_INSTALL_PREFIX` to a Key4HEP-managed location.
```

---

### B5 — REPORT.md: Section 2.3 smearing formulae lack units declaration

**Classification:** B

**Location:** `phase5_documentation/outputs/REPORT.md`, Section 2.3

**Issue:** The smearing formulae in Section 2.3 use symbols σ_z, σ_φ,
σ_R without stating their units. A reader coming directly to the report
without reading the properties table would not know whether these are
expressed in mm, cm, or detector-specific units. The properties table in
Section 6 (once added per B2) will provide this, but the formulae section
itself should be self-consistent.

**Suggested fix:** Add a one-sentence note immediately after the barrel/endcap
formula blocks:

```
All sigma values (σ_z, σ_φ, σ_R) are in millimetres, matching the unit
convention of edm4hep position coordinates.
```

---

### B6 — README.md: "Run" section does not state the working directory requirement

**Classification:** B

**Location:** `README.md`, "Run" section

**Issue:** The run command `k4run options/run_smear.py` will fail if
invoked from a directory other than the package root, because the options
file path is relative. The README does not tell the user that the command
must be run from the package root (or with an absolute path). This is a
common stumbling point for new users.

**Suggested fix:** Add a note before the run command:

```markdown
Run from the package root directory (the directory containing `options/`):

```bash
k4run options/run_smear.py
```
```

---

### B7 — REPORT.md: Section 3.3 DataHandle re-binding explanation omits the consequence for collection-name changes at runtime

**Classification:** B

**Location:** `phase5_documentation/outputs/REPORT.md`, Section 3.3

**Issue:** Section 3.3 states that DataHandle re-binding happens in
`initialize()` and is incompatible with `HiveWhiteBoard`, but does not
explain *when* a user would need to change collection names. A physicist
reading this section may not understand whether they need to act on this
limitation (e.g. when running alongside other algorithms that produce a
differently named `SimTrackerHitCollection`).

**Suggested fix:** Add one sentence explaining the user-facing consequence:

```
If `InputCollection` or `OutputCollection` are overridden in the steering
file, the algorithm correctly picks up the new names; however, the job
must use the sequential `EventLoopMgr` (the default) rather than
`HiveSlimEventLoopMgr`.
```

---

## Items not raised (C-level, noted for completeness)

- REPORT.md Section 3.1: the sentence "Using the Gaudi random number
  service (`IRndmGenSvc`) was considered but rejected" could be shortened
  for concision. (C)
- README "Purpose" section uses the term "azimuthal arc-length r·φ" without
  defining it; acceptable for the target audience but a one-phrase gloss
  would help. (C)
- REPORT.md Section 5 uses the word "future revision" twice; slight
  repetition. (C)

---

## Required fixes before PASS

| ID | File | Action |
|----|------|--------|
| B1 | REPORT.md | Embed all four Phase 4 figures with explanatory paragraphs |
| B2 | REPORT.md | Add Section 6 "Usage" with build, run, and configuration table |
| B3 | README.md | Embed at least one Phase 4 figure in the Validation section |
| B4 | README.md | Add Ninja build option and note on install path / LD_LIBRARY_PATH |
| B5 | REPORT.md | State mm units for sigma symbols in Section 2.3 formulae |
| B6 | README.md | Add note that `k4run` must be invoked from the package root |
| B7 | REPORT.md | Clarify user-facing consequence of DataHandle re-binding limitation |
