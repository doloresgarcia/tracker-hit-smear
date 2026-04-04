#include "TestSimHitProducer.h"

#include "edm4hep/Vector3d.h"

#include <cmath>
#include <tuple>

DECLARE_COMPONENT(TestSimHitProducer)

// ---------------------------------------------------------------------------
TestSimHitProducer::TestSimHitProducer(const std::string& name, ISvcLocator* svcLoc)
    : k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>(
          name, svcLoc,
          std::tuple<>{},
          {KeyValues("OutputCollection", {"SimTrackerHits"})}) {}

// ---------------------------------------------------------------------------
StatusCode TestSimHitProducer::initialize() {
  StatusCode sc = k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>::initialize();
  if (sc.isFailure()) return sc;

  // Seed the persistent RNG after properties have been resolved.
  m_rng.seed(static_cast<unsigned>(m_rndSeed.value()));

  info() << "TestSimHitProducer initialised. NHits=" << m_nHits
         << "  ProduceEndcap=" << m_endcap
         << "  DetRadius=" << m_detRadius << " mm" << endmsg;
  return StatusCode::SUCCESS;
}

// ---------------------------------------------------------------------------
edm4hep::SimTrackerHitCollection TestSimHitProducer::operator()() const {
  edm4hep::SimTrackerHitCollection coll;

  constexpr double twoPi = 2.0 * M_PI;
  std::uniform_real_distribution<double> phiDist(0.0, twoPi);

  for (int i = 0; i < m_nHits.value(); ++i) {
    double x, y, z;
    double phi = phiDist(m_rng);

    if (!m_endcap.value()) {
      // Barrel: fixed r = DetRadius, phi uniform in [0, 2pi), z uniform in [-HalfLength, +HalfLength]
      std::uniform_real_distribution<double> zDist(
          static_cast<double>(-m_halfLength.value()),
          static_cast<double>( m_halfLength.value()));
      double r = static_cast<double>(m_detRadius.value());
      x = r * std::cos(phi);
      y = r * std::sin(phi);
      z = zDist(m_rng);
    } else {
      // Endcap: R uniform in [InnerRadius, DetRadius], fixed z = EndcapZ
      std::uniform_real_distribution<double> rDist(
          static_cast<double>(m_innerRadius.value()),
          static_cast<double>(m_detRadius.value()));
      double r = rDist(m_rng);
      x = r * std::cos(phi);
      y = r * std::sin(phi);
      z = static_cast<double>(m_endcapZ.value());
    }

    auto hit = coll.create();
    hit.setPosition(edm4hep::Vector3d{x, y, z});
    hit.setEDep    (0.001f);
    hit.setTime    (0.f);
    hit.setMomentum(edm4hep::Vector3f{0.f, 0.f, 0.f});
    hit.setCellID  (m_cellID++);
  }

  debug() << "TestSimHitProducer: produced " << coll.size() << " hits" << endmsg;
  return coll;
}
