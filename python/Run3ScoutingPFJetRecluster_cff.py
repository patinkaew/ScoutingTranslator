import FWCore.ParameterSet.Config as cms
from RecoJets.JetProducers.ak4PFJets_cfi import ak4PFJets

recoScoutingPFJetRecluster = ak4PFJets.clone(
    src = ("recoScoutingPFCandidate"),
    jetPtMin = 20,
)

from PhysicsTools.PatAlgos.recoLayer0.jetCorrFactors_cfi import *
scoutingPFJetReclusterCorrFactors = patJetCorrFactors.clone(
    src = "recoScoutingPFJetRecluster",
    levels = cms.vstring(
        "L1FastJet",
        "L2Relative",
        "L3Absolute",
        "L2L3Residual"),
    payload = cms.string("AK4PFHLT"),
    primaryVertices = cms.InputTag("recoScoutingPrimaryVertex"),
    rho = cms.InputTag("hltScoutingPFPacker:rho"),
)

from RecoJets.JetAssociationProducers.ak4JTA_cff import ak4JetTracksAssociatorAtVertex
scoutingPFJetReclusterTracksAssociatorAtVertex = ak4JetTracksAssociatorAtVertex.clone(
    jets = cms.InputTag("recoScoutingPFJetRecluster"),
    coneSize = cms.double(0.4),
    tracks = cms.InputTag("recoScoutingTrack"),
    pvSrc = cms.InputTag("scoutingVerticesPF"),
)

from PhysicsTools.PatAlgos.recoLayer0.jetTracksCharge_cff import patJetCharge
scoutingPFJetReclusterCharge = patJetCharge.clone(
    src = cms.InputTag("scoutingPFJetReclusterTracksAssociatorAtVertex"),
)

