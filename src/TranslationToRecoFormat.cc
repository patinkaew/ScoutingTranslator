#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"
#include <iostream>

/********/
/* Muon */
/********/

reco::Muon createRecoMuon(const Run3ScoutingMuon& scoutingMuon) {
  // fill charge
  int charge = scoutingMuon.charge();

  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingMuon.pt(), scoutingMuon.eta(), scoutingMuon.phi(), scoutingMuon.m()));

  // fill vertex
  reco::Candidate::Point vertex(scoutingMuon.trk_vx(), scoutingMuon.trk_vy(), scoutingMuon.trk_vz());

  reco::Muon recoMuon(charge, p4, vertex);
  
  // set type
  recoMuon.setType(scoutingMuon.type());

  return recoMuon;
}

reco::Muon createRecoMuon(const Run3ScoutingMuon& scoutingMuon, const reco::TrackRef& trackRef) {
  reco::Muon recoMuon = createRecoMuon(scoutingMuon);
  recoMuon.setGlobalTrack(trackRef);
  recoMuon.setBestTrack(reco::Muon::CombinedTrack);

  return recoMuon;
}

/***************/
/* PFCandidate */
/***************/

reco::PFCandidate createRecoPFCandidate(const Run3ScoutingParticle& scoutingPFCandidate, const HepPDT::ParticleDataTable *particleDataTable) {
  // fill charge, mass, and particle type from pdgId
  // mass from https://github.com/cms-sw/cmssw/blob/master/SimGeneral/HepPDTESSource/data/particle.tbl
  int pdgId = scoutingPFCandidate.pdgId();
  int charge = (pdgId == 22 || pdgId == 130 || pdgId == 1 || pdgId == 2 || pdgId == 0) ? 0 : (pdgId > 0) - (pdgId < 0);
  float m = 0.0;
  reco::PFCandidate::ParticleType particleType = reco::PFCandidate::ParticleType::X;
  switch(std::abs(pdgId)) {
    case 211: // charge hadron
      m = particleDataTable ? particleDataTable->particle(HepPDT::ParticleID(pdgId))->mass() : 0.13957; // pion+/-
      particleType = reco::PFCandidate::ParticleType::h;
      break;
    case 11: // electron
      m = particleDataTable ? particleDataTable->particle(HepPDT::ParticleID(pdgId))->mass() : 0.00051;
      particleType = reco::PFCandidate::ParticleType::e;
      break;
    case 13: // muon
      m = particleDataTable ? particleDataTable->particle(HepPDT::ParticleID(pdgId))->mass() : 0.10566;
      particleType = reco::PFCandidate::ParticleType::mu;
      break;
    case 22: // gamma
      m = particleDataTable ? particleDataTable->particle(HepPDT::ParticleID(pdgId))->mass() : 0;
      particleType = reco::PFCandidate::ParticleType::gamma;
      break;
    case 130: // neutral hadron
      m = particleDataTable ? particleDataTable->particle(HepPDT::ParticleID(pdgId))->mass() : 0.49767; // kaon0
      particleType = reco::PFCandidate::ParticleType::h0;
      break;
    case 1: // HF hadron
      m = 0.;
      particleType = reco::PFCandidate::ParticleType::h_HF;
      break;
    case 2: // HF em
      m = 0.;
      particleType = reco::PFCandidate::ParticleType::egamma_HF;
      break;
    case 0:
    default:
      m = 0.;
      particleType = reco::PFCandidate::ParticleType::X;
      break;
  }
   
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingPFCandidate.pt(), scoutingPFCandidate.eta(), scoutingPFCandidate.phi(), m));
  return reco::PFCandidate(charge, p4, particleType);
}

/*******/
/* Jet */
/*******/

