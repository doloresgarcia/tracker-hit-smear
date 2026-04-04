#include "TrackerHitSmear.h"

#include "GaudiKernel/StatusCode.h"
#include "edm4hep/Vector3d.h"

#include <array>
#include <cmath>

DECLARE_COMPONENT(TrackerHitSmear)

// ---------------------------------------------------------------------------
TrackerHitSmear::TrackerHitSmear(const std::string& name, ISvcLocator* svcLoc)
    : Gaudi::Algorithm(name, svcLoc) {}

// ---------------------------------------------------------------------------
StatusCode TrackerHitSmear::initialize() {
  StatusCode sc = Gaudi::Algorithm::initialize();
  if (sc.isFailure()) return sc;

  // Re-bind handles to resolved property values.
  // Note: works correctly in sequential (k4run) mode.
  // For multi-threaded use, initialise handles in the constructor instead.
  m_inputHandle  = k4FWCore::DataHandle<edm4hep::SimTrackerHitCollection>(m_inputColl.value(),  Gaudi::DataHandle::Reader, this);
  m_outputHandle = k4FWCore::DataHandle<edm4hep::TrackerHit3DCollection>   (m_outputColl.value(), Gaudi::DataHandle::Writer, this);

  // Seed the random engine.
  m_rng.seed(static_cast<unsigned>(m_rndSeed.value()));

  // Acquire histogram service.
  m_histSvc = service<ITHistSvc>("THistSvc");
  if (!m_histSvc) {
    error() << "Cannot retrieve THistSvc" << endmsg;
    return StatusCode::FAILURE;
  }

  // Book histograms (ownership transferred to THistSvc).
  m_hResZ   = new TH1F("residual_z",      "z residual;#Deltaz [mm];Hits",         100, -1.0, 1.0);
  m_hResPhi = new TH1F("residual_phi",    "r#phi residual;#Deltar#phi [mm];Hits", 100, -1.0, 1.0);
  m_hResR   = new TH1F("residual_r",      "R residual;#DeltaR [mm];Hits",         100, -1.0, 1.0);
  m_hMult   = new TH1F("hit_multiplicity","Hit multiplicity;N hits;Events",        200,  0.0, 200.0);

  if (m_histSvc->regHist("/output/residual_z",      m_hResZ  ).isFailure() ||
      m_histSvc->regHist("/output/residual_phi",     m_hResPhi).isFailure() ||
      m_histSvc->regHist("/output/residual_r",       m_hResR  ).isFailure() ||
      m_histSvc->regHist("/output/hit_multiplicity", m_hMult  ).isFailure()) {
    error() << "Failed to register histograms with THistSvc" << endmsg;
    return StatusCode::FAILURE;
  }

  info() << "TrackerHitSmear initialised. IsBarrel=" << m_isBarrel
         << "  SigmaPhi=" << m_sigmaPhi << " mm"
         << "  SigmaZ="   << m_sigmaZ   << " mm"
         << "  SigmaR="   << m_sigmaR   << " mm" << endmsg;
  return StatusCode::SUCCESS;
}

// ---------------------------------------------------------------------------
StatusCode TrackerHitSmear::execute(const EventContext&) const {
  const auto* inputColl = m_inputHandle.get();
  if (!inputColl) {
    warning() << "Input collection not found: " << m_inputColl.value() << endmsg;
    return StatusCode::SUCCESS;
  }

  auto* outputColl = m_outputHandle.createAndPut();

  // Distributions are created per-event (lightweight: only the parameter object
  // is constructed; the stateful RNG is the persistent mutable member).
  std::normal_distribution<float> distZ  (0.f, m_sigmaZ.value());
  std::normal_distribution<float> distPhi(0.f, m_sigmaPhi.value());
  std::normal_distribution<float> distR  (0.f, m_sigmaR.value());

  for (const auto& hit : *inputColl) {
    const auto pos = hit.getPosition();
    double x = pos.x;
    double y = pos.y;
    double z = pos.z;

    double r   = std::sqrt(x*x + y*y);
    double phi = std::atan2(y, x);

    double xSmeared, ySmeared, zSmeared;
    float  deltaZ   = 0.f;
    float  deltaPhi = 0.f;
    float  deltaR   = 0.f;

    if (m_isBarrel.value()) {
      // Barrel: smear z and r*phi; r is kept fixed.
      deltaZ   = distZ  (m_rng);
      deltaPhi = distPhi(m_rng);   // this is delta(r*phi) in mm

      double phiSmeared = (r > 1e-9) ? phi + static_cast<double>(deltaPhi) / r : phi;
      xSmeared = r * std::cos(phiSmeared);
      ySmeared = r * std::sin(phiSmeared);
      zSmeared = z + static_cast<double>(deltaZ);
    } else {
      // Endcap: smear R and r*phi; z is kept fixed.
      deltaR   = distR  (m_rng);
      deltaPhi = distPhi(m_rng);   // this is delta(r*phi) in mm

      double rSmeared   = r + static_cast<double>(deltaR);
      double phiSmeared = (r > 1e-9) ? phi + static_cast<double>(deltaPhi) / r : phi;
      xSmeared = rSmeared * std::cos(phiSmeared);
      ySmeared = rSmeared * std::sin(phiSmeared);
      zSmeared = z;
    }

    // Create output hit and fill all mandatory fields.
    auto smeared = outputColl->create();
    smeared.setCellID   (hit.getCellID());
    smeared.setEDep     (hit.getEDep());
    smeared.setTime     (hit.getTime());
    smeared.setQuality  (0);
    smeared.setType     (0);
    smeared.setEDepError(0.f);
    smeared.setPosition (edm4hep::Vector3d{xSmeared, ySmeared, zSmeared});
    smeared.setCovMatrix(std::array<float,6>{0.f, 0.f, 0.f, 0.f, 0.f, 0.f});

    // Fill residual histograms.
    // Barrel: fill residual_z = deltaZ, residual_phi = deltaPhi, residual_r = 0
    // Endcap: fill residual_z = 0,      residual_phi = deltaPhi, residual_r = deltaR
    m_hResZ  ->Fill(m_isBarrel.value() ? deltaZ  : 0.f);
    m_hResPhi->Fill(deltaPhi);
    m_hResR  ->Fill(m_isBarrel.value() ? 0.f     : deltaR);
  }

  // Hit multiplicity — one fill per event.
  m_hMult->Fill(static_cast<float>(inputColl->size()));

  debug() << "TrackerHitSmear: processed " << inputColl->size() << " hits" << endmsg;
  return StatusCode::SUCCESS;
}

// ---------------------------------------------------------------------------
StatusCode TrackerHitSmear::finalize() {
  return Gaudi::Algorithm::finalize();
}
