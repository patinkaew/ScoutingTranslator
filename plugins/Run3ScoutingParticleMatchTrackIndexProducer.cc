#include <memory>
#include <iostream>

#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "DataFormats/Common/interface/ValueMap.h"

#include "DataFormats/Scouting/interface/Run3ScoutingParticle.h"
#include "DataFormats/Scouting/interface/Run3ScoutingTrack.h"
#include "DataFormats/Scouting/interface/Run3ScoutingVertex.h"
#include "DataFormats/TrackReco/interface/Track.h"
#include "DataFormats/TrackReco/interface/TrackFwd.h"

#include "DataFormats/Math/interface/deltaPhi.h"

#include "PhysicsTools/ScoutingTranslator/interface/Run3ScoutingUtils.h"
#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"

class Run3ScoutingParticleMatchTrackIndexProducer : public edm::stream::EDProducer<> {
public:
  explicit Run3ScoutingParticleMatchTrackIndexProducer(edm::ParameterSet const& params);
  ~Run3ScoutingParticleMatchTrackIndexProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);

private:
  void produce(edm::Event& iEvent, const edm::EventSetup &iSetup) override;
  
  int findMatchingScoutingTrack(const Run3ScoutingParticle &, const Run3ScoutingTrackCollection &);
  int findMatchingScoutingTrack(const Run3ScoutingParticle &, const Run3ScoutingVertexCollection &, const reco::TrackCollection &);
  bool isClose(float a, float b, float relative_tolerance) {
    // https://www.boost.org/doc/libs/1_35_0/libs/test/doc/components/test_tools/floating_point_comparison.html
    return fabs(a-b) <= relative_tolerance * fmax(fabs(a), fabs(b));
  }
  
  // input scouting collections tokens
  edm::EDGetTokenT<Run3ScoutingParticleCollection> particle_token_;
  edm::EDGetTokenT<Run3ScoutingTrackCollection> track_token_;
  bool use_ip_;
  edm::EDGetTokenT<Run3ScoutingVertexCollection> primaryVertex_token_;

};

Run3ScoutingParticleMatchTrackIndexProducer::Run3ScoutingParticleMatchTrackIndexProducer(const edm::ParameterSet &params)
    : particle_token_(consumes(params.getParameter<edm::InputTag>("particle"))),
      track_token_(consumes(params.getParameter<edm::InputTag>("track"))) {
  use_ip_ = params.getParameter<bool>("useIP");
  if (use_ip_) {
      primaryVertex_token_ = consumes(params.getParameter<edm::InputTag>("primaryVertex"));
  }
  produces<edm::ValueMap<int>>();
}

void Run3ScoutingParticleMatchTrackIndexProducer::fillDescriptions(edm::ConfigurationDescriptions &descriptions) {
  edm::ParameterSetDescription desc;

  desc.add<edm::InputTag>("particle", edm::InputTag("hltScoutingPFPacker"));
  desc.add<edm::InputTag>("track", edm::InputTag("hltScoutingTrack"));
  desc.add<bool>("useIP", false);
  desc.addOptional<edm::InputTag>("primaryVertex", edm::InputTag("hltScoutingPrimaryVertex"));

  descriptions.addWithDefaultLabel(desc);
}

