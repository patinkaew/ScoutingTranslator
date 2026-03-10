import FWCore.ParameterSet.Config as cms
from RecoJets.JetProducers.ak4PFJets_cfi import ak4PFJets

recoScoutingFatPFJetRecluster = ak4PFJets.clone(
    src = ("scoutingPFCandidate"),
    rParam   = 0.8,
    jetPtMin = 170.0,
)

from PhysicsTools.PatAlgos.recoLayer0.jetCorrFactors_cfi import *
scoutingFatPFJetReclusterCorrFactors = patJetCorrFactors.clone(
    src = "recoScoutingFatPFJetRecluster",
    levels = cms.vstring(
        "L1FastJet",
        "L2Relative",
        "L3Absolute",
        "L2L3Residual"),
    payload = cms.string("AK8PFHLT"),
    primaryVertices = cms.InputTag("recoScoutingPrimaryVertex"),
    rho = cms.InputTag("hltScoutingPFPacker:rho"),
)

from RecoJets.JetAssociationProducers.ak4JTA_cff import ak4JetTracksAssociatorAtVertex
scoutingFatPFJetReclusterTracksAssociatorAtVertex = ak4JetTracksAssociatorAtVertex.clone(
    jets = cms.InputTag("recoScoutingFatPFJetRecluster"),
    coneSize = cms.double(0.4),
    tracks = cms.InputTag("recoScoutingTrack"),
    pvSrc = cms.InputTag("scoutingVerticesPF"),
)

from PhysicsTools.PatAlgos.recoLayer0.jetTracksCharge_cff import patJetCharge
scoutingFatPFJetReclusterCharge = patJetCharge.clone(
    src = cms.InputTag("scoutingFatPFJetReclusterTracksAssociatorAtVertex"),
)

scoutingFatPFJetReclusterPrimaryVertexAssociation = cms.EDProducer("PFCandidatePrimaryVertexSorter",
    assignment = cms.PSet(
        DzCutForChargedFromPUVtxs = cms.double(0.2),
        EtaMinUseDz = cms.double(-1.0),
        NumOfPUVtxsForCharged = cms.uint32(0),
        OnlyUseFirstDz = cms.bool(False),
        PtMaxCharged = cms.double(-1.0),
        maxDistanceToJetAxis = cms.double(0.07),
        maxDtSigForPrimaryAssignment = cms.double(3.0),
        maxDxyForJetAxisAssigment = cms.double(0.1),
        maxDxyForNotReconstructedPrimary = cms.double(0.01),
        maxDxySigForNotReconstructedPrimary = cms.double(2.0),
        maxDzErrorForPrimaryAssignment = cms.double(0.05),
        maxDzForJetAxisAssigment = cms.double(0.1),
        maxDzForPrimaryAssignment = cms.double(0.1),
        maxDzSigForPrimaryAssignment = cms.double(5.0),
        maxJetDeltaR = cms.double(0.5),
        minJetPt = cms.double(5.0), # lower from 25.0
        preferHighRanked = cms.bool(False),
        useTiming = cms.bool(False),
        useVertexFit = cms.bool(True)
    ),
    jets = cms.InputTag("recoScoutingFatPFJetRecluster"),
    particles = cms.InputTag("recoScoutingPFCandidate"),
    produceAssociationToOriginalVertices = cms.bool(True),
    produceNoPileUpCollection = cms.bool(False),
    producePileUpCollection = cms.bool(False),
    produceSortedVertices = cms.bool(False),
    qualityForPrimary = cms.int32(2),
    sorting = cms.PSet(

    ),
    usePVMET = cms.bool(True),
    vertices = cms.InputTag("scoutingVerticesPFFilter")
)

