import FWCore.ParameterSet.Config as cms
from PhysicsTools.NanoAOD.common_cff import *

# adapt from HLTJetFlavourTagParticleNetSequencePF in HLT menu
# change prefix from hlt to scouting

scoutingVerticesPF = cms.EDProducer( "PrimaryVertexProducer",
    vertexCollections = cms.VPSet(
      cms.PSet(  chi2cutoff = cms.double( 3.0 ),
        label = cms.string( "" ),
        useBeamConstraint = cms.bool( False ),
        minNdof = cms.double( 0.0 ),
        maxDistanceToBeam = cms.double( 1.0 ),
        algorithm = cms.string( "AdaptiveVertexFitter" )
      ),
      cms.PSet(  chi2cutoff = cms.double( 3.0 ),
        label = cms.string( "WithBS" ),
        useBeamConstraint = cms.bool( True ),
        minNdof = cms.double( 0.0 ),
        maxDistanceToBeam = cms.double( 1.0 ),
        algorithm = cms.string( "AdaptiveVertexFitter" )
      )
    ),
    verbose = cms.untracked.bool( False ),
    TkFilterParameters = cms.PSet(
      maxEta = cms.double( 100.0 ),
      minPt = cms.double( 0.0 ),
      minSiliconLayersWithHits = cms.int32( 5 ), # should change hits to 0?
      minPixelLayersWithHits = cms.int32( 2 ),
      maxNormalizedChi2 = cms.double( 20.0 ),
      trackQuality = cms.string( "any" ),
      algorithm = cms.string( "filter" ),
      maxD0Significance = cms.double( 999.0 )
    ),
    beamSpotLabel = cms.InputTag( "onlineBeamSpot" ),
    TrackLabel = cms.InputTag( "recoScoutingPFCandidate:track" ),
    TrackTimeResosLabel = cms.InputTag( "dummy_default" ),
    TrackTimesLabel = cms.InputTag( "dummy_default" ),
    trackMTDTimeQualityVMapTag = cms.InputTag( "dummy_default" ),
    TkClusParameters = cms.PSet(
      TkDAClusParameters = cms.PSet(
        zmerge = cms.double( 0.01 ),
        Tstop = cms.double( 0.5 ),
        d0CutOff = cms.double( 999.0 ),
        dzCutOff = cms.double( 4.0 ),
        vertexSize = cms.double( 0.15 ),
        coolingFactor = cms.double( 0.6 ),
        Tpurge = cms.double( 2.0 ),
        Tmin = cms.double( 2.4 ),
        uniquetrkweight = cms.double( 0.9 )
      ),
      algorithm = cms.string( "DA_vect" )
    ),
    isRecoveryIteration = cms.bool( False ),
    recoveryVtxCollection = cms.InputTag( "" ),
    useMVACut = cms.bool( False ),
    minTrackTimeQuality = cms.double( 0.8 )
)

scoutingVerticesPFSelector = cms.EDFilter("PrimaryVertexObjectFilter",
    filter = cms.bool(False),
    filterParams = cms.PSet(
        maxRho = cms.double(2.0),
        maxZ = cms.double(24.0),
        minNdof = cms.double(4.0)
    ),
    src = cms.InputTag("scoutingVerticesPF")
)

scoutingVerticesPFFilter = cms.EDFilter("VertexSelector",
    src = cms.InputTag( "scoutingVerticesPFSelector" ),
    cut = cms.string("!isFake"),
    filter = cms.bool( True ) # does this do anything in cms.Task?
)

from PhysicsTools.NanoAOD.simpleVertexFlatTableProducer_cfi import simpleVertexFlatTableProducer
scoutingPrimaryVertexPFTable = simpleVertexFlatTableProducer.clone(
    src = cms.InputTag("scoutingVerticesPF"),
    name = cms.string("ScoutingPV"),
    doc = cms.string("primary vertex from scouting tracks (full tracks)"),
    variables = cms.PSet(
        x = Var("position().x()", float, doc = "position x coordinate, in cm", precision = 10),
        y = Var("position().y()", float, doc = "position y coordinate, in cm", precision = 10),
        z = Var("position().z()", float, doc = "position z coordinate, in cm", precision = 16),
        ndof = Var("ndof()", float, doc = "number of degrees of freedom", precision = 8),
        chi2 = Var("normalizedChi2()", float, doc = "reduced chi2, i.e. chi2/ndof", precision = 8),
        isFake = Var("isFake()", bool, doc = "whether the vertex is fake"),
    ),
)