void Run3ScoutingParticleMatchTrackIndexProducer::produce(edm::Event& iEvent, const edm::EventSetup &iSetup) {
  edm::Handle<Run3ScoutingParticleCollection> particle_handle = iEvent.getHandle(particle_token_);
  edm::Handle<Run3ScoutingTrackCollection> track_handle = iEvent.getHandle(track_token_);
  std::vector<int> match_track_indices(particle_handle->size());

  // invalid match track index:
  // -99 = no track info in pfcand
  // -1  = cannot find matching track
  if (!use_ip_) {
    for (unsigned int ipart = 0; ipart < particle_handle->size(); ipart++) {
      const auto &part = (*particle_handle)[ipart];
      int match_track_index = -99;
      if (hltScoutingRun3::hasTrack(part)) {
        match_track_index = findMatchingScoutingTrack(part, (*track_handle));
      }
      match_track_indices[ipart] = match_track_index;
    }
  } else { // use IP
    edm::Handle<Run3ScoutingVertexCollection> primaryVertex_handle = iEvent.getHandle(primaryVertex_token_);
    reco::TrackCollection recoTracks;
    for (const auto &track : *track_handle) {
      recoTracks.push_back(createRecoTrack(track));
    }
    for (unsigned int ipart = 0; ipart < particle_handle->size(); ipart++) {
      const auto &part = (*particle_handle)[ipart];
      int match_track_index = -99;
      if (hltScoutingRun3::hasTrack(part)) {
        match_track_index = findMatchingScoutingTrack(part, (*primaryVertex_handle), recoTracks);
      }
      match_track_indices[ipart] = match_track_index;
    }
  }

  auto match_track_indices_vmap = std::make_unique<edm::ValueMap<int>>();
  edm::ValueMap<int>::Filler match_track_indices_filler(*match_track_indices_vmap);
  match_track_indices_filler.insert(particle_handle, match_track_indices.begin(), match_track_indices.end());
  match_track_indices_filler.fill();
  iEvent.put(std::move(match_track_indices_vmap));
}

int Run3ScoutingParticleMatchTrackIndexProducer::findMatchingScoutingTrack(const Run3ScoutingParticle &particle, const Run3ScoutingTrackCollection &tracks) {
    float pt = particle.trk_pt();
    float eta = particle.trk_eta();
    float phi = particle.trk_phi();
    if (particle.relative_trk_vars()){
        pt += particle.pt();
        eta += particle.eta();
        phi += particle.phi();
    }
    float normchi2 = particle.normchi2();

    for (unsigned int itrack = 0; itrack < tracks.size(); itrack++) {
      const auto &track = tracks[itrack];

      bool is_match = isClose(normchi2, track.tk_chi2()/track.tk_ndof(), 0.001)
                      && isClose(pt, track.tk_pt(), 0.0001)
                      && isClose(eta, track.tk_eta(), 0.0001)
                      && (deltaPhi(phi, track.tk_phi()) <= 0.001);
      
      if (is_match)
        return itrack;
    }
    return -1;
}

int Run3ScoutingParticleMatchTrackIndexProducer::findMatchingScoutingTrack(const Run3ScoutingParticle &particle, const Run3ScoutingVertexCollection &pvs, const reco::TrackCollection &tracks) {
    float pt = particle.trk_pt();
    float eta = particle.trk_eta();
    float phi = particle.trk_phi();
    if (particle.relative_trk_vars()){
        pt += particle.pt();
        eta += particle.eta();
        phi += particle.phi();
    }
    float normchi2 = particle.normchi2();

    Run3ScoutingVertex pv = pvs[particle.vertex()];
    reco::TrackBase::Point vertex(pv.x(), pv.y(), pv.z());
    float dxy = particle.dxy();
    float dz = particle.dz();
    float dxysig = particle.dxysig();
    float dzsig = particle.dzsig();
    
    for (unsigned int itrack = 0; itrack < tracks.size(); itrack++) {
      const auto &track = tracks[itrack];

      bool is_match = isClose(normchi2, track.normalizedChi2(), 0.001)
                      && isClose(pt, track.pt(), 0.0001)
                      && isClose(eta, track.eta(), 0.0001)
                      && (deltaPhi(phi, track.phi()) <= 0.001)
                      && isClose(dxy, track.dxy(vertex), 0.01)
                      && isClose(dz, track.dz(vertex), 0.01)
                      && isClose(dxysig, track.dxy(vertex)/track.dxyError(), 0.01)
                      && isClose(dzsig, track.dz(vertex)/track.dzError(), 0.01);

      if (is_match)
        return itrack;
    }
    return -1;
}

DEFINE_FWK_MODULE(Run3ScoutingParticleMatchTrackIndexProducer);