reco::PFJet createRecoPFJet(const Run3ScoutingPFJet& scoutingPFJet) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingPFJet.pt(), scoutingPFJet.eta(), scoutingPFJet.phi(), scoutingPFJet.m()));

  // fill vertex with default (0, 0, 0)
  reco::Candidate::Point vertex(0, 0, 0);

  // fill specific
  // https://github.com/cms-sw/cmssw/blob/master/RecoJets/JetProducers/src/JetSpecific.cc#L208
  reco::PFJet::Specific specific;
  specific.mChargedHadronEnergy = scoutingPFJet.chargedHadronEnergy();
  specific.mNeutralHadronEnergy = scoutingPFJet.neutralHadronEnergy();
  specific.mPhotonEnergy = scoutingPFJet.photonEnergy();
  specific.mElectronEnergy = scoutingPFJet.electronEnergy();
  specific.mMuonEnergy = scoutingPFJet.muonEnergy();
  specific.mHFHadronEnergy = scoutingPFJet.HFHadronEnergy();
  specific.mHFEMEnergy = scoutingPFJet.HFEMEnergy();

  specific.mChargedHadronMultiplicity = scoutingPFJet.chargedHadronMultiplicity();
  specific.mNeutralHadronMultiplicity = scoutingPFJet.neutralHadronMultiplicity();
  specific.mPhotonMultiplicity = scoutingPFJet.photonMultiplicity();
  specific.mElectronMultiplicity = scoutingPFJet.electronMultiplicity();
  specific.mMuonMultiplicity = scoutingPFJet.muonMultiplicity();
  specific.mHFHadronMultiplicity = scoutingPFJet.HFHadronMultiplicity();
  specific.mHFEMMultiplicity = scoutingPFJet.HFEMMultiplicity();

  specific.mChargedEmEnergy = scoutingPFJet.electronEnergy();
  specific.mChargedMuEnergy = scoutingPFJet.muonEnergy();
  specific.mNeutralEmEnergy = scoutingPFJet.photonEnergy() + scoutingPFJet.HFEMEnergy();
  specific.mChargedMultiplicity = scoutingPFJet.chargedHadronMultiplicity() + scoutingPFJet.electronMultiplicity() + scoutingPFJet.muonMultiplicity();
  specific.mNeutralMultiplicity = scoutingPFJet.neutralHadronMultiplicity() + scoutingPFJet.photonMultiplicity() + scoutingPFJet.HFHadronMultiplicity() + scoutingPFJet.HFEMMultiplicity();

  specific.mHOEnergy = scoutingPFJet.HOEnergy();

  // create reco::PFJet output
  reco::PFJet recoPFJet(p4, vertex, specific);

  // set jetArea
  recoPFJet.setJetArea(scoutingPFJet.jetArea());

  return recoPFJet;
}

/*******/
/* MET */
/*******/

reco::PFMET createRecoPFMET(const double &scoutingMETpt, const double &scoutingMETphi) {
  SpecificPFMETData specific;

  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingMETpt, 0.0, scoutingMETphi, 0.0));
  
  // fill vertex with default (0, 0, 0)
  reco::Candidate::Point vertex(0, 0, 0);

  return reco::PFMET(specific, 0 /* sumet */, p4, vertex, false /* isWeighted */);
}

/************/
/* Electron */
/************/
reco::CaloCluster createSeedRecoCaloCluster(const Run3ScoutingElectron& scoutingElectron) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingElectron.pt(), scoutingElectron.eta(), scoutingElectron.phi(), scoutingElectron.m()));

  reco::CaloCluster seedCaloCluster(scoutingElectron.rawEnergy(), math::XYZPoint(0, 0, 0)); // can we estimate position from seedId?
  
  seedCaloCluster.setSeed(scoutingElectron.seedId());

  return seedCaloCluster;
}

reco::SuperCluster createRecoSuperCluster(const Run3ScoutingElectron& scoutingElectron) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingElectron.pt(), scoutingElectron.eta(), scoutingElectron.phi(), scoutingElectron.m()));

  reco::SuperCluster superCluster(p4.energy(), reco::Candidate::Point(0, 0, 0));
  superCluster.setPreshowerEnergy(scoutingElectron.preshowerEnergy());

  return superCluster;
}

reco::GsfTrack createRecoGsfTrack(const Run3ScoutingElectron& scoutingElectron, const unsigned int trackIndex) {
  // fill chi2, ndof
  // only chi2/ndof is saved, assume ndof = 1
  double chi2 = scoutingElectron.trkchi2overndf()[trackIndex];
  double ndof = 1;

  // fill charge
  int charge = scoutingElectron.trkcharge()[trackIndex];

  // fill momentum
  double pt = scoutingElectron.trkpt()[trackIndex];
  double eta = scoutingElectron.trketa()[trackIndex];
  double phi = scoutingElectron.trkphi()[trackIndex];
  reco::TrackBase::Vector momentum(math::RhoEtaPhiVector(pt, eta, phi));
  
  // estimate to closest point to (0, 0, 0)
  float vx = -1 * fabs(scoutingElectron.trkd0()[trackIndex])*sin(scoutingElectron.trkphi()[trackIndex]);
  float vy = fabs(scoutingElectron.trkd0()[trackIndex])*cos(scoutingElectron.trkphi()[trackIndex]);
  float vz = scoutingElectron.trkdz()[trackIndex];
  reco::TrackBase::Point referencePoint(vx, vy, vz);
  
  // covariance matrix is not saved
  reco::TrackBase::CovarianceMatrix cov;
  
  // fill momentum mode
  double pMode = scoutingElectron.trkpMode()[trackIndex];
  double etaMode = scoutingElectron.trketaMode()[trackIndex];
  double phiMode = scoutingElectron.trkphiMode()[trackIndex];
  double ptMode = pMode / cosh(etaMode);
  reco::TrackBase::Vector momentumMode(math::RhoEtaPhiVector(ptMode, etaMode, phiMode));

  // fill covariance mode
  // only qoverp is saved
  reco::GsfTrack::CovarianceMatrixMode covMode;
  constexpr int i_qoverp = reco::TrackBase::i_qoverp;
  covMode(i_qoverp, i_qoverp) = scoutingElectron.trkqoverpModeError()[trackIndex] * scoutingElectron.trkqoverpModeError()[trackIndex];
  
  // create reco::GsfTrack
  reco::GsfTrack gsfTrack(chi2, ndof, referencePoint, momentum, charge, cov);

  // set mode
  gsfTrack.setMode(charge, momentumMode, covMode);

  return gsfTrack;
}

