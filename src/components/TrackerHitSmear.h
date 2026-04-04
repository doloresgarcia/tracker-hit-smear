#ifndef TRACKERHITSMEAR_H
#define TRACKERHITSMEAR_H

#include "Gaudi/Algorithm.h"
#include "GaudiKernel/ITHistSvc.h"
#include "k4FWCore/DataHandle.h"
#include "edm4hep/SimTrackerHitCollection.h"
#include "edm4hep/TrackerHit3DCollection.h"
#include <TH1F.h>
#include <random>
#include <string>

/**
 * TrackerHitSmear
 *
 * Reads an edm4hep::SimTrackerHitCollection, applies Gaussian position smearing
 * in cylindrical coordinates (barrel or endcap geometry), and writes the result
 * as an edm4hep::TrackerHit3DCollection.  Four diagnostic histograms are booked
 * via ITHistSvc and saved to a ROOT file at job end.
 */
class TrackerHitSmear : public Gaudi::Algorithm {
public:
  TrackerHitSmear(const std::string& name, ISvcLocator* svcLoc);

  StatusCode initialize() override;
  StatusCode execute(const EventContext&) const override;
  StatusCode finalize() override;

private:
  // --- Configurable properties ---
  Gaudi::Property<std::string> m_inputColl {this, "InputCollection",  "SimTrackerHits",     "Name of the input SimTrackerHitCollection"};
  Gaudi::Property<std::string> m_outputColl{this, "OutputCollection", "SmearedTrackerHits", "Name of the output TrackerHitCollection"};
  Gaudi::Property<bool>        m_isBarrel  {this, "IsBarrel",  true,   "Barrel (true) or endcap (false) smearing model"};
  Gaudi::Property<float>       m_sigmaZ    {this, "SigmaZ",    0.1f,   "Longitudinal z resolution [mm], barrel only"};
  Gaudi::Property<float>       m_sigmaPhi  {this, "SigmaPhi",  0.05f,  "Azimuthal arc-length resolution [mm]"};
  Gaudi::Property<float>       m_sigmaR    {this, "SigmaR",    0.1f,   "Radial resolution [mm], endcap only"};
  Gaudi::Property<int>         m_rndSeed   {this, "RndSeed",   42,     "Seed for std::mt19937 random engine"};

  // --- Data handles (rebound in initialize to property-specified names) ---
  mutable k4FWCore::DataHandle<edm4hep::SimTrackerHitCollection> m_inputHandle {"SimTrackerHits",    Gaudi::DataHandle::Reader, this};
  mutable k4FWCore::DataHandle<edm4hep::TrackerHit3DCollection>  m_outputHandle{"SmearedTrackerHits",Gaudi::DataHandle::Writer, this};

  // --- Histogram service and histograms ---
  mutable SmartIF<ITHistSvc> m_histSvc;
  mutable TH1F* m_hResZ   = nullptr;  ///< z residual [mm]
  mutable TH1F* m_hResPhi = nullptr;  ///< r*phi residual [mm]
  mutable TH1F* m_hResR   = nullptr;  ///< R residual [mm]
  mutable TH1F* m_hMult   = nullptr;  ///< Hit multiplicity per event

  // --- Random engine ---
  mutable std::mt19937 m_rng;
};

#endif // TRACKERHITSMEAR_H
