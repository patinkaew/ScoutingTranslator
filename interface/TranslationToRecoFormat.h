#ifndef PhysicsTools_ScoutingTranslator_TranslationToRecoFormat_h
#define PhysicsTools_ScoutingTranslator_TranslationToRecoFormat_h

#include "DataFormats/Scouting/interface/Run3ScoutingMuon.h"
#include "DataFormats/Scouting/interface/Run3ScoutingParticle.h"
#include "DataFormats/Scouting/interface/Run3ScoutingPFJet.h"
#include "DataFormats/Scouting/interface/Run3ScoutingElectron.h"
#include "DataFormats/Scouting/interface/Run3ScoutingPhoton.h"
#include "DataFormats/Scouting/interface/Run3ScoutingTrack.h"
#include "DataFormats/Scouting/interface/Run3ScoutingVertex.h"
#include "DataFormats/Scouting/interface/Run3ScoutingHBHERecHit.h"
#include "DataFormats/Scouting/interface/Run3ScoutingEBRecHit.h"
#include "DataFormats/Scouting/interface/Run3ScoutingEERecHit.h"

#include "DataFormats/Candidate/interface/Candidate.h"
#include "DataFormats/MuonReco/interface/Muon.h"
#include "DataFormats/ParticleFlowCandidate/interface/PFCandidate.h"
#include "DataFormats/JetReco/interface/PFJet.h"
#include "DataFormats/METReco/interface/PFMET.h"
#include "DataFormats/CaloRecHit/interface/CaloCluster.h"
#include "DataFormats/EgammaReco/interface/SuperCluster.h"
#include "DataFormats/EgammaCandidates/interface/GsfElectronCore.h"
#include "DataFormats/EgammaCandidates/interface/GsfElectron.h"
#include "DataFormats/EgammaCandidates/interface/PhotonCore.h"
#include "DataFormats/EgammaCandidates/interface/Photon.h"
#include "DataFormats/TrackReco/interface/Track.h"
#include "DataFormats/VertexReco/interface/Vertex.h"
#include "DataFormats/DetId/interface/DetId.h"
#include "DataFormats/HcalDetId/interface/HcalSubdetector.h"
#include "DataFormats/HcalDetId/interface/HcalDetId.h"
#include "DataFormats/HcalRecHit/interface/HBHERecHit.h"
#include "DataFormats/EcalRecHit/interface/EcalRecHit.h"
#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/CaloGeometry/interface/CaloSubdetectorGeometry.h"
#include "DataFormats/ParticleFlowReco/interface/PFRecHit.h"

#include "SimGeneral/HepPDTRecord/interface/ParticleDataTable.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/SiPixelDetId/interface/PixelSubdetector.h"
#include "DataFormats/SiStripDetId/interface/StripSubdetector.h"
#include "DataFormats/TrackingRecHit/interface/TrackingRecHit.h"

/* Muon */
reco::Muon createRecoMuon(const Run3ScoutingMuon&);

/* PFCandidate */
reco::PFCandidate createRecoPFCandidate(const Run3ScoutingParticle&, const HepPDT::ParticleDataTable* = nullptr);

/* Jet */
reco::PFJet createRecoPFJet(const Run3ScoutingPFJet&);

/* MET */
reco::PFMET createRecoPFMET(const double&, const double&);

/* Electron */
reco::CaloCluster createSeedRecoCaloCluster(const Run3ScoutingElectron&);
reco::SuperCluster createRecoSuperCluster(const Run3ScoutingElectron&);
reco::GsfTrack createRecoGsfTrack(const Run3ScoutingElectron&, const unsigned int);
reco::GsfElectron createRecoGsfElectron(const Run3ScoutingElectron&);

/* Photon */
reco::CaloCluster createSeedRecoCaloCluster(const Run3ScoutingPhoton&);
reco::SuperCluster createRecoSuperCluster(const Run3ScoutingPhoton&);
reco::Photon createRecoPhoton(const Run3ScoutingPhoton&);

/* Track */
// create reco::Track from Run3ScoutingTrack
reco::Track createRecoTrack(const Run3ScoutingTrack&);
// create reco::Track from track information in Run3ScoutingParticle and Run3ScoutingVertex (PrimaryVertex)
reco::Track createRecoTrack(const Run3ScoutingParticle&, const Run3ScoutingVertexCollection&);
// create reco::Track from combining information in Run3ScoutingTrack and Run3ScoutingParticle
reco::Track createRecoTrack(const Run3ScoutingTrack&, const Run3ScoutingParticle&);
// create reco::Track from track information in Run3ScoutingMuon
reco::Track createRecoTrack(const Run3ScoutingMuon&);
// build hitPattern
void buildHitPattern(const Run3ScoutingTrack&, reco::Track&, pat::PackedCandidate::LostInnerHits, uint16_t);
// build hitPattern with information from Run3ScoutingTrack alone
void buildHitPattern(const Run3ScoutingTrack&, reco::Track&);
// build hitPattern combing information from Run3ScoutingTrack and Run3ScoutingParticle
void buildHitPattern(const Run3ScoutingTrack&, reco::Track&, const Run3ScoutingParticle&);

/* Vertex */
reco::Vertex createRecoVertex(const Run3ScoutingVertex&);

/* CaloRecHit */
HBHERecHit createHBHERecHit(const Run3ScoutingHBHERecHit&);
reco::PFRecHit createRecoPFRecHit(const Run3ScoutingHBHERecHit&, const CaloGeometry&);

EcalRecHit createEBRecHit(const Run3ScoutingEBRecHit&);
reco::PFRecHit createRecoPFRecHit(const Run3ScoutingEBRecHit&, const CaloGeometry&);

EcalRecHit createEERecHit(const Run3ScoutingEERecHit&);
reco::PFRecHit createRecoPFRecHit(const Run3ScoutingEERecHit&, const CaloGeometry&);

#endif // PhysicsTools_Scouting_TranslationToRecoFormat_h
