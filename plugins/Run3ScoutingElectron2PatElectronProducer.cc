#include <memory>
#include <iostream>

#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "DataFormats/Common/interface/ValueMap.h"

#include "PhysicsTools/ScoutingTranslator/interface/TranslationToPatFormat.h"

class Run3ScoutingElectron2PatElectronProducer : public edm::stream::EDProducer<> {
public:
  explicit Run3ScoutingElectron2PatElectronProducer(edm::ParameterSet const& params);
  ~Run3ScoutingElectron2PatElectronProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
  
private:
  void produce(edm::Event& iEvent, edm::EventSetup const& iSetup) override;
  
  edm::EDGetTokenT<Run3ScoutingElectronCollection> electron_token_;
  edm::InputTag bestTrackIndex_tag_;
  edm::EDGetTokenT<edm::ValueMap<int>> bestTrackIndex_token_;
};

// constructor
Run3ScoutingElectron2PatElectronProducer::Run3ScoutingElectron2PatElectronProducer(const edm::ParameterSet &params)
    : electron_token_(consumes(params.getParameter<edm::InputTag>("electron"))),
      bestTrackIndex_tag_(params.getParameter<edm::InputTag>("bestTrackIndex")){
  produces<pat::ElectronCollection>();
  if (!bestTrackIndex_tag_.label().empty()) {
    bestTrackIndex_token_ = consumes(bestTrackIndex_tag_);
  }
}

void Run3ScoutingElectron2PatElectronProducer::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  
  desc.add<edm::InputTag>("electron", edm::InputTag("hltScoutingEgammaPacker"));
  
  descriptions.addWithDefaultLabel(desc);
}

void Run3ScoutingElectron2PatElectronProducer::produce(edm::Event& iEvent, edm::EventSetup const& iSetup) {
  edm::Handle<Run3ScoutingElectronCollection> electron_handle = iEvent.getHandle(electron_token_);
  auto out_ptr = std::make_unique<pat::ElectronCollection>();
  out_ptr->reserve(electron_handle->size());
  if (bestTrackIndex_tag_.label().empty()) {
    for (const auto &inele : *electron_handle) {
      out_ptr->push_back(createPatElectron(inele)); 
    }
  } else {
    for (unsigned int iele = 0; iele < electron_handle->size(); iele++) {
      const auto &inele = (*electron_handle)[iele];
      edm::Handle<edm::ValueMap<int>> bestTrackIndex_handle = iEvent.getHandle(bestTrackIndex_token_);
      int bestTrackIndex = (*bestTrackIndex_handle)[edm::Ptr<Run3ScoutingElectron>(electron_handle, iele)];
      out_ptr->push_back(createPatElectron(inele, bestTrackIndex, /*saveBestTrackIndex*/true)); 
    }
  }

  iEvent.put(std::move(out_ptr));
}
