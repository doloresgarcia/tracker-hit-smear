#Sat Apr  4 19:34:27 2026"""Automatically generated. DO NOT EDIT please"""
from GaudiKernel.Proxy.Configurable import *

class TestSimHitProducer( ConfigurableAlgorithm ) :
  __slots__ = { 
    'ExtraInputs' : set(),
    'ExtraOutputs' : set(),
    'OutputLevel' : 0,
    'Enable' : True,
    'ErrorMax' : 1,
    'AuditInitialize' : False,
    'AuditReinitialize' : False,
    'AuditRestart' : False,
    'AuditExecute' : False,
    'AuditFinalize' : False,
    'AuditStart' : False,
    'AuditStop' : False,
    'Timeline' : True,
    'MonitorService' : 'MonitorSvc',
    'RegisterForContextService' : False,
    'Cardinality' : 0,
    'NeededResources' : [  ],
    'Asynchronous' : False,
    'FilterCircularDependencies' : True,
    'OutputCollection' : [ 'SimTrackerHits' ],
    'NHits' : 50,
    'DetRadius' : 100.000,
    'HalfLength' : 500.000,
    'InnerRadius' : 30.0000,
    'EndcapZ' : 600.000,
    'ProduceEndcap' : False,
    'RndSeed' : 42,
  }
  _propertyDocDct = { 
    'ExtraInputs' : """  [DataHandleHolderBase<PropertyHolder<CommonMessaging<implements<IAlgorithm,IDataHandleHolder,IProperty,IStateful> > > >] """,
    'ExtraOutputs' : """  [DataHandleHolderBase<PropertyHolder<CommonMessaging<implements<IAlgorithm,IDataHandleHolder,IProperty,IStateful> > > >] """,
    'OutputLevel' : """ output level [Gaudi::Algorithm] """,
    'Enable' : """ should the algorithm be executed or not [Gaudi::Algorithm] """,
    'ErrorMax' : """ [[deprecated]] max number of errors [Gaudi::Algorithm] """,
    'AuditInitialize' : """ trigger auditor on initialize() [Gaudi::Algorithm] """,
    'AuditReinitialize' : """ trigger auditor on reinitialize() [Gaudi::Algorithm] """,
    'AuditRestart' : """ trigger auditor on restart() [Gaudi::Algorithm] """,
    'AuditExecute' : """ trigger auditor on execute() [Gaudi::Algorithm] """,
    'AuditFinalize' : """ trigger auditor on finalize() [Gaudi::Algorithm] """,
    'AuditStart' : """ trigger auditor on start() [Gaudi::Algorithm] """,
    'AuditStop' : """ trigger auditor on stop() [Gaudi::Algorithm] """,
    'Timeline' : """ send events to TimelineSvc [Gaudi::Algorithm] """,
    'MonitorService' : """ name to use for Monitor Service [Gaudi::Algorithm] """,
    'RegisterForContextService' : """ flag to enforce the registration for Algorithm Context Service [Gaudi::Algorithm] """,
    'Cardinality' : """ how many clones to create - 0 means algo is reentrant [Gaudi::Algorithm] """,
    'NeededResources' : """ named resources needed during event looping [Gaudi::Algorithm] """,
    'Asynchronous' : """ whether algorithm is asynchronous and uses Boost Fiber to suspend while offloaded code is running. [Gaudi::Algorithm] """,
    'FilterCircularDependencies' : """ filter out circular data dependencies [Gaudi::Algorithm] """,
    'OutputCollection' : """  [k4FWCore::details::Transformer<edm4hep::SimTrackerHitCollection (),Gaudi::Functional::Traits::use_<> >] """,
    'NHits' : """ Number of hits per event [TestSimHitProducer] """,
    'DetRadius' : """ Cylinder/disc outer radius [mm] [TestSimHitProducer] """,
    'HalfLength' : """ Barrel half-length in z [mm] [TestSimHitProducer] """,
    'InnerRadius' : """ Endcap inner disc radius [mm] [TestSimHitProducer] """,
    'EndcapZ' : """ Fixed z position of endcap hits [mm] [TestSimHitProducer] """,
    'ProduceEndcap' : """ Produce endcap hits (true) or barrel hits (false) [TestSimHitProducer] """,
    'RndSeed' : """ Seed for std::mt19937 random engine [TestSimHitProducer] """,
  }
  __declaration_location__ = 'TestSimHitProducer.cpp:8'
  def __init__(self, name = Configurable.DefaultName, **kwargs):
      super(TestSimHitProducer, self).__init__(name)
      for n,v in kwargs.items():
         setattr(self, n, v)
  def getDlls( self ):
      return 'CustomSmearPlugins'
  def getType( self ):
      return 'TestSimHitProducer'
  pass # class TestSimHitProducer