reco::GsfElectron createRecoGsfElectron(const Run3ScoutingElectron& scoutingElectron) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingElectron.pt(), scoutingElectron.eta(), scoutingElectron.phi(), scoutingElectron.m()));

  reco::GsfElectron recoGsfElectron;

  recoGsfElectron.setP4(p4);
  
  return recoGsfElectron;
}

/**********/
/* Photon */
/**********/

reco::CaloCluster createSeedRecoCaloCluster(const Run3ScoutingPhoton& scoutingPhoton) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingPhoton.pt(), scoutingPhoton.eta(), scoutingPhoton.phi(), scoutingPhoton.m()));

  reco::CaloCluster seedCaloCluster(scoutingPhoton.rawEnergy(), math::XYZPoint(0, 0, 0)); // can we estimate position from seedId?
  
  seedCaloCluster.setSeed(scoutingPhoton.seedId());

  return seedCaloCluster;
}

reco::SuperCluster createRecoSuperCluster(const Run3ScoutingPhoton& scoutingPhoton) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingPhoton.pt(), scoutingPhoton.eta(), scoutingPhoton.phi(), scoutingPhoton.m()));

  reco::SuperCluster superCluster(p4.energy(), reco::Candidate::Point(0, 0, 0));
  superCluster.setPreshowerEnergy(scoutingPhoton.preshowerEnergy());

  return superCluster;
}

reco::Photon createRecoPhoton(const Run3ScoutingPhoton& scoutingPhoton) {
  // fill four-momentum
  reco::Candidate::LorentzVector p4(math::PtEtaPhiMLorentzVector(scoutingPhoton.pt(), scoutingPhoton.eta(), scoutingPhoton.phi(), scoutingPhoton.m()));

  // calo position
  reco::Candidate::Point caloPos(0, 0, 0);
  
  // photon core
  reco::PhotonCoreRef core;
  
  return reco::Photon(p4, caloPos, core);
}

/*********/
/* Track */
/*********/

reco::Track createRecoTrack(const Run3ScoutingTrack& scoutingTrack) {
  // fill chi2, ndof
  float chi2 = scoutingTrack.tk_chi2();
  float ndof = scoutingTrack.tk_ndof();

  // fill reference point
  reco::TrackBase::Point referencePoint(scoutingTrack.tk_vx(), scoutingTrack.tk_vy(), scoutingTrack.tk_vz());
  
  // fill (3D) momentum 
  reco::TrackBase::Vector momentum(math::RhoEtaPhiVector(scoutingTrack.tk_pt(), scoutingTrack.tk_eta(), scoutingTrack.tk_phi()));
  
  // fill charge 
  int charge = scoutingTrack.tk_charge();
  
  // fill 5D curvilinear covariance matrix
  reco::TrackBase::CovarianceMatrix cov;
  constexpr int i_qoverp = reco::TrackBase::i_qoverp;
  constexpr int i_lambda = reco::TrackBase::i_lambda;
  constexpr int i_phi = reco::TrackBase::i_phi;
  constexpr int i_dxy = reco::TrackBase::i_dxy;
  constexpr int i_dsz = reco::TrackBase::i_dsz;

  cov(i_qoverp, i_qoverp) = scoutingTrack.tk_qoverp_Error() * scoutingTrack.tk_qoverp_Error();
  cov(i_qoverp, i_lambda) = scoutingTrack.tk_qoverp_lambda_cov();
  cov(i_qoverp, i_phi) = scoutingTrack.tk_qoverp_phi_cov();
  cov(i_qoverp, i_dxy) = scoutingTrack.tk_qoverp_dxy_cov();
  cov(i_qoverp, i_dsz) = scoutingTrack.tk_qoverp_dsz_cov();
  cov(i_lambda, i_lambda) = scoutingTrack.tk_lambda_Error() * scoutingTrack.tk_lambda_Error();
  cov(i_lambda, i_phi) = scoutingTrack.tk_lambda_phi_cov();
  cov(i_lambda, i_dxy) = scoutingTrack.tk_lambda_dxy_cov();
  cov(i_lambda, i_dsz) = scoutingTrack.tk_lambda_dsz_cov();
  cov(i_phi, i_phi) = scoutingTrack.tk_phi_Error() * scoutingTrack.tk_phi_Error();
  cov(i_phi, i_dxy) = scoutingTrack.tk_phi_dxy_cov();
  cov(i_phi, i_dsz) = scoutingTrack.tk_phi_dsz_cov();
  cov(i_dxy, i_dxy) = scoutingTrack.tk_dxy_Error() * scoutingTrack.tk_dxy_Error();
  cov(i_dxy, i_dsz) = scoutingTrack.tk_dxy_dsz_cov();
  cov(i_dsz, i_dsz) = scoutingTrack.tk_dsz_Error() * scoutingTrack.tk_dsz_Error();

  reco::TrackBase::TrackAlgorithm algo(reco::TrackBase::undefAlgorithm); // undefined
  reco::TrackBase::TrackQuality quality(reco::TrackBase::confirmed); // confirmed
  
  // the rests are default: t0 = 0, beta = 0, covt0t0 = -1, covbetabeta = -1 
  reco::Track recoTrack(chi2, ndof, referencePoint, momentum, charge, cov, algo, quality);
  
  // build hitPattern
  buildHitPattern(scoutingTrack, recoTrack);

  return recoTrack;
}

