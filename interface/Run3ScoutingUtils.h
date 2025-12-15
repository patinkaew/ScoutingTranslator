#ifndef PhysicsTools_ScoutingTranslator_Run3ScoutingUtils_h
#define PhysicsTools_ScoutingTranslator_Run3ScoutingUtils_h

#include "DataFormats/Scouting/interface/Run3ScoutingParticle.h"

namespace hltScoutingRun3 {
  // check if Run3ScoutingParticle has associated track
  bool hasTrack(const Run3ScoutingParticle &scoutingPFCandidate);

} // namespace hltScoutingRun3

#endif // PhysicsTools_ScoutingTranslator_Run3ScoutingUtils_h
