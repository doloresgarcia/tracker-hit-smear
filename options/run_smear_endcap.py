"""
run_smear_endcap.py  —  Steering file for endcap mode validation (Phase 4).

Same as run_smear.py but with:
  - TestSimHitProducer.ProduceEndcap = True  (hits placed on endcap disk, r varies)
  - TrackerHitSmear.IsBarrel       = False  (smear in (r, phi) rather than (z, phi))

Output written to smear_endcap_output.root for comparison against barrel run.

Run with:
  k4run options/run_smear_endcap.py
"""

from Gaudi.Configuration import ApplicationMgr, INFO
from Configurables import THistSvc, TestSimHitProducer, TrackerHitSmear

# --- Histogram output service ---
histsvc = THistSvc()
histsvc.Output = ["output DATAFILE='smear_endcap_output.root' OPT='RECREATE'"]

# --- Upstream hit producer — endcap geometry ---
producer = TestSimHitProducer("TestSimHitProducer")
producer.ProduceEndcap = True

# --- Smearing algorithm — endcap mode ---
smear = TrackerHitSmear("TrackerHitSmear")
smear.IsBarrel = False

# --- Application manager ---
ApplicationMgr(
    TopAlg   = [producer, smear],
    EvtSel   = "NONE",
    EvtMax   = 100,
    ExtSvc   = [histsvc],
    OutputLevel = INFO,
)
