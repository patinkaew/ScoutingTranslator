#include <memory>
#include <iostream>

#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "DataFormats/Common/interface/ValueMap.h"

#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"
#include "PhysicsTools/ScoutingTranslator/interface/Run3ScoutingUtils.h"

class Run3ScoutingParticle2RecoPFCandidateProducer : public edm::stream::EDProducer<> {
public:
  explicit Run3ScoutingParticle2RecoPFCandidateProducer(edm::ParameterSet const& params);
  ~Run3ScoutingParticle2RecoPFCandidateProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
  
private:
  void produce(edm::Event& iEvent, edm::EventSetup const& iSetup) override;

  edm::EDGetTokenT<Run3ScoutingParticleCollection> particle_token_;
  edm::InputTag primaryVertex_tag_;
  edm::InputTag track_tag_;
  edm::InputTag matchTrackIndex_tag_;
  edm::EDGetTokenT<Run3ScoutingVertexCollection> primaryVertex_token_;
  edm::EDGetTokenT<Run3ScoutingTrackCollection> track_token_;
  edm::EDGetTokenT<edm::ValueMap<int>> matchTrackIndex_token_;
  
  edm::ESGetToken<HepPDT::ParticleDataTable, edm::DefaultRecord> particle_data_table_token_;

  const HepPDT::ParticleDataTable *particle_data_table_;
};

// constructor
Run3ScoutingParticle2RecoPFCandidateProducer::Run3ScoutingParticle2RecoPFCandidateProducer(const edm::ParameterSet &params)
    : particle_token_(consumes(params.getParameter<edm::InputTag>("particle"))),
      primaryVertex_tag_(params.getParameter<edm::InputTag>("primaryVertex")),
      track_tag_(params.getParameter<edm::InputTag>("track")),
      matchTrackIndex_tag_(params.getParameter<edm::InputTag>("matchTrackIndex")),
      particle_data_table_token_(esConsumes<HepPDT::ParticleDataTable, edm::DefaultRecord>()) {
  produces<reco::PFCandidateCollection>();
  if (!primaryVertex_tag_.label().empty()) {
    primaryVertex_token_ = consumes(primaryVertex_tag_);
    produces<reco::TrackCollection>("pftrack");
  }
  if (!track_tag_.label().empty() && !matchTrackIndex_tag_.label().empty()) {
    track_token_ = consumes(track_tag_);
    matchTrackIndex_token_ = consumes(matchTrackIndex_tag_);
    produces<reco::TrackCollection>("track");
  }
}

void Run3ScoutingParticle2RecoPFCandidateProducer::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  
  desc.add<edm::InputTag>("particle", edm::InputTag("hltScoutingPFPacker"));
  desc.add<edm::InputTag>("primaryVertex", edm::InputTag("hltScoutingPrimaryVertexPacker"));
  desc.add<edm::InputTag>("track", edm::InputTag("hltScoutingTrackPacker"));
  desc.add<edm::InputTag>("matchTrackIndex");
  
  descriptions.addWithDefaultLabel(desc);
}

void Run3ScoutingParticle2RecoPFCandidateProducer::produce(edm::Event& iEvent, edm::EventSetup const& iSetup) {
  edm::Handle<Run3ScoutingParticleCollection> particle_handle = iEvent.getHandle(particle_token_);
  auto out_pfcand_ptr = std::make_unique<reco::PFCandidateCollection>();
  out_pfcand_ptr->reserve(particle_handle->size());
  
  // build reco::PFCandidate from Run3ScoutingParticle
  for (const auto &part : *particle_handle) {
    out_pfcand_ptr->push_back(createRecoPFCandidate(part));
  }
  
  // build tracks from track parameters in Run3ScoutingParticle
  auto out_pftrack_ptr = std::make_unique<reco::TrackCollection>();
  if (!primaryVertex_tag_.label().empty()) {
    edm::Handle<Run3ScoutingVertexCollection> pv_handle = iEvent.getHandle(primaryVertex_token_);
    reco::TrackRefProd out_pftrack_refProd = iEvent.getRefBeforePut<reco::TrackCollection>("pftrack");
    for (unsigned int ipart = 0; ipart < particle_handle->size(); ipart++) {
      const auto &part = (*particle_handle)[ipart];
      if (!hltScoutingRun3::hasTrack(part)) continue;
      
      // build track  
      out_pftrack_ptr->push_back(createRecoTrack(part, *pv_handle));

      // set track ref
      reco::TrackRef pftrackRef(out_pftrack_refProd, out_pftrack_ptr->size() - 1);
      (*out_pfcand_ptr)[ipart].setTrackRef(pftrackRef);

      // set vertex
      (*out_pfcand_ptr)[ipart].setVertex((out_pftrack_ptr->back()).vertex());
    }
  }
  
  // build tracks from matching Run3ScoutingParticle and Run3ScoutingTrack
  auto out_track_ptr = std::make_unique<reco::TrackCollection>();
  if (!track_tag_.label().empty() && !matchTrackIndex_tag_.label().empty()) {
    edm::Handle<Run3ScoutingTrackCollection> track_handle = iEvent.getHandle(track_token_);
    edm::Handle<edm::ValueMap<int>> matchTrackIndex_handle = iEvent.getHandle(matchTrackIndex_token_);
    reco::TrackRefProd out_track_refProd = iEvent.getRefBeforePut<reco::TrackCollection>("track");
    for (unsigned int ipart = 0; ipart < particle_handle->size(); ipart++) {
      const auto &part = (*particle_handle)[ipart];
      if (!hltScoutingRun3::hasTrack(part)) continue;

      int matchTrackIndex = (*matchTrackIndex_handle)[edm::Ptr<Run3ScoutingParticle>(particle_handle, ipart)];
      if (matchTrackIndex < 0) continue;
      
      // build track
      out_track_ptr->push_back(createRecoTrack((*track_handle)[matchTrackIndex], part));
      
      // set track ref
      reco::TrackRef trackRef(out_track_refProd, out_track_ptr->size() - 1);
      (*out_pfcand_ptr)[ipart].setTrackRef(trackRef);

      // set vertex
      (*out_pfcand_ptr)[ipart].setVertex((out_track_ptr->back()).vertex());
    }
  }

  iEvent.put(std::move(out_pfcand_ptr));

  if (!primaryVertex_tag_.label().empty())
    iEvent.put(std::move(out_pftrack_ptr), "pftrack");

  if (!track_tag_.label().empty() && !matchTrackIndex_tag_.label().empty())
    iEvent.put(std::move(out_track_ptr), "track");
}

DEFINE_FWK_MODULE(Run3ScoutingParticle2RecoPFCandidateProducer);
