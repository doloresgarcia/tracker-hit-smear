Create a Gaudi algorithm that smears the position of simulated tracker hits. The algorithm should:

- Read a collection of edm4hep::SimTrackerHitCollection (input collection name configurable via property, default: "SimTrackerHits")
- Write the smeared hits as a new edm4hep::TrackerHit3DCollection (output collection name configurable, default: "SmearedTrackerHits")
- Accept a boolean property IsBarrel (Gaudi::Property<bool>, default true) that selects the smearing model:
  - Barrel (IsBarrel=true): smear in z (along beam axis) by SigmaZ and in r*phi (azimuthal arc length) by SigmaPhi
  - Endcap (IsBarrel=false): smear in R (radial distance from beam axis) by SigmaR and in r*phi by SigmaPhi
- Smearing resolutions are Gaudi::Property<float> in mm:
  - SigmaZ   (default 0.1 mm) -- barrel longitudinal resolution
  - SigmaPhi (default 0.05 mm) -- azimuthal resolution (both barrel and endcap, applied as arc-length smear)
  - SigmaR   (default 0.1 mm) -- endcap radial resolution
- Apply independent Gaussian smears using a random engine seeded from a Gaudi::Property<int> RndSeed (default 42)
- Use Gaudi::Algorithm pattern (not functional) since it needs a persistent random engine and ITHistSvc histograms
- Book four TH1F histograms via ITHistSvc:
  - "residual_z": z residual (smeared - truth), 100 bins, +/-1 mm (barrel only, filled with 0 in endcap mode)
  - "residual_phi": r*phi residual, 100 bins, +/-1 mm
  - "residual_r": R residual, 100 bins, +/-1 mm (endcap only, filled with 0 in barrel mode)
  - "hit_multiplicity": number of hits per event, 200 bins, 0-200
- For each smeared hit, populate the TrackerHit3D fields from the corresponding SimTrackerHit: copy cellID, EDep (as eDep), time, and quality; only the position is smeared. Fields that have no equivalent in TrackerHit3D (momentum, MCParticle link) are not copied.
- Log at debug() level the number of hits processed per event

Also create a companion algorithm TestSimHitProducer that:

- Inherits from k4FWCore::Producer
- Generates a synthetic edm4hep::SimTrackerHitCollection (output: "SimTrackerHits")
- Produces NHits hits per event (Gaudi::Property<int>, default 50) placed on a cylinder of radius DetRadius mm (Gaudi::Property<float>, default 100.0 mm)
- For barrel hits: phi drawn uniformly in [0, 2*pi), z drawn uniformly in [-HalfLength, +HalfLength] (Gaudi::Property<float> HalfLength, default 500.0 mm); x = R*cos(phi), y = R*sin(phi)
- For endcap hits: phi drawn uniformly in [0, 2*pi), R drawn uniformly in [InnerRadius, DetRadius] (Gaudi::Property<float> InnerRadius, default 30.0 mm); z fixed at EndcapZ mm (Gaudi::Property<float>, default 600.0 mm); x = R*cos(phi), y = R*sin(phi), z = EndcapZ
- A boolean ProduceEndcap (Gaudi::Property<bool>, default false) switches between the two layouts
- Sets EDep = 0.001 MeV, time = 0, momentum = (0,0,0), cellID incremented per hit; leaves MCParticle link unset
- This producer exists solely to provide test input so the full pipeline can be built and validated without external data files

The steering file should run both algorithms together: TestSimHitProducer feeds SimTrackerHits and TrackerHitSmear reads from them. Run 100 events. Write histogram output to "smear_output.root". The steering file should configure the algorithms for barrel mode by default (IsBarrel=true, ProduceEndcap=false).# Algorithm Prompt

<!-- Paste the user's algorithm description here before running claude -->