scoutingFatPFJetReclusterHLTParticleNetJetTagsInfosAK8 = cms.EDProducer("DeepBoostedJetTagInfoProducer",
    covariancePackingSchemas = cms.vint32(8, 264, 520, 776, 0),
    covarianceVersion = cms.int32(1),
    dxy_value_map = cms.InputTag(""),
    dxysig_value_map = cms.InputTag(""),
    dz_value_map = cms.InputTag(""),
    dzsig_value_map = cms.InputTag(""),
    flip_ip_sign = cms.bool(False),
    include_neutrals = cms.bool(True),
    jet_radius = cms.double(0.8),
    jets = cms.InputTag("recoScoutingFatPFJetRecluster"),
    lostInnerHits_value_map = cms.InputTag(""),
    max_jet_eta = cms.double(2.5),
    min_jet_pt = cms.double(200.0),
    min_pt_for_pfcandidates = cms.double(0.1),
    min_pt_for_track_properties = cms.double(0.95),
    min_puppi_wgt = cms.double(-1.0),
    normchi2_value_map = cms.InputTag(""),
    pf_candidates = cms.InputTag("recoScoutingPFCandidate"),
    puppi_value_map = cms.InputTag(""),
    quality_value_map = cms.InputTag(""),
    secondary_vertices = cms.InputTag("scoutingDeepInclusiveMergedVerticesPF"),
    sip3dSigMax = cms.double(-1.0),
    sort_by_sip2dsig = cms.bool(False),
    trkEta_value_map = cms.InputTag(""),
    trkPhi_value_map = cms.InputTag(""),
    trkPt_value_map = cms.InputTag(""),
    unsubjet_map = cms.InputTag(""),
    use_hlt_features = cms.bool(True),
    use_puppiP4 = cms.bool(False),
    use_scouting_features = cms.bool(False),
    vertex_associator = cms.InputTag("scoutingFatPFJetReclusterPrimaryVertexAssociation", "original"),
    vertices = cms.InputTag("scoutingVerticesPFFilter")
)

scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8 = cms.EDProducer("BoostedJetONNXJetTagsProducer",
    debugMode = cms.untracked.bool(False),
    flav_names = cms.vstring('probHtt', 'probHtm', 'probHte', 'probHbb', 'probHcc', 'probHqq', 'probHgg', 'probQCD2hf', 'probQCD1hf', 'probQCD0hf'),
    jets = cms.InputTag(""),
    model_path = cms.FileInPath('RecoBTag/Combined/data/HLT/ParticleNetAK8/V01/particle-net.onnx'),
    preprocessParams = cms.PSet(

    ),
    preprocess_json = cms.string('RecoBTag/Combined/data/HLT/ParticleNetAK8/V01/preprocess.json'),
    produceValueMap = cms.untracked.bool(False),
    src = cms.InputTag("scoutingFatPFJetReclusterHLTParticleNetJetTagsInfosAK8")
)

# convert to PAT
from PhysicsTools.PatAlgos.producersLayer1.jetProducer_cfi import _patJets
patScoutingFatPFJetRecluster = _patJets.clone(
    jetSource = "recoScoutingFatPFJetRecluster",
    addJetCorrFactors = True,
    jetCorrFactorsSource = [
        "scoutingFatPFJetReclusterCorrFactors",
        ],
    addBTagInfo = True,
    addDiscriminators = True,
    discriminatorSources = [
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHtt",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHtm",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHte",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHbb",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHcc",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHqq",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probHgg",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probQCD2hf",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probQCD1hf",
        "scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8:probQCD0hf",
        ],
    addAssociatedTracks = False,
    addJetCharge = True,
    jetChargeSource = "scoutingFatPFJetReclusterCharge",
    addGenPartonMatch = False,
    embedGenPartonMatch = False,
    addGenJetMatch = True,
    embedGenJetMatch = True,
    genJetMatch = cms.InputTag("scoutingFatPFJetReclusterGenJetMatch"),
    getJetMCFlavour = True,
    useLegacyJetMCFlavour = False,
    addJetFlavourInfo = True,
    JetFlavourInfoSource = cms.InputTag("scoutingFatPFJetReclusterFlavourAssociation"),
)

