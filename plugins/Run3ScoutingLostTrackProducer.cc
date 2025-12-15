#include <memory>

#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "DataFormats/Common/interface/ValueMap.h"

#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"
#include "PhysicsTools/ScoutingTranslator/interface/Run3ScoutingUtils.h"

class Run3ScoutingLostTrackProducer : public edm::stream::EDProducer<> {
public:
  explicit Run3ScoutingLostTrackProducer(edm::ParameterSet const& params);
  ~Run3ScoutingLostTrackProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
  
private:
  void produce(edm::Event& iEvent, edm::EventSetup const& iSetup) override;

  edm::EDGetTokenT<Run3ScoutingParticleCollection> particle_token_;
  edm::EDGetTokenT<Run3ScoutingTrackCollection> track_token_;
  edm::EDGetTokenT<edm::ValueMap<int>> matchTrackIndex_token_;
};

// constructor
Run3ScoutingLostTrackProducer::Run3ScoutingLostTrackProducer(const edm::ParameterSet &params)
    : particle_token_(consumes(params.getParameter<edm::InputTag>("particle"))),
      track_token_(consumes(params.getParameter<edm::InputTag>("track"))),
      matchTrackIndex_token_(consumes(params.getParameter<edm::InputTag>("matchTrackIndex"))) {
  produces<Run3ScoutingTrackCollection>();
}

void Run3ScoutingLostTrackProducer::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  
  desc.add<edm::InputTag>("particle", edm::InputTag("hltScoutingPFPacker"));
  desc.add<edm::InputTag>("track", edm::InputTag("hltScoutingTrackPacker"));
  desc.add<edm::InputTag>("matchTrackIndex");
  
  descriptions.addWithDefaultLabel(desc);
}

void Run3ScoutingLostTrackProducer::produce(edm::Event& iEvent, edm::EventSetup const& iSetup) {
  edm::Handle<Run3ScoutingParticleCollection> particle_handle = iEvent.getHandle(particle_token_);
  edm::Handle<Run3ScoutingTrackCollection> track_handle = iEvent.getHandle(track_token_);
  edm::Handle<edm::ValueMap<int>> matchTrackIndex_handle = iEvent.getHandle(matchTrackIndex_token_);
  
  // reverse the map
  std::vector<int> track2pf_indices(track_handle->size(), -1);
  for (unsigned int ipart = 0; ipart < particle_handle->size(); ipart++) {
    int matchTrackIndex = (*matchTrackIndex_handle)[edm::Ptr<Run3ScoutingParticle>(particle_handle, ipart)];

    if (matchTrackIndex < 0) continue;
    
    track2pf_indices[matchTrackIndex] = ipart;  
  }
  
  // build lost tracks
  auto out_losttrack_ptr = std::make_unique<Run3ScoutingTrackCollection>();
  for (unsigned int itrack = 0; itrack < track_handle->size(); itrack++) {
    if (track2pf_indices[itrack] < 0) {
      out_losttrack_ptr->push_back((*track_handle)[itrack]);
    }
  }

  iEvent.put(std::move(out_losttrack_ptr));
}

DEFINE_FWK_MODULE(Run3ScoutingLostTrackProducer);