reco::Track createRecoTrack(const Run3ScoutingParticle& scoutingPFCandidate, const Run3ScoutingVertexCollection& scoutingPrimaryVertexCollection) {
  int pdgId = scoutingPFCandidate.pdgId();
  int charge = (pdgId == 1 || pdgId == 2 || pdgId == 0) ? 0 : (pdgId > 0) - (pdgId < 0);

  // fill chi2 and ndof
  // only save normalized chi2 = chi2/ndof is saved, assume ndof = 1
  float chi2 = scoutingPFCandidate.normchi2();
  int ndof = 1;

  // retrieve track parameters
  float pt = scoutingPFCandidate.trk_pt();
  float eta = scoutingPFCandidate.trk_eta();
  float phi = scoutingPFCandidate.trk_phi();
  if (scoutingPFCandidate.relative_trk_vars()){
      pt += scoutingPFCandidate.pt();
      eta += scoutingPFCandidate.eta();
      phi += scoutingPFCandidate.phi();
  }

  // fill (3D) momentum
  reco::TrackBase::Vector momentum(math::RhoEtaPhiVector(pt, eta, phi));

  // fill 5D curvilinear covariance matrix
  // only dxysig and dzsig are stored
  std::vector<float> cov_vec(15, 0); // number of element is 5*(5+1)/2 = 15, default value to 0
  float dxy = scoutingPFCandidate.dxy();
  float dz = scoutingPFCandidate.dz();
  float dxyError = dxy / scoutingPFCandidate.dxysig();
  float dzError = dz / scoutingPFCandidate.dzsig();
  float p = pt * cosh(eta);
  float dszError = dzError * pt/p;
  cov_vec[9] = dxyError * dxyError;
  cov_vec[14] = dszError * dszError;
  reco::TrackBase::CovarianceMatrix cov(cov_vec.begin(), cov_vec.end());

  reco::TrackBase::TrackAlgorithm algo(reco::TrackBase::undefAlgorithm); // undefined
  reco::TrackBase::TrackQuality quality(reco::TrackBase::undefQuality); // undefined for constructor, but will set qualityMask later

  // the rests are default: t0 = 0, beta = 0, covt0t0 = -1, covbetabeta = -1

  // fill reference point
  // reference point is not stored, try PFCandidate's vertex, otherwise default to closest point to PV0
  Run3ScoutingVertex pv0 = scoutingPrimaryVertexCollection[0];
  reco::TrackBase::Point pv0_point(pv0.x(), pv0.y(), pv0.z());
  int vertex_index = scoutingPFCandidate.vertex();
  // try using PFCandidate's vertex as referencePoint
  if (vertex_index >= 0) {
      Run3ScoutingVertex pv = scoutingPrimaryVertexCollection[vertex_index];
      reco::TrackBase::Point referencePoint(pv.x(), pv.y(), pv.z());
      // create reco::Track
      reco::Track recoTrack(chi2, ndof, referencePoint, momentum, charge, cov, algo, quality);
      float epsilon = 0.0001;
      if (fabs(recoTrack.dxy(pv0_point) - scoutingPFCandidate.dxy()) < epsilon
          && fabs(recoTrack.dxy(pv0_point)/recoTrack.dxyError() - scoutingPFCandidate.dxysig()) < epsilon
          && fabs(recoTrack.dz(pv0_point) - scoutingPFCandidate.dz()) < epsilon
          && fabs(recoTrack.dz(pv0_point)/recoTrack.dzError() - scoutingPFCandidate.dzsig()) < epsilon) {
          // set quality
          recoTrack.setQualityMask(scoutingPFCandidate.quality());
          return recoTrack;
      }
  }
  // estimate to closest point to PV0
  float vx = pv0.x() - fabs(dxy)*sin(phi);
  float vy = pv0.y() + fabs(dxy)*cos(phi);
  float vz = pv0.z() + dz;
  reco::TrackBase::Point referencePoint(vx, vy, vz);
  // create reco::Track
  reco::Track recoTrack(chi2, ndof, referencePoint, momentum, charge, cov, algo, quality);
  // set quality
  recoTrack.setQualityMask(scoutingPFCandidate.quality());
  return recoTrack;
}

