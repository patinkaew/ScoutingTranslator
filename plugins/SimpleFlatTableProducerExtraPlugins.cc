#include "PhysicsTools/NanoAOD/interface/SimpleFlatTableProducer.h"

#include "DataFormats/Candidate/interface/VertexCompositeCandidate.h"
typedef SimpleFlatTableProducer<reco::VertexCompositeCandidate> SimpleVertexCompositeCandidateFlatTableProducer;

#include "FWCore/Framework/interface/MakerMacros.h"
DEFINE_FWK_MODULE(SimpleVertexCompositeCandidateFlatTableProducer);