# output to flattable
from PhysicsTools.NanoAOD.common_cff import *
from PhysicsTools.ScoutingTranslator.common_cff import PFJetVariables
from PhysicsTools.NanoAOD.simplePATJetFlatTableProducer_cfi import simplePATJetFlatTableProducer
scoutingFatPFJetRecluster2Table = simplePATJetFlatTableProducer.clone(
    src = cms.InputTag("patScoutingFatPFJetRecluster"),
    name = cms.string("ScoutingFatPFJetRecluster2"),
    doc = cms.string(""),
    cut = cms.string(""),
    variables = cms.PSet(
        PFJetVariables,
        rawFactor = Var("1.-jecFactor('Uncorrected')", float, doc="1 - Factor to get back to raw pT", precision=10),
        charge = Var("jetCharge()", float, doc="charge", precision=10),
        hltPNetAK8_probHtt = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHtt'):-1", float, doc="HLT PNet AK8 tagger Htt raw score", precision=10),
        hltPNetAK8_probHtm = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHtm'):-1", float, doc="HLT PNet AK8 tagger Htm raw score", precision=10),
        hltPNetAK8_probHte = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHte'):-1", float, doc="HLT PNet AK8 tagger Hte raw score", precision=10),
        hltPNetAK8_probHbb = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHbb'):-1", float, doc="HLT PNet AK8 tagger Hbb raw score", precision=10),
        hltPNetAK8_probHcc = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHcc'):-1", float, doc="HLT PNet AK8 tagger Hcc raw score", precision=10),
        hltPNetAK8_probHqq = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHqq'):-1", float, doc="HLT PNet AK8 tagger Hqq raw score", precision=10),
        hltPNetAK8_probHgg = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probHgg'):-1", float, doc="HLT PNet AK8 tagger Hgg raw score", precision=10),
        hltPNetAK8_probQCD2hf = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probQCD2hf'):-1", float, doc="HLT PNet AK8 tagger QCD2hf raw score", precision=10),
        hltPNetAK8_probQCD1hf = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probQCD1hf'):-1", float, doc="HLT PNet AK8 tagger QCD1hf raw score", precision=10),
        hltPNetAK8_probQCD0hf = Var("?(pt>=200)&&(abs(eta)<=2.5)?bDiscriminator('scoutingFatPFJetReclusterHLTParticleNetONNXJetTags:probQCD0hf'):-1", float, doc="HLT PNet AK8 tagger QCD0hf raw score", precision=10),
    ),
)

from PhysicsTools.PatAlgos.mcMatchLayer0.jetMatch_cfi import patJetGenJetMatch
scoutingFatPFJetReclusterGenJetMatch = patJetGenJetMatch.clone(
    src = cms.InputTag("recoScoutingFatPFJetRecluster"),
    matched = cms.InputTag("slimmedGenJetsAK8"),
    resolveByMatchQuality = cms.bool(True)
)

from PhysicsTools.PatAlgos.mcMatchLayer0.jetFlavourId_cff import patJetFlavourAssociation
scoutingFatPFJetReclusterFlavourAssociation = patJetFlavourAssociation.clone(
    jets = cms.InputTag("recoScoutingFatPFJetRecluster"),
    rParam = cms.double(0.8),
    bHadrons = cms.InputTag("patJetPartonsNano","bHadrons"),
    cHadrons = cms.InputTag("patJetPartonsNano","cHadrons"),
    partons = cms.InputTag("patJetPartonsNano","physicsPartons"),
    leptons = cms.InputTag("patJetPartonsNano","leptons"),
)

from PhysicsTools.NanoAOD.jetMC_cff import *
scoutingFatPFJetRecluster2MCTable = fatJetMCTable.clone(
    src = scoutingFatPFJetRecluster2Table.src,
    name = scoutingFatPFJetRecluster2Table.name,
    cut = scoutingFatPFJetRecluster2Table.cut,
)

scoutingFatPFJetRecluster2Task = cms.Task(
        recoScoutingFatPFJetRecluster, # jet clustering
        scoutingFatPFJetReclusterCorrFactors, # JEC
        scoutingFatPFJetReclusterTracksAssociatorAtVertex, scoutingFatPFJetReclusterCharge, # jet charge
        scoutingFatPFJetReclusterPrimaryVertexAssociation, # pv association
        scoutingFatPFJetReclusterHLTParticleNetJetTagsInfosAK8, scoutingFatPFJetReclusterHLTParticleNetONNXJetTagsAK8, # HLTPNet tagging
        patScoutingFatPFJetRecluster # pat-ify
)
scoutingFatPFJetRecluster2TableTask = cms.Task(scoutingFatPFJetRecluster2Task, scoutingFatPFJetRecluster2Table)

scoutingFatPFJetRecluster2MCTask = cms.Task(
        scoutingFatPFJetReclusterGenJetMatch,
        scoutingFatPFJetReclusterFlavourAssociation,
        )
scoutingFatPFJetRecluster2MCTableTask = cms.Task(scoutingFatPFJetRecluster2MCTask, scoutingFatPFJetRecluster2MCTable)