TransientTrackBuilderESProducer = cms.ESProducer( "TransientTrackBuilderESProducer",
  ComponentName = cms.string( "TransientTrackBuilder" ),
  appendToDataLabel = cms.string( "" )
)

from RecoVertex.AdaptiveVertexFinder.inclusiveCandidateVertexFinder_cfi import inclusiveCandidateVertexFinder
scoutingDeepInclusiveVertexFinderPF = inclusiveCandidateVertexFinder.clone(
    beamSpot = cms.InputTag("onlineBeamSpot"),
    primaryVertices = cms.InputTag("scoutingVerticesPFFilter"),
    tracks = cms.InputTag("recoScoutingPFCandidate"),
    minHits = cms.uint32(8), # HLT is 8, offline is 0
)

from RecoVertex.AdaptiveVertexFinder.candidateVertexMerger_cfi import candidateVertexMerger
scoutingDeepInclusiveSecondaryVerticesPF = candidateVertexMerger.clone(
    secondaryVertices = cms.InputTag("scoutingDeepInclusiveVertexFinderPF"),
)

from RecoVertex.AdaptiveVertexFinder.candidateVertexArbitrator_cfi import candidateVertexArbitrator
scoutingDeepTrackVertexArbitratorPF = candidateVertexArbitrator.clone(
    beamSpot = cms.InputTag("onlineBeamSpot"),
    primaryVertices = cms.InputTag("scoutingVerticesPFFilter"),
    tracks = cms.InputTag("recoScoutingPFCandidate"),
    secondaryVertices = cms.InputTag("scoutingDeepInclusiveSecondaryVerticesPF"),
)

scoutingDeepInclusiveMergedVerticesPF = candidateVertexMerger.clone(
    secondaryVertices = cms.InputTag("scoutingDeepTrackVertexArbitratorPF"),
    maxFraction = cms.double(0.2),
    minSignificance = cms.double(10.0)
)

from PhysicsTools.NanoAOD.simpleSecondaryVertexFlatTableProducer_cfi import simpleSecondaryVertexFlatTableProducer
scoutingSecondaryVertexTable = simpleSecondaryVertexFlatTableProducer.clone(
    src = cms.InputTag("scoutingDeepInclusiveMergedVerticesPF"),
    name = cms.string("ScoutingSV"),
    extension = cms.bool(False),
    variables = cms.PSet(P4Vars,
        x   = Var("position().x()", float, doc = "secondary vertex X position, in cm",precision=10),
        y   = Var("position().y()", float, doc = "secondary vertex Y position, in cm",precision=10),
        z   = Var("position().z()", float, doc = "secondary vertex Z position, in cm",precision=14),
        ndof    = Var("vertexNdof()", float, doc = "number of degrees of freedom",precision=8),
        chi2    = Var("vertexNormalizedChi2()", float, doc = "reduced chi2, i.e. chi/ndof",precision=8),
        ntracks = Var("numberOfDaughters()", "uint8", doc = "number of tracks"),
    ),
)
scoutingSecondaryVertexTable.variables.pt.precision=10
scoutingSecondaryVertexTable.variables.phi.precision=12

scoutingTransientTrackBuilderTask = cms.Task(TransientTrackBuilderESProducer)

scoutingPrimaryVertexPFTask = cms.Task(scoutingVerticesPF, scoutingVerticesPFSelector, scoutingVerticesPFFilter)
scoutingPrimaryVertexPFTableTask = cms.Task(scoutingPrimaryVertexPFTask, scoutingPrimaryVertexPFTable)

scoutingSecondaryVertexTask = cms.Task(scoutingDeepInclusiveVertexFinderPF, scoutingDeepInclusiveSecondaryVerticesPF, scoutingDeepTrackVertexArbitratorPF, scoutingDeepInclusiveMergedVerticesPF, scoutingSecondaryVertexTable)
scoutingSecondaryVertexTableTask = cms.Task(scoutingSecondaryVertexTask, scoutingSecondaryVertexTable)