reco::Track createRecoTrack(const Run3ScoutingTrack& scoutingTrack, const Run3ScoutingParticle& scoutingPFCandidate) {
  // first build reco::Track from scoutingTrack
  reco::Track recoTrack = createRecoTrack(scoutingTrack);

  // set quality from scoutingPFCandidate
  recoTrack.setQualityMask(scoutingPFCandidate.quality());

  // build HitPattern
  // createRecoTrack(scoutingTrack) above already filled a HitPattern under the
  // oneLostInnerHit assumption; clear it, otherwise the hits are appended twice
  // and every track carries a spurious missing inner hit.
  recoTrack.resetHitPattern();
  buildHitPattern(scoutingTrack, recoTrack, scoutingPFCandidate);

  return recoTrack;
}

void buildHitPattern(const Run3ScoutingTrack &scoutingTrack, reco::Track &recoTrack, pat::PackedCandidate::LostInnerHits lost_inner_hits, uint16_t first_hit) {
  // build hitPattern by combining information from scoutingTrack and scoutingPFCandidate
  // the following steps are similar to pat::PackedCandidate unpackTrk()
  // https://github.com/cms-sw/cmssw/blob/master/DataFormats/PatCandidates/src/PackedCandidate.cc#L219

  // retrieve information from scoutingTrack
  int number_of_pixel_hits = scoutingTrack.tk_nValidPixelHits();
  int number_of_strip_hits = scoutingTrack.tk_nValidStripHits();
  int number_of_tracker_layers_with_measurement = scoutingTrack.tk_nTrackerLayersWithMeasurement(); // pixel + strip number of layers
  int number_of_hits = number_of_pixel_hits + number_of_strip_hits;

  // pixel has 7 layers: 4 in BPIX + 3 FPIX
  int number_of_pxb_layers = 4;
  int number_of_pxf_layers = 3;
  int number_of_pixel_layers = number_of_pxb_layers + number_of_pxf_layers;
  // we assume the number of pixel layers with measurement is min(number_of_pixel_layers, number_of_layers_with_measurement)
  // in fact, even if we have number of layers with measurement more than number of pixel layers, we can have pixel layers with measurement less than number of pixel layers
  // but we don't have access to this information, so we will make this assumption here
  int number_of_pixel_layers_with_measurement = number_of_tracker_layers_with_measurement > number_of_pixel_layers ? number_of_pixel_layers : number_of_tracker_layers_with_measurement;
  // number of pixel layers with measurement cannot exceed number of pixel hits
  number_of_pixel_layers_with_measurement = number_of_pixel_layers_with_measurement > number_of_pixel_hits ? number_of_pixel_hits : number_of_pixel_layers_with_measurement;
  
  // strip has 22 layers: 4 TIB + 3 TID + 6 TOB + 9 TEC
  int number_of_tib_layers = 4;
  int number_of_tid_layers = 3;
  int number_of_tob_layers = 6;
  int number_of_tec_layers = 9;
  int number_of_strip_layers = number_of_tib_layers + number_of_tob_layers + number_of_tid_layers + number_of_tec_layers;

  // if there are strip hits, number of pixel layers with measurement cannot be the same as tracker layers with measurement
  if (number_of_strip_hits > 0) {
    if ((number_of_tracker_layers_with_measurement > 0) &&
        (number_of_pixel_layers_with_measurement == number_of_tracker_layers_with_measurement)) {

      number_of_pixel_layers_with_measurement--;

      if (number_of_strip_hits > number_of_tib_layers)
        if (number_of_pixel_layers_with_measurement > 0) number_of_pixel_layers_with_measurement--;

      if (number_of_strip_hits > number_of_tid_layers + number_of_tid_layers)
        if (number_of_pixel_layers_with_measurement > 0) number_of_pixel_layers_with_measurement--;

      if (number_of_strip_hits > number_of_tid_layers + number_of_tid_layers + number_of_tec_layers)
        if (number_of_pixel_layers_with_measurement > 0) number_of_pixel_layers_with_measurement--;
    }
  }

  // assume the remaining layers with measuremnet are in strip
  int number_of_strip_layers_with_measurement = number_of_tracker_layers_with_measurement - number_of_pixel_layers_with_measurement;
  // number of strip layers with measurement cannot exceed number of strip layers
  // in fact, this it exceeds, we should throw error
  number_of_strip_layers_with_measurement = number_of_strip_layers_with_measurement > number_of_strip_layers ? number_of_strip_layers : number_of_strip_layers_with_measurement;
  // number of strip layers with measurement cannot exceed number of strip hits
  number_of_strip_layers_with_measurement = number_of_strip_layers_with_measurement > number_of_strip_hits ? number_of_strip_hits : number_of_strip_layers_with_measurement;

  int i = 0;
  
  if (first_hit == 0) {
      if (lost_inner_hits == pat::PackedCandidate::validHitInFirstPixelBarrelLayer) {
          recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, 1, 0, TrackingRecHit::valid);
          i = 1;
      }
  } else {
      recoTrack.appendHitPattern(first_hit, TrackingRecHit::valid);
      if (reco::HitPattern::pixelHitFilter(first_hit)) {
          i = 1;
      }
  }

  // add hits to match the number of layers and validHitInFirstPixelBarrelLayer
  if (lost_inner_hits == pat::PackedCandidate::validHitInFirstPixelBarrelLayer) {
      for (; i < number_of_pixel_layers_with_measurement; i++) {
          if (i <= 3) {
              recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, i + 1, 0, TrackingRecHit::valid);
          } else {
              recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelEndcap, i - 3, 0, TrackingRecHit::valid);
          }
      }
  } else {
      int i_offset = 0;
      if (first_hit != 0 && reco::HitPattern::pixelHitFilter(first_hit)) {
          i_offset = reco::HitPattern::getLayer(first_hit);
          if (reco::HitPattern::getSubStructure(first_hit) == PixelSubdetector::PixelEndcap) {
              i_offset += 3;
          }
      } else {
          i_offset = 1;
      }
      for (; i < number_of_pixel_layers_with_measurement; i++) {
          if (i + i_offset <= 2) {
              recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, i + i_offset + 1, 0, TrackingRecHit::valid);
          } else {
              recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelEndcap, i + i_offset + 1 - 3, 0, TrackingRecHit::valid);
          }
      }
  }

  // add extra hits (overlaps, etc), all on the first layer with a hit
  // to avoid increasing the layer count
  for (; i < number_of_pixel_hits; i++) {
      if (first_hit != 0 && reco::HitPattern::pixelHitFilter(first_hit)) {
          recoTrack.appendTrackerHitPattern(reco::HitPattern::getSubStructure(first_hit), reco::HitPattern::getLayer(first_hit), 0, TrackingRecHit::valid);
      } else {
          recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, lost_inner_hits == pat::PackedCandidate::validHitInFirstPixelBarrelLayer ? 1 : 2, 0, TrackingRecHit::valid);
      }
  }

  // now start adding strip layers, putting one hit on each layer
  // we don't know what the layers where, so we just start with 4 TIB, then 3 TID, then 6 TOB, and then 9 TEC
  // note the comment in PackedCandidate is incorrect
  if (first_hit != 0 && reco::HitPattern::stripHitFilter(first_hit)) {
      i += 1;
  }
  int sl_offset = 0;
  if (first_hit != 0 && reco::HitPattern::stripHitFilter(first_hit)) {
      sl_offset = reco::HitPattern::stripHitFilter(first_hit) - 1;
      if (reco::HitPattern::getSubStructure(first_hit) == StripSubdetector::TID)
          sl_offset += 4;
      if (reco::HitPattern::getSubStructure(first_hit) == StripSubdetector::TOB)
          sl_offset += 7;
      if (reco::HitPattern::getSubStructure(first_hit) == StripSubdetector::TEC)
          sl_offset += 13;
  }

  for (int sl = sl_offset; sl < number_of_strip_layers_with_measurement + sl_offset; sl++, i++) {
      if (sl < 4) {
          recoTrack.appendTrackerHitPattern(StripSubdetector::TIB, sl + 1, 1, TrackingRecHit::valid);
      } else if (sl < 4 + 3) {
          recoTrack.appendTrackerHitPattern(StripSubdetector::TID, (sl - 4) + 1, 1, TrackingRecHit::valid);
      } else if (sl < 7 + 6) {
          recoTrack.appendTrackerHitPattern(StripSubdetector::TOB, (sl - 7) + 1, 1, TrackingRecHit::valid);
      } else if (sl < 13 + 9) {
          recoTrack.appendTrackerHitPattern(StripSubdetector::TEC, (sl - 13) + 1, 1, TrackingRecHit::valid);
      } else {
          break;
      }
  }

  for (; i < number_of_hits; i++) {
      if (reco::HitPattern::stripHitFilter(first_hit)) {
          recoTrack.appendTrackerHitPattern(reco::HitPattern::getSubStructure(first_hit), reco::HitPattern::getLayer(first_hit), 1, TrackingRecHit::valid);
      } else {
          recoTrack.appendTrackerHitPattern(StripSubdetector::TIB, 1, 1, TrackingRecHit::valid);
      }
  }

  switch (lost_inner_hits) {
      case pat::PackedCandidate::validHitInFirstPixelBarrelLayer:
          break;
      case pat::PackedCandidate::noLostInnerHits:
          break;
      case pat::PackedCandidate::oneLostInnerHit:
          recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, 1, 0, TrackingRecHit::missing_inner);
          break;
      case pat::PackedCandidate::moreLostInnerHits:
          recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, 1, 0, TrackingRecHit::missing_inner);
          recoTrack.appendTrackerHitPattern(PixelSubdetector::PixelBarrel, 2, 0, TrackingRecHit::missing_inner);
          break;
  };

  //std::cout << "pixel hits expected: " << number_of_pixel_hits << " get: " << recoTrack.hitPattern().numberOfValidPixelHits() << " strip hits expected: " << number_of_strip_hits << " get: " << recoTrack.hitPattern().numberOfValidStripHits();
  //std::cout << " layers with measurement expect: " << number_of_tracker_layers_with_measurement << " get: " << recoTrack.hitPattern().trackerLayersWithMeasurement() << std::endl;
}

