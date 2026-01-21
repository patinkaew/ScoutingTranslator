#ifndef PhysicsTools_ScoutingTranslator_TranslationToPatFormat_h
#define PhysicsTools_ScoutingTranslator_TranslationPatFormat_h

#include "DataFormats/Scouting/interface/Run3ScoutingMuon.h"
//#include "DataFormats/Scouting/interface/Run3ScoutingPFJet.h"
//#include "DataFormats/Scouting/interface/Run3ScoutingParticle.h"
//#include "DataFormats/Scouting/interface/Run3ScoutingElectron.h"
#include "DataFormats/Scouting/interface/Run3ScoutingPhoton.h"

#include "DataFormats/Candidate/interface/LeafCandidate.h"
#include "DataFormats/PatCandidates/interface/PATObject.h"
#include "DataFormats/PatCandidates/interface/Particle.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/PFParticle.h"
#include "DataFormats/PatCandidates/interface/Jet.h"
#include "DataFormats/PatCandidates/interface/Electron.h"
#include "DataFormats/PatCandidates/interface/Photon.h"

#include "DataFormats/EgammaCandidates/interface/GsfElectronCoreFwd.h"
#include "DataFormats/EgammaReco/interface/SuperClusterFwd.h"
#include "DataFormats/EgammaCandidates/interface/PhotonCoreFwd.h"

#include "PhysicsTools/ScoutingTranslator/interface/TranslationToRecoFormat.h"

/* Muon */
reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingMuon&);
pat::Particle createPatParticle(const Run3ScoutingMuon&);
pat::Muon createPatMuon(const Run3ScoutingMuon&);

/* PFCandidate */
//pat::PFParticle createPatPFParticle(const Run3ScoutingParticle&);

/* Jet */
pat::Jet createPatJet(const Run3ScoutingPFJet&);

/* MET */

/* Electron */
reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingElectron&);
pat::Particle createPatParticle(const Run3ScoutingElectron&);
pat::Electron createPatElectron(const Run3ScoutingElectron&, const int = -1, const bool = false);

/* Photon */
reco::LeafCandidate createRecoLeafCandidate(const Run3ScoutingPhoton&);
pat::Particle createPatParticle(const Run3ScoutingPhoton&);
pat::Photon createPatPhoton(const Run3ScoutingPhoton&, const bool = false);

#endif // PhysicsTools_ScoutingTranslator_TranslationToPatFormat_h
