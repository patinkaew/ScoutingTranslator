#include "PhysicsTools/ScoutingTranslator/interface/Run3ScoutingUtils.h"

namespace hltScoutingRun3 {

  bool hasTrack(const Run3ScoutingParticle &scoutingPFCandidate) {
      // retrive pdgId
      int pdgId = scoutingPFCandidate.pdgId();
      // no track for photon(22), neutral hadron(130), h_HF (1), egamma_HF (2), X(0)
      // see https://github.com/cms-sw/cmssw/blob/master/DataFormats/ParticleFlowCandidate/src/PFCandidate.cc#L231-L276
      if (pdgId == 22 || pdgId == 130 || pdgId == 1 || pdgId == 2 || pdgId == 0)
          return false;
  
      if (scoutingPFCandidate.normchi2() >= 999) // 999
          return false;
  
      return true;
  }

} // namespace hltScoutingRun3