void buildHitPattern(const Run3ScoutingTrack &scoutingTrack, reco::Track &recoTrack) {
  // assume oneLostInnerHit and first_hit = 0 since scouting track did not save hitPattern
  buildHitPattern(scoutingTrack, recoTrack, pat::PackedCandidate::oneLostInnerHit, /*first_hit*/0);
}

void buildHitPattern(const Run3ScoutingTrack &scoutingTrack, reco::Track &recoTrack, const Run3ScoutingParticle &scoutingPFCandidate) {
  // assume first_hit = 0 since scouting track did not save hitPattern
  buildHitPattern(scoutingTrack, recoTrack, static_cast<pat::PackedCandidate::LostInnerHits>(static_cast<int8_t>(scoutingPFCandidate.lostInnerHits())), /*first_hit*/0);
}

reco::Track createRecoTrack(const Run3ScoutingMuon& scoutingMuon) {
  // fill chi2, ndof
  float chi2 = scoutingMuon.trk_chi2();
  float ndof = scoutingMuon.trk_ndof();

  // fill reference point
  reco::TrackBase::Point referencePoint(scoutingMuon.trk_vx(), scoutingMuon.trk_vy(), scoutingMuon.trk_vz());
 
  // fill (3D) momentum 
  reco::TrackBase::Vector momentum(math::RhoEtaPhiVector(scoutingMuon.trk_pt(), scoutingMuon.trk_eta(), scoutingMuon.trk_phi()));
  
  // fill charge 
  int charge = scoutingMuon.charge();
  
  // fill 5D curvilinear covariance matrix
  reco::TrackBase::CovarianceMatrix cov;
  constexpr int i_qoverp = reco::TrackBase::i_qoverp;
  constexpr int i_lambda = reco::TrackBase::i_lambda;
  constexpr int i_phi = reco::TrackBase::i_phi;
  constexpr int i_dxy = reco::TrackBase::i_dxy;
  constexpr int i_dsz = reco::TrackBase::i_dsz;

  cov(i_qoverp, i_qoverp) = scoutingMuon.trk_qoverpError() * scoutingMuon.trk_qoverpError();
  cov(i_qoverp, i_lambda) = scoutingMuon.trk_qoverp_lambda_cov();
  cov(i_qoverp, i_phi) = scoutingMuon.trk_qoverp_phi_cov();
  cov(i_qoverp, i_dxy) = scoutingMuon.trk_qoverp_dxy_cov();
  cov(i_qoverp, i_dsz) = scoutingMuon.trk_qoverp_dsz_cov();
  cov(i_lambda, i_lambda) = scoutingMuon.trk_lambdaError() * scoutingMuon.trk_lambdaError();
  cov(i_lambda, i_phi) = scoutingMuon.trk_lambda_phi_cov();
  cov(i_lambda, i_dxy) = scoutingMuon.trk_lambda_dxy_cov();
  cov(i_lambda, i_dsz) = scoutingMuon.trk_lambda_dsz_cov();
  cov(i_phi, i_phi) = scoutingMuon.trk_phiError() * scoutingMuon.trk_phiError();
  cov(i_phi, i_dxy) = scoutingMuon.trk_phi_dxy_cov();
  cov(i_phi, i_dsz) = scoutingMuon.trk_phi_dsz_cov();
  cov(i_dxy, i_dxy) = scoutingMuon.trk_dxyError() * scoutingMuon.trk_dxyError();
  cov(i_dxy, i_dsz) = scoutingMuon.trk_dxy_dsz_cov();
  cov(i_dsz, i_dsz) = scoutingMuon.trk_dszError() * scoutingMuon.trk_dszError();

  reco::TrackBase::TrackAlgorithm algo(reco::TrackBase::undefAlgorithm); // undefined
  reco::TrackBase::TrackQuality quality(reco::TrackBase::confirmed); // confirmed
  
  // the rests are default: t0 = 0, beta = 0, covt0t0 = -1, covbetabeta = -1
  
  reco::Track recoTrack(chi2, ndof, referencePoint, momentum, charge, cov, algo, quality);
  
  // set hit pattern
  //recoTrack.setHitPattern(reco::HitPattern(scoutingMuon.trk_hitPattern()));

  return recoTrack;
}

