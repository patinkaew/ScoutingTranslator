#include <memory>
#include <iostream>

#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

//#include "DataFormats/Common/interface/Association.h"
//#include "DataFormats/Common/interface/OrphanHandle.h"

#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"
#include "PhysicsTools/ScoutingTranslator/interface/TranslationToPatFormat.h"

/***********************/
/* Base template class */
/***********************/

template <typename TIn, typename TOut>
class SimpleTranslationProducer : public edm::stream::EDProducer<> {
public:
  explicit SimpleTranslationProducer(edm::ParameterSet const& params);
  ~SimpleTranslationProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
  
  // should be implemented with template specialisation
  TOut create(const TIn&);

private:
  void produce(edm::Event& iEvent, edm::EventSetup const& iSetup) override;
  
  edm::EDGetTokenT<std::vector<TIn>> src_token_;
};

// constructor
template <typename TIn, typename TOut>
SimpleTranslationProducer<TIn, TOut>::SimpleTranslationProducer(const edm::ParameterSet &params)
    : src_token_(consumes(params.getParameter<edm::InputTag>("src"))) {
  produces<std::vector<TOut>>();
}

template <typename TIn, typename TOut>
void SimpleTranslationProducer<TIn, TOut>::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  
  desc.add<edm::InputTag>("src");
  
  descriptions.addWithDefaultLabel(desc);
}

template <typename TIn, typename TOut>
void SimpleTranslationProducer<TIn, TOut>::produce(edm::Event& iEvent, edm::EventSetup const& iSetup) {
  edm::Handle<std::vector<TIn>> src_handle = iEvent.getHandle(src_token_);
  auto out_ptr = std::make_unique<std::vector<TOut>>();
  out_ptr->reserve(src_handle->size());
  for (const auto &inobj : *src_handle) {
    out_ptr->push_back(create(inobj)); 
  }

  iEvent.put(std::move(out_ptr));
}

/***************************/
/* Template specialisation */
/***************************/

/* Muon */
using SimpleRun3ScoutingMuon2PatMuonProducer = SimpleTranslationProducer<Run3ScoutingMuon, pat::Muon>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingMuon2PatMuonProducer);
template<>
pat::Muon SimpleRun3ScoutingMuon2PatMuonProducer::create(const Run3ScoutingMuon &scoutingMuon) {
  return createPatMuon(scoutingMuon);
}

/* PFCandidate */
using SimpleRun3ScoutingParticle2RecoPFCandidateProducer = SimpleTranslationProducer<Run3ScoutingParticle, reco::PFCandidate>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingParticle2RecoPFCandidateProducer);
template<>
reco::PFCandidate SimpleRun3ScoutingParticle2RecoPFCandidateProducer::create(const Run3ScoutingParticle &scoutingPFCandidate) {
  return createRecoPFCandidate(scoutingPFCandidate);
}

/* Jet */
using SimpleRun3ScoutingPFJet2RecoPFJetProducer = SimpleTranslationProducer<Run3ScoutingPFJet, reco::PFJet>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingPFJet2RecoPFJetProducer);
template<>
reco::PFJet SimpleRun3ScoutingPFJet2RecoPFJetProducer::create(const Run3ScoutingPFJet &scoutingPFJet) {
  return createRecoPFJet(scoutingPFJet);
}

using SimpleRun3ScoutingPFJet2PatJetProducer = SimpleTranslationProducer<Run3ScoutingPFJet, pat::Jet>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingPFJet2PatJetProducer);
template<>
pat::Jet SimpleRun3ScoutingPFJet2PatJetProducer::create(const Run3ScoutingPFJet &scoutingPFJet) {
  return createPatJet(scoutingPFJet);
}

/* Electron */
using SimpleRun3ScoutingElectron2PatElectronProducer = SimpleTranslationProducer<Run3ScoutingElectron, pat::Electron>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingElectron2PatElectronProducer);
template<>
pat::Electron SimpleRun3ScoutingElectron2PatElectronProducer::create(const Run3ScoutingElectron &scoutingElectron) {
  return createPatElectron(scoutingElectron);
}

/* Photon */
using SimpleRun3ScoutingPhoton2PatPhotonProducer = SimpleTranslationProducer<Run3ScoutingPhoton, pat::Photon>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingPhoton2PatPhotonProducer);
template<>
pat::Photon SimpleRun3ScoutingPhoton2PatPhotonProducer::create(const Run3ScoutingPhoton &scoutingPhoton) {
  return createPatPhoton(scoutingPhoton);
}

/* Track */
using SimpleRun3ScoutingTrack2RecoTrackProducer = SimpleTranslationProducer<Run3ScoutingTrack, reco::Track>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingTrack2RecoTrackProducer);
template<>
reco::Track SimpleRun3ScoutingTrack2RecoTrackProducer::create(const Run3ScoutingTrack &scoutingTrack) {
  return createRecoTrack(scoutingTrack);
}

/* Vertex */
using SimpleRun3ScoutingVertex2RecoVertexProducer = SimpleTranslationProducer<Run3ScoutingVertex, reco::Vertex>;
DEFINE_FWK_MODULE(SimpleRun3ScoutingVertex2RecoVertexProducer);
template<>
reco::Vertex SimpleRun3ScoutingVertex2RecoVertexProducer::create(const Run3ScoutingVertex &scoutingVertex) {
  return createRecoVertex(scoutingVertex);
}
