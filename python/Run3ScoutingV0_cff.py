import FWCore.ParameterSet.Config as cms
from PhysicsTools.NanoAOD.common_cff import *

from RecoVertex.V0Producer.generalV0Candidates_cfi import generalV0Candidates
scoutingV0Candidates = generalV0Candidates.clone(
    beamSpot = cms.InputTag("onlineBeamSpot"),
    vertices = cms.InputTag("recoScoutingPrimaryVertex"),
    trackRecoAlgorithm = cms.InputTag("recoScoutingTrack"),
    innerHitPosCut = cms.double(-1) # disable, default is 4
)

scoutingKshortTable = cms.EDProducer("SimpleVertexCompositeCandidateFlatTableProducer",
    src = cms.InputTag("scoutingV0Candidates", "Kshort"),
    cut = cms.string(""),
    name = cms.string("ScoutingKshort"),
    doc = cms.string("Scouting K0short information"),
    singleton = cms.bool(False),
    extension = cms.bool(False),
    variables = cms.PSet(
        CandVars,
    )
)

scoutingLambdaTable = scoutingKshortTable.clone(
    src = cms.InputTag("scoutingV0Candidates", "Lambda"),
    name = cms.string("ScoutingLambda"),
    doc = cms.string("Scouting Lambda0 information"),
)

scoutingV0Task = cms.Task(scoutingV0Candidates)
scoutingV0TableTask = cms.Task(scoutingV0Task, scoutingKshortTable, scoutingLambdaTable)