/**********/
/* Vertex */
/**********/

reco::Vertex createRecoVertex(const Run3ScoutingVertex& scoutingVertex) {
  // fill point coordinate
  reco::Vertex::Point point(scoutingVertex.x(), scoutingVertex.y(), scoutingVertex.z());

  // fill error
  std::vector<float> error_vec(6);
  error_vec[0] = scoutingVertex.xError() * scoutingVertex.xError(); // cov(0, 0)
  error_vec[1] = 0; // cov(0, 1)
  error_vec[2] = 0; // cov(0, 2)
  error_vec[3] = scoutingVertex.yError() * scoutingVertex.yError(); // cov(1, 1)
  error_vec[4] = 0; // cov(1, 2)
  error_vec[5] = scoutingVertex.zError() * scoutingVertex.zError(); // cov(2, 2)

  // off-diagonal errors are added in the begining of 2024
  // see https://github.com/cms-sw/cmssw/pull/43758
  // is try-catch needed?
  try {
    error_vec[1] = scoutingVertex.xyCov();
    error_vec[2] = scoutingVertex.xzCov();
    error_vec[4] = scoutingVertex.yzCov();
  }
  catch (...) { // do nothing
  }

  reco::Vertex::Error error(error_vec.begin(), error_vec.end());

  return scoutingVertex.isValidVtx() ? reco::Vertex(point, error, scoutingVertex.chi2(), scoutingVertex.ndof(), scoutingVertex.tracksSize()) : reco::Vertex(point, error);
}

