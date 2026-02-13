import FWCore.ParameterSet.Config as cms

########
# Muon #
########
patScoutingMuonNoVtx = cms.EDProducer("SimpleRun3ScoutingMuon2PatMuonProducer",
    src = cms.InputTag("hltScoutingMuonPackerNoVtx")
)

patScoutingMuonVtx = cms.EDProducer("SimpleRun3ScoutingMuon2PatMuonProducer",
    src = cms.InputTag("hltScoutingMuonPackerVtx")
)

###############
# PFCandidate #
###############
scoutingParticleMatchTrackIndex = cms.EDProducer("Run3ScoutingParticleMatchTrackIndexProducer",
    particle = cms.InputTag("hltScoutingPFPacker"),
    track = cms.InputTag("hltScoutingTrackPacker"),
    useIP = cms.bool(False),
    sortBeforeMatch = cms.bool(True),
    uniqueMatch = cms.bool(True)
)

recoScoutingPFCandidate = cms.EDProducer("Run3ScoutingParticle2RecoPFCandidateProducer",
    particle = cms.InputTag("hltScoutingPFPacker"),
    track = cms.InputTag("hltScoutingTrackPacker"),
    matchTrackIndex = cms.InputTag("scoutingParticleMatchTrackIndex"),
    primaryVertex = cms.InputTag(""),
)

#########
# PFJet #
#########
recoScoutingPFJet = cms.EDProducer("SimpleRun3ScoutingPFJet2RecoPFJetProducer",
    src = cms.InputTag("hltScoutingPFPacker"),
)

#########
# Track #
#########
recoScoutingTrack = cms.EDProducer("SimpleRun3ScoutingTrack2RecoTrackProducer",
    src = cms.InputTag("hltScoutingTrackPacker"),
)

scoutingLostTrack = cms.EDProducer("Run3ScoutingLostTrackProducer",
    particle = cms.InputTag("hltScoutingPFPacker"),
    track = cms.InputTag("hltScoutingTrackPacker"),
    matchTrackIndex = cms.InputTag("scoutingParticleMatchTrackIndex"),
)

recoScoutingLostTrack = cms.EDProducer("SimpleRun3ScoutingTrack2RecoTrackProducer",
    src = cms.InputTag("hltScoutingTrackPacker")
)

recoScoutingTrackMerged = cms.EDProducer("CandMerger",
    src = cms.VInputTag("recoScoutingPFCandidate:track", "recoScoutingLostTrack")
)

##########
# Vertex #
##########
recoScoutingPrimaryVertex = cms.EDProducer("SimpleRun3ScoutingVertex2RecoVertexProducer",
    src = cms.InputTag("hltScoutingPrimaryVertexPacker", "primaryVtx"),
)

scoutingTranslationTask = cms.Task(
    #Muon
    patScoutingMuonNoVtx,
    patScoutingMuonVtx,
    # PFCandidate
    scoutingParticleMatchTrackIndex,
    recoScoutingPFCandidate,
    # PFJet
    recoScoutingPFJet,
    # Track
    recoScoutingTrack,
    scoutingLostTrack,
    recoScoutingLostTrack,
    recoScoutingTrackMerged,
    # Vertex
    recoScoutingPrimaryVertex,
)