scoutingPFJetReclusterPrimaryVertexAssociation = cms.EDProducer("PFCandidatePrimaryVertexSorter",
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
    jets = cms.InputTag("recoScoutingPFJetRecluster"),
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

scoutingPFJetReclusterHLTParticleNetJetTagInfos = cms.EDProducer("DeepBoostedJetTagInfoProducer",
    covariancePackingSchemas = cms.vint32(8, 264, 520, 776, 0),
    covarianceVersion = cms.int32(1),
    dxy_value_map = cms.InputTag(""),
    dxysig_value_map = cms.InputTag(""),
    dz_value_map = cms.InputTag(""),
    dzsig_value_map = cms.InputTag(""),
    flip_ip_sign = cms.bool(False),
    include_neutrals = cms.bool(True),
    jet_radius = cms.double(0.4),
    jets = cms.InputTag("recoScoutingPFJetRecluster"),
    lostInnerHits_value_map = cms.InputTag(""),
    max_jet_eta = cms.double(2.6), # HLT has 2.5
    min_jet_pt = cms.double(5.0), # lower from 30.0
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
    vertex_associator = cms.InputTag("scoutingPFJetReclusterPrimaryVertexAssociation", "original"),
    vertices = cms.InputTag("scoutingVerticesPFFilter")
)

scoutingPFJetReclusterHLTParticleNetONNXJetTags = cms.EDProducer("BoostedJetONNXJetTagsProducer",
    debugMode = cms.untracked.bool(False),
    flav_names = cms.vstring('probtauhp', 'probtauhm', 'probb', 'probc', 'probuds', 'probg', 'ptcorr'),
    model_path = cms.FileInPath('RecoBTag/Combined/data/HLT/ParticleNetAK4/V01/particle-net.onnx'),
    preprocessParams = cms.PSet(),
    preprocess_json = cms.string('RecoBTag/Combined/data/HLT/ParticleNetAK4/V01/preprocess.json'),
    produceValueMap = cms.untracked.bool(False), # False in HLT
    src = cms.InputTag("scoutingPFJetReclusterHLTParticleNetJetTagInfos"),
    jets = cms.InputTag("recoScoutingPFJetRecluster")
)

# convert to PAT
from PhysicsTools.PatAlgos.producersLayer1.jetProducer_cfi import _patJets
patScoutingPFJetRecluster = _patJets.clone(
    jetSource = "recoScoutingPFJetRecluster",
    addJetCorrFactors = True,
    jetCorrFactorsSource = [
        "scoutingPFJetReclusterCorrFactors",
        ],
    addBTagInfo = True,
    addDiscriminators = True,
    discriminatorSources = [
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probtauhp",
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probtauhm",
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probb",
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probc",
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probuds",
        "scoutingPFJetReclusterHLTParticleNetONNXJetTags:probg",
        ],
    addAssociatedTracks = False,
    addJetCharge = True,
    jetChargeSource = "scoutingPFJetReclusterCharge",
    addGenPartonMatch = True,
    embedGenPartonMatch = True,
    genPartonMatch = cms.InputTag("scoutingPFJetReclusterGenPartonMatch"),
    addGenJetMatch = True,
    embedGenJetMatch = True,
    genJetMatch = cms.InputTag("scoutingPFJetReclusterGenJetMatch"),
    getJetMCFlavour = True,
    useLegacyJetMCFlavour = False,
    addJetFlavourInfo = True,
    JetFlavourInfoSource = cms.InputTag("scoutingPFJetReclusterFlavourAssociation"),
)

# output to flattable
from PhysicsTools.NanoAOD.common_cff import *
from PhysicsTools.ScoutingTranslator.common_cff import PFJetVariables
from PhysicsTools.NanoAOD.simplePATJetFlatTableProducer_cfi import simplePATJetFlatTableProducer
scoutingPFJetRecluster2Table = simplePATJetFlatTableProducer.clone(
    src = cms.InputTag("patScoutingPFJetRecluster"),
    name = cms.string("ScoutingPFJetRecluster2"),
    doc = cms.string(""),
    cut = cms.string(""),
    variables = cms.PSet(
        PFJetVariables,
        rawFactor = Var("1.-jecFactor('Uncorrected')", float, doc="1 - Factor to get back to raw pT", precision=10),
        charge = Var("jetCharge()", float, doc="charge", precision=10),
        hltPNet_probtauhp = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probtauhp'):-1", float, doc="HLT PNet tagger tauhp raw score", precision=10),
        hltPNet_probtauhm = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probtauhm'):-1", float, doc="HLT PNet tagger tauhm raw score", precision=10),
        hltPNet_probb = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probb'):-1", float, doc="HLT PNet tagger b raw score", precision=10),
        hltPNet_probc = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probc'):-1", float, doc="HLT PNet tagger c raw score", precision=10),
        hltPNet_probuds = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probuds'):-1", float, doc="HLT PNet tagger uds raw score", precision=10),
        hltPNet_probg = Var("?(pt>=5)&&(abs(eta)<=2.6)?bDiscriminator('scoutingPFJetReclusterHLTParticleNetONNXJetTags:probg'):-1", float, doc="HLT PNet tagger g raw score", precision=10),
    ),
)

from PhysicsTools.PatAlgos.mcMatchLayer0.jetMatch_cfi import patJetGenJetMatch, patJetPartonMatch
scoutingPFJetReclusterGenJetMatch = patJetGenJetMatch.clone(
    src = cms.InputTag("recoScoutingPFJetRecluster"),
    matched = cms.InputTag("slimmedGenJets"),
    resolveByMatchQuality = cms.bool(True)
)

scoutingPFJetReclusterGenPartonMatch = patJetPartonMatch.clone(
    src = cms.InputTag("recoScoutingPFJetRecluster"),
    matched = cms.InputTag("prunedGenParticles"),
)

from PhysicsTools.PatAlgos.mcMatchLayer0.jetFlavourId_cff import patJetFlavourAssociation
scoutingPFJetReclusterFlavourAssociation = patJetFlavourAssociation.clone(
    jets = cms.InputTag("recoScoutingPFJetRecluster"),
    bHadrons = cms.InputTag("patJetPartonsNano","bHadrons"),
    cHadrons = cms.InputTag("patJetPartonsNano","cHadrons"),
    partons = cms.InputTag("patJetPartonsNano","physicsPartons"),
    leptons = cms.InputTag("patJetPartonsNano","leptons"),
)

from PhysicsTools.NanoAOD.jetMC_cff import *
scoutingPFJetRecluster2MCTable = jetMCTable.clone(
    src = scoutingPFJetRecluster2Table.src,
    name = scoutingPFJetRecluster2Table.name,
    cut = scoutingPFJetRecluster2Table.cut,
)

scoutingPFJetRecluster2Task = cms.Task(
        recoScoutingPFJetRecluster, # jet clustering
        scoutingPFJetReclusterCorrFactors, # JEC
        scoutingPFJetReclusterTracksAssociatorAtVertex, scoutingPFJetReclusterCharge, # jet charge
        scoutingPFJetReclusterPrimaryVertexAssociation, # pv association
        scoutingPFJetReclusterHLTParticleNetJetTagInfos, scoutingPFJetReclusterHLTParticleNetONNXJetTags, # HLTPNet tagging
        patScoutingPFJetRecluster, # pat-ify
        )

scoutingPFJetRecluster2TableTask = cms.Task(scoutingPFJetRecluster2Task, scoutingPFJetRecluster2Table)

scoutingPFJetRecluster2MCTask = cms.Task(
        scoutingPFJetReclusterGenJetMatch,
        scoutingPFJetReclusterGenPartonMatch,
        scoutingPFJetReclusterFlavourAssociation,
        )
scoutingPFJetRecluster2MCTableTask = cms.Task(scoutingPFJetRecluster2MCTask, scoutingPFJetRecluster2MCTable)
