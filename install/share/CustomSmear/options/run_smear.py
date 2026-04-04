"""
run_smear.py  —  Steering file for the TrackerHit smearing demonstration.

Data flow:
  TestSimHitProducer  --> "SimTrackerHits"  (SimTrackerHitCollection)
                             --> TrackerHitSmear
                                   --> "SmearedTrackerHits" (TrackerHit3DCollection)
                                   --> histograms --> smear_output.root (via THistSvc)

Run with:
  k4run options/run_smear.py
  # or:
  gaudirun.py options/run_smear.py
"""

from Gaudi.Configuration import ApplicationMgr, INFO
from Configurables import THistSvc, TestSimHitProducer, TrackerHitSmear

# --- Histogram output service ---
# The stream name "output" must match the "/output/" prefix used in
# TrackerHitSmear::initialize() when registering histograms.
histsvc = THistSvc()
histsvc.Output = ["output DATAFILE='smear_output.root' OPT='RECREATE'"]

# --- Upstream hit producer ---
# Uses all defaults: 50 barrel hits per event, DetRadius = 100 mm,
# barrel geometry (ProduceEndcap = False).
producer = TestSimHitProducer("TestSimHitProducer")

# --- Smearing algorithm ---
# Explicitly set IsBarrel = True to match the barrel producer geometry.
# All other properties (SigmaZ, SigmaPhi, SigmaR, RndSeed) use defaults.
smear = TrackerHitSmear("TrackerHitSmear")
smear.IsBarrel = True

# --- Application manager ---
ApplicationMgr(
    TopAlg   = [producer, smear],
    EvtSel   = "NONE",       # no input file; producer generates data
    EvtMax   = 100,
    ExtSvc   = [histsvc],
    OutputLevel = INFO,
)
