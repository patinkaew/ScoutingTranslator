import FWCore.ParameterSet.Config as cms

from PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff import recoScoutingPFJet

from PhysicsTools.PatAlgos.recoLayer0.jetCorrFactors_cfi import *
scoutingPFJetCorrFactors = patJetCorrFactors.clone(
    src = "recoScoutingPFJet",
    levels = cms.vstring(
        "L1FastJet",
        "L2Relative",
        "L3Absolute",
        "L2L3Residual"),
    payload = cms.string("AK4PFHLT"),
    primaryVertices = cms.InputTag("recoScoutingPrimaryVertex"),
    rho = cms.InputTag("hltScoutingPFPacker:rho"),
)

from PhysicsTools.PatAlgos.mcMatchLayer0.jetMatch_cfi import patJetGenJetMatch, patJetPartonMatch
scoutingPFJetGenJetMatch = patJetGenJetMatch.clone(
    src = cms.InputTag("recoScoutingPFJet"),
    matched = cms.InputTag("slimmedGenJets"),
    maxDeltaR = cms.double(0.4),
    resolveByMatchQuality = cms.bool(True)
)

scoutingPFJetGenPartonMatch = patJetPartonMatch.clone(
    src = cms.InputTag("recoScoutingPFJet"),
    matched = cms.InputTag("prunedGenParticles"),
)

# convert to PAT
from PhysicsTools.PatAlgos.producersLayer1.jetProducer_cfi import _patJets
patScoutingPFJet = _patJets.clone(
    jetSource = "recoScoutingPFJet",
    addJetCorrFactors = True,
    jetCorrFactorsSource = [
        "scoutingPFJetCorrFactors",
        ],
    addBTagInfo = False,
    addDiscriminators = False,
    discriminatorSources = [],
    addAssociatedTracks = False,
    addJetCharge = False,
    jetChargeSource = "",
    addGenPartonMatch = True,
    embedGenPartonMatch = True,
    genPartonMatch = cms.InputTag("scoutingPFJetGenPartonMatch"),
    addGenJetMatch = True,
    embedGenJetMatch = True,
    genJetMatch = cms.InputTag("scoutingPFJetGenJetMatch"),
    getJetMCFlavour = False,
    useLegacyJetMCFlavour = False,
    addJetFlavourInfo = False,
    JetFlavourInfoSource = cms.InputTag(""),
)

from PhysicsTools.NanoAOD.common_cff import *
from PhysicsTools.ScoutingTranslator.common_cff import PFJetVariables
from PhysicsTools.NanoAOD.simplePATJetFlatTableProducer_cfi import simplePATJetFlatTableProducer
scoutingPFJet2Table = simplePATJetFlatTableProducer.clone(
    src = cms.InputTag("patScoutingPFJet"),
    name = cms.string("ScoutingPFJet2"),
    doc = cms.string(""),
    variables = cms.PSet(
        PFJetVariables,
        rawFactor = Var("1.-jecFactor('Uncorrected')", float, doc="1 - Factor to get back to raw pT", precision=10),
    ),
    externalVariables = cms.PSet(),
)

scoutingPFJet2MCTable = simplePATJetFlatTableProducer.clone(
    src = scoutingPFJet2Table.src,
    name = scoutingPFJet2Table.name,
    cut = scoutingPFJet2Table.cut,
    extension = cms.bool(True),
    variables = cms.PSet(
        # cut should follow genJetTable.cut
        genJetIdx = Var("?genJetFwdRef().backRef().isNonnull() && genJetFwdRef().backRef().pt() > 10.?genJetFwdRef().backRef().key():-1", "int16", doc="index of matched gen jet"),
    )
)

scoutingPFJet2Task = cms.Task(
    recoScoutingPFJet, # reco-ify
    scoutingPFJetCorrFactors, # JEC
    patScoutingPFJet # pat-ify
)
scoutingPFJet2TableTask = cms.Task(scoutingPFJet2Task, scoutingPFJet2Table)

scoutingPFJet2MCTask = cms.Task(
    scoutingPFJetGenJetMatch, scoutingPFJetGenPartonMatch, # gen matching
)
scoutingPFJet2MCTableTask = cms.Task(scoutingPFJet2MCTask, scoutingPFJet2MCTable)
