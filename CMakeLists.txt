cmake_minimum_required(VERSION 3.15)
project(CustomSmear VERSION 1.0)

find_package(Gaudi   REQUIRED)
find_package(k4FWCore REQUIRED)
find_package(EDM4HEP REQUIRED)
find_package(ROOT    REQUIRED COMPONENTS Hist)

file(GLOB _sources src/components/*.cpp)

gaudi_add_module(CustomSmearPlugins
  SOURCES ${_sources}
  LINK_LIBRARIES
    Gaudi::GaudiKernel
    k4FWCore::k4FWCore
    EDM4HEP::edm4hep
    ROOT::Hist
)

install(TARGETS CustomSmearPlugins
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY options
  DESTINATION ${CMAKE_INSTALL_DATADIR}/CustomSmear
)
