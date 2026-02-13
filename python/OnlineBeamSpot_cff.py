import FWCore.ParameterSet.Config as cms

# from hltOnlineBeamSpot in HLT menu
onlineBeamSpot = cms.EDProducer("BeamSpotOnlineProducer",
    beamMode = cms.untracked.uint32(11),
    changeToCMSCoordinates = cms.bool(False),
    gtEvmLabel = cms.InputTag(""),
    maxRadius = cms.double(2.0),
    maxZ = cms.double(40.0),
    setSigmaZ = cms.double(0.0),
    sigmaXYThreshold = cms.double(4.0),
    sigmaZThreshold = cms.double(2.0),
    src = cms.InputTag(""),
    timeThreshold = cms.int32(48),
    useBSOnlineRecords = cms.bool(True)
)

from PhysicsTools.NanoAOD.globals_cff import beamSpotTable
onlineBeamSpotTable = beamSpotTable.clone(
    src = cms.InputTag("onlineBeamSpot"),
    name = cms.string("OnlineBeamSpot"),
    doc = cms.string("Online reconstructed BeamSpot"),
)

onlineBeamSpotTask = cms.Task(onlineBeamSpot)
onlineBeamSpotTableTask = cms.Task(onlineBeamSpotTask, onlineBeamSpotTable)
