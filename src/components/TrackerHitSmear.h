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
 * @brief Gaussian position smearing of simulated tracker hits.
 *
 * Reads an `edm4hep::SimTrackerHitCollection`, applies independent Gaussian
 * smearing in cylindrical coordinates, and writes the result as an
 * `edm4hep::TrackerHit3DCollection`.
 *
 * Two smearing models are available, selected by the `IsBarrel` property:
 *  - **Barrel** (`IsBarrel=true`): smears the longitudinal coordinate z
 *    (sigma = SigmaZ) and the azimuthal arc-length r·φ (sigma = SigmaPhi).
 *    The transverse radius r is left unchanged.
 *  - **Endcap** (`IsBarrel=false`): smears the transverse radius R
 *    (sigma = SigmaR) and r·φ (sigma = SigmaPhi).  The z coordinate is
 *    left unchanged.
 *
 * Four diagnostic `TH1F` histograms are booked via `ITHistSvc` in
 * `initialize()` and written to the output ROOT file at job end.
 *
 * **Pattern:** `Gaudi::Algorithm` is used (rather than a functional
 * `k4FWCore::Transformer`) because:
 *  1. A persistent `std::mt19937` random engine must survive across events.
 *  2. `ITHistSvc` booking requires `initialize()` / `finalize()` lifecycle
 *     hooks that are not available in functional algorithms.
 *
 * **Usage (steering file):**
 * @code{.py}
 *   from Configurables import TrackerHitSmear
 *   smear = TrackerHitSmear("TrackerHitSmear")
 *   smear.IsBarrel  = True
 *   smear.SigmaZ    = 0.1   # mm
 *   smear.SigmaPhi  = 0.05  # mm
 * @endcode
 */
class TrackerHitSmear : public Gaudi::Algorithm {
public:
  TrackerHitSmear(const std::string& name, ISvcLocator* svcLoc);

  StatusCode initialize() override;
  StatusCode execute(const EventContext&) const override;
  StatusCode finalize() override;

private:
  // --- Configurable properties ---

  /** @brief Name of the input `SimTrackerHitCollection` in the event store. */
  Gaudi::Property<std::string> m_inputColl {this, "InputCollection",  "SimTrackerHits",     "Name of the input SimTrackerHitCollection"};

  /** @brief Name of the output `TrackerHit3DCollection` written to the event store. */
  Gaudi::Property<std::string> m_outputColl{this, "OutputCollection", "SmearedTrackerHits", "Name of the output TrackerHitCollection"};

  /** @brief Selects the smearing geometry model.
   *
   *  `true`  = barrel: smear z (SigmaZ) and r·φ (SigmaPhi); r is fixed. @n
   *  `false` = endcap: smear R (SigmaR) and r·φ (SigmaPhi); z is fixed.
   */
  Gaudi::Property<bool>        m_isBarrel  {this, "IsBarrel",  true,   "Barrel (true) or endcap (false) smearing model"};

  /** @brief Longitudinal z resolution in mm.
   *
   *  Applied **only** in barrel mode (`IsBarrel=true`).  A
   *  `std::normal_distribution<float>` with this sigma is drawn once per hit.
   */
  Gaudi::Property<float>       m_sigmaZ    {this, "SigmaZ",    0.1f,   "Longitudinal z resolution [mm], barrel only"};

  /** @brief Azimuthal arc-length resolution r·φ in mm.
   *
   *  Applied in **both** barrel and endcap modes.  The drawn delta is
   *  converted to an angular displacement as δφ = δ(r·φ) / r before
   *  updating the hit coordinates.
   */
  Gaudi::Property<float>       m_sigmaPhi  {this, "SigmaPhi",  0.05f,  "Azimuthal arc-length resolution [mm]"};

  /** @brief Transverse radial resolution R in mm.
   *
   *  Applied **only** in endcap mode (`IsBarrel=false`).  A
   *  `std::normal_distribution<float>` with this sigma is drawn once per hit.
   */
  Gaudi::Property<float>       m_sigmaR    {this, "SigmaR",    0.1f,   "Radial resolution [mm], endcap only"};

  /** @brief Seed for the internal `std::mt19937` random engine.
   *
   *  The engine is seeded once in `initialize()`.  Using the same seed
   *  guarantees bit-for-bit reproducibility across runs.
   */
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
