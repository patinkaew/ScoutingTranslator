#include "PhysicsTools/ScoutingTranslator/interface/TranslationToPatFormat.h"

/********/
/* Muon */
/********/

reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingMuon& scoutingMuon) {
  return reco::LeafCandidate(scoutingMuon.charge(), // charge
                             reco::LeafCandidate::PolarLorentzVector(scoutingMuon.pt(), scoutingMuon.eta(), scoutingMuon.phi(), scoutingMuon.m()), // p4
                             reco::LeafCandidate::Point(scoutingMuon.trk_vx(), scoutingMuon.trk_vy(), scoutingMuon.trk_vz()), // vtx default
                             scoutingMuon.charge() * 13 // pdgId
                             );
}

pat::Particle createPatParticle(const Run3ScoutingMuon& scoutingMuon) {
  pat::Particle patParticle(createRecoLeafCandidate(scoutingMuon));
  patParticle.addUserData<Run3ScoutingMuon>("ScoutingMuon", scoutingMuon, /*transientOnly*/true);
  return patParticle;
}

pat::Muon createPatMuon(const Run3ScoutingMuon& scoutingMuon) {
  // convert to reco::Muon
  reco::Muon recoMuon = createRecoMuon(scoutingMuon);
  
  // extract track parameters to create reco::Track
  reco::Track track = createRecoTrack(scoutingMuon);
  
  // add track to muon
  reco::TrackCollection tracks;
  tracks.push_back(track);

  recoMuon.setGlobalTrack(reco::TrackRef(&tracks, 0));
  recoMuon.setBestTrack(reco::Muon::CombinedTrack);
  
  // convert to pat::Muon
  pat::Muon patMuon(recoMuon);
  patMuon.embedCombinedMuon();

  // add original scoutingMuon as UserData
  patMuon.addUserData<Run3ScoutingMuon>("ScoutingMuon", scoutingMuon, /*trainsientOnly*/true);
  
  return patMuon;
}

/***************/
/* PFCandidate */
/***************/
//pat::PFParticle createPatPFParticle(const Run3ScoutingParticle& scoutingPFCandidate) {
//  // convert to reco::PFCandidate
//  reco::PFCandidate recoPFCandidate = createRecoPFCandidate(scoutingPFCandidate);
//
//  // convert to pat::PFParticle 
//  pat::PFParticle patPFParticle(recoPFCandidate);
//
//  // add original scoutingPFCandidate as UserData
//  patPFParticle.addUserData<Run3ScoutingParticle>("ScoutingPFCandidate", scoutingPFCandidate, /*trainsientOnly*/true);
//
//  return patPFParticle;
//}

/*******/
/* Jet */
/*******/
pat::Jet createPatJet(const Run3ScoutingPFJet& scoutingPFJet) {
  // convert to reco::PFJet
  reco::PFJet recoPFJet = createRecoPFJet(scoutingPFJet);

  // convert to pat::Jet
  pat::Jet patJet(recoPFJet);

  // add original scoutingPFJet as UserData
  patJet.addUserData<Run3ScoutingPFJet>("ScoutingPFJet", scoutingPFJet, /*trainsientOnly*/true);

  return patJet;
}

/************/
/* Electron */
/************/

reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingElectron& scoutingElectron) {
  return reco::LeafCandidate(-1, // charge, this is actually unknown
                             reco::LeafCandidate::PolarLorentzVector(scoutingElectron.pt(), scoutingElectron.eta(), scoutingElectron.phi(), scoutingElectron.m()), // p4
                             reco::LeafCandidate::Point(0, 0, 0), // vtx default
                             11 // pdgId
                             );
}

pat::Particle createPatParticle(const Run3ScoutingElectron& scoutingElectron) {
  pat::Particle patParticle(createRecoLeafCandidate(scoutingElectron));
  patParticle.addUserData<Run3ScoutingElectron>("ScoutingElectron", scoutingElectron, /*transientOnly*/true);
  return patParticle;
}

