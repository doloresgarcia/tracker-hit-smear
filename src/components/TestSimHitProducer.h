#ifndef TESTSIMHITPRODUCER_H
#define TESTSIMHITPRODUCER_H

#include "k4FWCore/Producer.h"
#include "edm4hep/SimTrackerHitCollection.h"
#include <random>
#include <cstdint>

/**
 * TestSimHitProducer
 *
 * Synthesises a realistic edm4hep::SimTrackerHitCollection event-by-event.
 * Hits can be placed on a barrel cylinder (phi uniform, z uniform, r fixed) or
 * on an endcap disc (R uniform in [InnerRadius, DetRadius], z fixed).
 * This producer is intended as the upstream data source for TrackerHitSmear.
 */
struct TestSimHitProducer final
    : k4FWCore::Producer<edm4hep::SimTrackerHitCollection()>
{
  TestSimHitProducer(const std::string& name, ISvcLocator* svcLoc);

  StatusCode initialize() override;

  edm4hep::SimTrackerHitCollection operator()() const override;

  // --- Configurable properties ---
  Gaudi::Property<int>   m_nHits      {this, "NHits",         50,     "Number of hits per event"};
  Gaudi::Property<float> m_detRadius  {this, "DetRadius",     100.0f, "Cylinder/disc outer radius [mm]"};
  Gaudi::Property<float> m_halfLength {this, "HalfLength",    500.0f, "Barrel half-length in z [mm]"};
  Gaudi::Property<float> m_innerRadius{this, "InnerRadius",    30.0f, "Endcap inner disc radius [mm]"};
  Gaudi::Property<float> m_endcapZ    {this, "EndcapZ",       600.0f, "Fixed z position of endcap hits [mm]"};
  Gaudi::Property<bool>  m_endcap     {this, "ProduceEndcap", false,  "Produce endcap hits (true) or barrel hits (false)"};
  Gaudi::Property<int>   m_rndSeed    {this, "RndSeed",       42,     "Seed for std::mt19937 random engine"};

  // --- Mutable state (allowed in functional k4FWCore producers) ---
  mutable std::mt19937  m_rng;
  mutable uint64_t      m_cellID = 0;
};

#endif // TESTSIMHITPRODUCER_H
