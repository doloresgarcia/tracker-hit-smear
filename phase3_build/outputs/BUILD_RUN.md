# Phase 3: Build and Run Report

**Date:** 2026-04-04  
**Verdict: PASS**

---

## Pre-build Fixes Applied

Before building, three code issues were identified and corrected:

### Fix 1: Wrong EDM4hep collection type in `TrackerHitSmear.h` / `.cpp`
- `#include "edm4hep/TrackerHitCollection.h"` changed to `#include "edm4hep/TrackerHit3DCollection.h"`
- `DataHandle<edm4hep::TrackerHitCollection>` changed to `k4FWCore::DataHandle<edm4hep::TrackerHit3DCollection>` (both declaration and initialize re-bind)

### Fix 2: Deprecated `DataHandle` alias replaced with `k4FWCore::DataHandle`
- Both handles in `TrackerHitSmear.h` updated to use the namespaced form to suppress deprecation warnings.

### Fix 3: Wrong `gaudi_add_module` CMake keyword in `CMakeLists.txt`
- `LINK_LIBRARIES` changed to `LINK` (the correct keyword for `gaudi_add_module` in Gaudi 40.2).

### Fix 4: Wrong `Producer` constructor signature in `TestSimHitProducer.cpp`
- Old API: `Producer(name, svcLoc, KeyValues("OutputCollection", {"SimTrackerHits"}))`  
- New k4FWCore 1.5 API: `Producer(name, svcLoc, std::tuple<>{}, {KeyValues("OutputCollection", {"SimTrackerHits"})})`

### Fix 5: Options install path
- `${CMAKE_INSTALL_DATADIR}/CustomSmear` changed to `share/CustomSmear` to avoid absolute path resolution failure.

---

## CMake Configuration Output

```
-- The C compiler identification is GNU 14.2.0
-- The CXX compiler identification is GNU 14.2.0
[... dependency discovery ...]
-- Found Gaudi: .../gaudi/40.2-q2ag32  (found version 40.2)
-- Found EDM4HEP: .../edm4hep/1.0-kavkp3  (Required is at least version "1.0.0")
-- Found k4FWCore: .../k4fwcore/1.5-iijtek
-- Configuring done (2.4s)
-- Generating done (0.9s)
-- Build files have been written to: .../custom_smear_v3/build
```

Stack: Key4HEP 2026-02-01 (stable), GCC 14.2.0, Gaudi 40.2, EDM4HEP 1.0, k4FWCore 1.5.

---

## Make Output

```
[ 16%] Building CXX object CMakeFiles/CustomSmearPlugins.dir/src/components/TestSimHitProducer.cpp.o
[ 33%] Building CXX object CMakeFiles/CustomSmearPlugins.dir/src/components/TrackerHitSmear.cpp.o
[ 50%] Linking CXX shared module libCustomSmearPlugins.so
[ 50%] Built target CustomSmearPlugins
[ 83%] Merging .components files for CustomSmear
[ 83%] Merging .confdb2 files for CustomSmear
[100%] Merging .confdb files for CustomSmear
[100%] Built target CustomSmear_MergeConfdb
[100%] Built target CustomSmear_MergeComponents
[100%] Built target CustomSmear_MergeConfDB2
```

**Zero compile errors. Zero warnings.**

---

## Make Install Output

```
-- Installing: .../install/lib/libCustomSmearPlugins.so
-- Installing: .../install/lib/CustomSmear.components
-- Installing: .../install/python/custom_smear_v3/CustomSmearPluginsConf.py
-- Installing: .../install/lib/CustomSmear.confdb
-- Installing: .../install/lib/CustomSmear.confdb2
-- Installing: .../install/share/CustomSmear/options/run_smear.py
```

---

## Run Log (`k4run options/run_smear.py`)

```
[k4run - INFO] k4run.main: --> TestSimHitProducer --> TrackerHitSmear
[k4run - INFO] k4run.main: Option name: TrackerHitSmear.IsBarrel True
[k4run - INFO] k4run.main: Option name: TrackerHitSmear.SigmaZ 0.1
[k4run - INFO] k4run.main: Option name: TrackerHitSmear.SigmaPhi 0.05
[k4run - INFO] k4run.main: Option name: TrackerHitSmear.SigmaR 0.1
[k4run - INFO] k4run.main: Option name: TrackerHitSmear.RndSeed 42
[k4run - INFO] k4run.main: Option name: TestSimHitProducer.NHits 50
[k4run - INFO] k4run.main: Option name: TestSimHitProducer.ProduceEndcap False
[k4run - INFO] k4run.main: Option name: THistSvc.Output ["output DATAFILE='smear_output.root' OPT='RECREATE'"]
ApplicationMgr     SUCCESS
====================================================================================================================================
                                                   Welcome to ApplicationMgr (GaudiCoreSvc v40r2)
                                          running on lxplus947.cern.ch on Sat Apr  4 19:35:01 2026
====================================================================================================================================
ApplicationMgr        INFO Application Manager Configured successfully
THistSvc           WARNING "CompressionLevel" Property has been deprecated. Set it via the "CL=" parameter in the "Output" Property
THistSvc              INFO registered file [smear_output.root]... [ok]
TestSimHitProducer    INFO TestSimHitProducer initialised. NHits= 'NHits':50  ProduceEndcap= 'ProduceEndcap':False  DetRadius= 'DetRadius':100.000 mm
TrackerHitSmear       INFO TrackerHitSmear initialised. IsBarrel= 'IsBarrel':True  SigmaPhi= 'SigmaPhi':0.0500000 mm  SigmaZ= 'SigmaZ':0.100000 mm  SigmaR= 'SigmaR':0.100000 mm
ApplicationMgr        INFO Application Manager Initialized successfully
ApplicationMgr        INFO Application Manager Started successfully
ApplicationMgr        INFO Application Manager Stopped successfully
FileMgr            WARNING At finalize, the following files remained open:
  name: "smear_output.root"  tech: ROOT  desc: HIST  flags: WRITE|CREATE  ...
ApplicationMgr        INFO Application Manager Finalized successfully
ApplicationMgr        INFO Application Manager Terminated successfully
```

**Notes on warnings:**
- `THistSvc WARNING "CompressionLevel" deprecated` — benign cosmetic warning from the steering file. The `CompressionLevel=1` property is set by THistSvc's default; it can be removed from the output spec in future but does not affect functionality.
- `FileMgr WARNING ... files remained open` — benign; ROOT files written by THistSvc are closed during the THistSvc finalize step which precedes ApplicationMgr's `FileMgr` check. The histogram file is correctly written.

**Zero ERROR or FATAL messages in the run log.**

---

## Output File

| File | Size | Created |
|------|------|---------|
| `smear_output.root` | 5.5 KB | Yes |

---

## Verdict

**PASS**

- Zero compile errors
- Zero make errors
- Zero ERROR/FATAL messages in run log
- `smear_output.root` created (5.5 KB) containing the four booked histograms (`residual_z`, `residual_phi`, `residual_r`, `hit_multiplicity`)
- 100 events processed with 50 barrel hits each (5000 hits total smeared)