pat::Electron createPatElectron(const Run3ScoutingElectron& scoutingElectron, const int bestTrackIndex, const bool saveBestTrackIndex) {
  // convert to reco::Electron
  reco::GsfElectron recoGsfElectron = createRecoGsfElectron(scoutingElectron);
  
  // create reco::GsfTrack from best track
  if (bestTrackIndex >= 0) {
    reco::GsfTrack gsfTrack = createRecoGsfTrack(scoutingElectron, bestTrackIndex);
    reco::GsfTrackCollection gsfTracks;
    gsfTracks.push_back(gsfTrack);

    reco::GsfElectronCore gsfElectronCore(reco::GsfTrackRef(&gsfTracks, 0));
    reco::GsfElectronCoreCollection gsfElectronCores;
    gsfElectronCores.push_back(gsfElectronCore);

    recoGsfElectron.setCore(reco::GsfElectronCoreRef(&gsfElectronCores, 0));
    
    // set charge
    recoGsfElectron.setCharge(gsfTrack.charge());
  }

  // convert to pat::Electron
  pat::Electron patElectron(recoGsfElectron);

  if (bestTrackIndex >= 0) {
    patElectron.embedGsfElectronCore();
    patElectron.embedGsfTrack();
  }

  // add original scoutingElectron as UserData
  patElectron.addUserData<Run3ScoutingElectron>("ScoutingElectron", scoutingElectron, /*trainsientOnly*/true);
  
  // save best track index
  if (saveBestTrackIndex) {
    patElectron.addUserInt("ScoutingElectronBestTrackIndex", bestTrackIndex);
  }

  return patElectron;
}

/**********/
/* Photon */
/**********/

reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingPhoton& scoutingPhoton) {
  return reco::LeafCandidate(0, // charge
                             reco::LeafCandidate::PolarLorentzVector(scoutingPhoton.pt(), scoutingPhoton.eta(), scoutingPhoton.phi(), scoutingPhoton.m()), // p4
                             reco::LeafCandidate::Point(0, 0, 0), // vtx default
                             22 // pdgId
                             );
}

pat::Particle createPatParticle(const Run3ScoutingPhoton& scoutingPhoton) {
  pat::Particle patParticle(createRecoLeafCandidate(scoutingPhoton));
  patParticle.addUserData<Run3ScoutingPhoton>("ScoutingPhoton", scoutingPhoton, /*transientOnly*/true);
  return patParticle;
}

pat::Photon createPatPhoton(const Run3ScoutingPhoton& scoutingPhoton, const bool createFakeClusters) {
  // convert to reco::Photon
  reco::Photon recoPhoton = createRecoPhoton(scoutingPhoton);

  if (createFakeClusters) {
    // create seed calo cluster
    reco::CaloCluster seedCaloCluster = createSeedRecoCaloCluster(scoutingPhoton);
    
    // add fake clusters
    reco::CaloClusterCollection caloClusters;
    caloClusters.push_back(seedCaloCluster);
    for (unsigned int i = 0; i < scoutingPhoton.nClusters() - 1; i++) {
      caloClusters.push_back(reco::CaloCluster());
    }
  
    // create super cluster
    reco::SuperCluster superCluster = createRecoSuperCluster(scoutingPhoton);
    superCluster.setSeed(reco::CaloClusterPtr(&caloClusters, 0));
    for (unsigned int i = 0; i < caloClusters.size(); i++) {
      superCluster.addCluster(reco::CaloClusterPtr(&caloClusters, i));
    }
  
    superCluster.addHitAndFraction(DetId(scoutingPhoton.seedId()), 1.);
    for (unsigned int i = 0; i < scoutingPhoton.nCrystals() - 1; i++) {  
      superCluster.addHitAndFraction(DetId(), 0.);
    }
  
    reco::SuperClusterCollection superClusters;
    superClusters.push_back(superCluster);
    reco::SuperClusterRef superClusterRef(&superClusters, 0);
  
    // create photonCore
    reco::PhotonCore photonCore(superClusterRef);
    reco::PhotonCoreCollection photonCores;
    photonCores.push_back(photonCore);
    reco::PhotonCoreRef photonCoreRef(&photonCores, 0);
    
    recoPhoton.setPhotonCore(photonCoreRef);
  }
  
  // convert to pat::Photon
  pat::Photon patPhoton(recoPhoton);

  // embed seed cluster, basic clusters, super cluster
  if (createFakeClusters) {
    patPhoton.embedSeedCluster();
    patPhoton.embedBasicClusters();
    patPhoton.embedSuperCluster();
  }
  
  // add original scoutingPhoton as UserData
  patPhoton.addUserData<Run3ScoutingPhoton>("ScoutingPhoton", scoutingPhoton, /*trainsientOnly*/true);

  // add isolation
  patPhoton.setTrackIso(scoutingPhoton.trkIso());
  patPhoton.setEcalIso(scoutingPhoton.ecalIso());
  patPhoton.setHcalIso(scoutingPhoton.hcalIso());

  return patPhoton;
}