/**************/
/* CaloRecHit */
/**************/
EcalRecHit createEBRecHit(const Run3ScoutingEBRecHit& scoutingEBRecHit) {
  return EcalRecHit(DetId(scoutingEBRecHit.detId()), scoutingEBRecHit.energy(), scoutingEBRecHit.time(), 0 /*extra*/, scoutingEBRecHit.flags());
}

reco::PFRecHit createRecoPFRecHit(const Run3ScoutingEBRecHit& scoutingEBRecHit, const CaloGeometry& caloGeometry) { 
  unsigned int detId = scoutingEBRecHit.detId();
  reco::PFRecHit recoPFRecHit(
      (caloGeometry.getSubdetectorGeometry(DetId::Ecal, EcalSubdetector::EcalBarrel))->getGeometry(detId),
      detId,
      PFLayer::ECAL_BARREL,
      scoutingEBRecHit.energy(),
      scoutingEBRecHit.flags()
      );
  recoPFRecHit.setTime(scoutingEBRecHit.time());
  return recoPFRecHit;
}

EcalRecHit createEERecHit(const Run3ScoutingEERecHit& scoutingEERecHit) {
  return EcalRecHit(DetId(scoutingEERecHit.detId()), scoutingEERecHit.energy(), scoutingEERecHit.time());
}

reco::PFRecHit createRecoPFRecHit(const Run3ScoutingEERecHit& scoutingEERecHit, const CaloGeometry& caloGeometry) { 
  unsigned int detId = scoutingEERecHit.detId();
  reco::PFRecHit recoPFRecHit(
      (caloGeometry.getSubdetectorGeometry(DetId::Ecal, EcalSubdetector::EcalEndcap))->getGeometry(detId),
      detId,
      PFLayer::ECAL_BARREL,
      scoutingEERecHit.energy()
      );
  recoPFRecHit.setTime(scoutingEERecHit.time());
  return recoPFRecHit;
}

HBHERecHit createHBHERecHit(const Run3ScoutingHBHERecHit& scoutingHBHERecHit) {
  return HBHERecHit(HcalDetId(scoutingHBHERecHit.detId()), scoutingHBHERecHit.energy(), 0);
}

reco::PFRecHit createRecoPFRecHit(const Run3ScoutingHBHERecHit& scoutingHBHERecHit, const CaloGeometry& caloGeometry) {
  unsigned int detId = scoutingHBHERecHit.detId();
  auto hcalDetId = HcalDetId(detId);
  auto subdet = hcalDetId.subdet();

  if (subdet == HcalSubdetector::HcalBarrel) { // HB
    reco::PFRecHit recoPFRecHit(
        (caloGeometry.getSubdetectorGeometry(DetId::Hcal, HcalSubdetector::HcalBarrel))->getGeometry(detId),
        detId,
        PFLayer::HCAL_BARREL1,
        scoutingHBHERecHit.energy()
        );
    recoPFRecHit.setDepth(hcalDetId.depth());
    return recoPFRecHit;
  } else if (subdet == HcalSubdetector::HcalEndcap) { // HE
    reco::PFRecHit recoPFRecHit(
        (caloGeometry.getSubdetectorGeometry(DetId::Hcal, HcalSubdetector::HcalEndcap))->getGeometry(detId),
        detId,
        PFLayer::HCAL_ENDCAP,
        scoutingHBHERecHit.energy()
        );
    recoPFRecHit.setDepth(hcalDetId.depth());
    return recoPFRecHit;
  } else {
    throw cms::Exception("CreateRecoPFRecHit") << "CreateRecoPFRecHit from Run3ScoutingHBHERecHit receives invalid detId for HB or HE";
  }
}