class TrackerHitSmear( ConfigurableAlgorithm ) :
  __slots__ = { 
    'ExtraInputs' : set(),
    'ExtraOutputs' : set(),
    'OutputLevel' : 0,
    'Enable' : True,
    'ErrorMax' : 1,
    'AuditInitialize' : False,
    'AuditReinitialize' : False,
    'AuditRestart' : False,
    'AuditExecute' : False,
    'AuditFinalize' : False,
    'AuditStart' : False,
    'AuditStop' : False,
    'Timeline' : True,
    'MonitorService' : 'MonitorSvc',
    'RegisterForContextService' : False,
    'Cardinality' : 0,
    'NeededResources' : [  ],
    'Asynchronous' : False,
    'FilterCircularDependencies' : True,
    'InputCollection' : 'SimTrackerHits',
    'OutputCollection' : 'SmearedTrackerHits',
    'IsBarrel' : True,
    'SigmaZ' : 0.100000,
    'SigmaPhi' : 0.0500000,
    'SigmaR' : 0.100000,
    'RndSeed' : 42,
  }
  _propertyDocDct = { 
    'ExtraInputs' : """  [DataHandleHolderBase<PropertyHolder<CommonMessaging<implements<IAlgorithm,IDataHandleHolder,IProperty,IStateful> > > >] """,
    'ExtraOutputs' : """  [DataHandleHolderBase<PropertyHolder<CommonMessaging<implements<IAlgorithm,IDataHandleHolder,IProperty,IStateful> > > >] """,
    'OutputLevel' : """ output level [Gaudi::Algorithm] """,
    'Enable' : """ should the algorithm be executed or not [Gaudi::Algorithm] """,
    'ErrorMax' : """ [[deprecated]] max number of errors [Gaudi::Algorithm] """,
    'AuditInitialize' : """ trigger auditor on initialize() [Gaudi::Algorithm] """,
    'AuditReinitialize' : """ trigger auditor on reinitialize() [Gaudi::Algorithm] """,
    'AuditRestart' : """ trigger auditor on restart() [Gaudi::Algorithm] """,
    'AuditExecute' : """ trigger auditor on execute() [Gaudi::Algorithm] """,
    'AuditFinalize' : """ trigger auditor on finalize() [Gaudi::Algorithm] """,
    'AuditStart' : """ trigger auditor on start() [Gaudi::Algorithm] """,
    'AuditStop' : """ trigger auditor on stop() [Gaudi::Algorithm] """,
    'Timeline' : """ send events to TimelineSvc [Gaudi::Algorithm] """,
    'MonitorService' : """ name to use for Monitor Service [Gaudi::Algorithm] """,
    'RegisterForContextService' : """ flag to enforce the registration for Algorithm Context Service [Gaudi::Algorithm] """,
    'Cardinality' : """ how many clones to create - 0 means algo is reentrant [Gaudi::Algorithm] """,
    'NeededResources' : """ named resources needed during event looping [Gaudi::Algorithm] """,
    'Asynchronous' : """ whether algorithm is asynchronous and uses Boost Fiber to suspend while offloaded code is running. [Gaudi::Algorithm] """,
    'FilterCircularDependencies' : """ filter out circular data dependencies [Gaudi::Algorithm] """,
    'InputCollection' : """ Name of the input SimTrackerHitCollection [TrackerHitSmear] """,
    'OutputCollection' : """ Name of the output TrackerHitCollection [TrackerHitSmear] """,
    'IsBarrel' : """ Barrel (true) or endcap (false) smearing model [TrackerHitSmear] """,
    'SigmaZ' : """ Longitudinal z resolution [mm], barrel only [TrackerHitSmear] """,
    'SigmaPhi' : """ Azimuthal arc-length resolution [mm] [TrackerHitSmear] """,
    'SigmaR' : """ Radial resolution [mm], endcap only [TrackerHitSmear] """,
    'RndSeed' : """ Seed for std::mt19937 random engine [TrackerHitSmear] """,
  }
  __declaration_location__ = 'TrackerHitSmear.cpp:9'
  def __init__(self, name = Configurable.DefaultName, **kwargs):
      super(TrackerHitSmear, self).__init__(name)
      for n,v in kwargs.items():
         setattr(self, n, v)
  def getDlls( self ):
      return 'CustomSmearPlugins'
  def getType( self ):
      return 'TrackerHitSmear'
  pass # class TrackerHitSmear
