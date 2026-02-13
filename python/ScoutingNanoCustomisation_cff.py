def addOnlineBeamSpot(process):
    process.load("PhysicsTools.ScoutingTranslator.OnlineBeamSpot_cff")
    process.scoutingNanoTaskCommon.add(process.onlineBeamSpotTableTask)
    return process
addOnlineBS = addOnlineBeamSpot

def addScoutingSecondaryVertex(process):
    if not hasattr(process, "scoutingTranslationTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTranslationTask)

    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingSecondaryVertex_cff")
    process.scoutingNanoTaskCommon.add(process.scoutingTransientTrackBuilderTask)
    process.scoutingNanoTaskCommon.add(process.scoutingPrimaryVertexPFTableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingSecondaryVertexTableTask)
    return process
addScoutingSV = addScoutingSecondaryVertex

def addScoutingV0(process):
    if not hasattr(process, "scoutingTranslationTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTranslationTask)
    if not hasattr(process, "onlineBeamSpotTask"):
        process.load("PhysicsTools.ScoutingTranslator.OnlineBeamSpot_cff")
        process.scoutingNanoTaskCommon.add(process.onlineBeamSpotTask)

    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingV0_cff")
    process.scoutingNanoTaskCommon.add(process.scoutingV0TableTask)
    return process

def addScoutingPFJet2(process):
    if not hasattr(process, "scoutingTranslationTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTranslationTask)
    
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingPFJet_cff")
    process.scoutingNanoTaskCommon.add(process.scoutingPFJet2TableTask)
    process.scoutingNanoTaskMC.add(process.scoutingPFJet2MCTableTask)
    return process

def addScoutingPFJetRecluster2(process):
    if not hasattr(process, "scoutingTranslationTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTranslationTask)
    if not hasattr(process, "onlineBeamSpotTask"):
        process.load("PhysicsTools.ScoutingTranslator.OnlineBeamSpot_cff")
        process.scoutingNanoTaskCommon.add(process.onlineBeamSpotTask)
    if not hasattr(process, "scoutingSecondaryVertexTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingSecondaryVertex_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTransientTrackBuilderTask)
        process.scoutingNanoTaskCommon.add(process.scoutingPrimaryVertexPFTask)
        process.scoutingNanoTaskCommon.add(process.scoutingSecondaryVertexTask)

    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingPFJetRecluster_cff")
    process.scoutingNanoTaskCommon.add(process.scoutingPFJetRecluster2TableTask)

    if not (hasattr(process, "nanoSequenceMC") and process.schedule.contains(process.nanoSequenceMC)
            and hasattr(process.scoutingNanoTaskMC, "genJetTable")):
        process.scoutingNanoTaskMC.add(
                process.genJetTable,
                process.patJetPartonsNano,
                process.genJetFlavourTable,
                )
    process.scoutingNanoTaskMC.add(process.scoutingPFJetRecluster2MCTableTask)
    return process
    
def addScoutingFatPFJetRecluster2(process):
    if not hasattr(process, "scoutingTranslationTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTransientTrackBuilderTask)
    if not hasattr(process, "onlineBeamSpotTask"):
        process.load("PhysicsTools.ScoutingTranslator.OnlineBeamSpot_cff")
        process.scoutingNanoTaskCommon.add(process.onlineBeamSpotTask)
    if not hasattr(process, "scoutingSecondaryVertexTask"):
        process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingSecondaryVertex_cff")
        process.scoutingNanoTaskCommon.add(process.scoutingTransientTrackBuilderTask)
        process.scoutingNanoTaskCommon.add(process.scoutingPrimaryVertexPFTask)
        process.scoutingNanoTaskCommon.add(process.scoutingSecondaryVertexTask)

    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingFatPFJetRecluster_cff")
    process.scoutingNanoTaskCommon.add(scoutingFatPFJetRecluster2TableTask)

    if not (hasattr(process, "nanoSequenceMC") and process.schedule.contains(process.nanoSequenceMC)
            and hasattr(process.scoutingNanoTaskMC, "genJetAK8Table")):
        process.scoutingNanoTaskMC.add(
                process.genJetAK8Table,
                process.genJetAK8FlavourAssociation,
                process.genJetAK8FlavourTable,
                )
    process.scoutingNanoTaskMC.add(process.scoutingFatPFJetRecluster2MCTableTask)
    return process
    
def addAll(process):
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingTranslation_cff")
    process.load("PhysicsTools.ScoutingTranslator.OnlineBeamSpot_cff")
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingSecondaryVertex_cff")
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingV0_cff")
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingPFJet_cff")
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingPFJetRecluster_cff")
    process.load("PhysicsTools.ScoutingTranslator.Run3ScoutingFatPFJetRecluster_cff")

    process.scoutingNanoTaskCommon.add(process.scoutingTranslationTask)
    process.scoutingNanoTaskCommon.add(process.onlineBeamSpotTableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingTransientTrackBuilderTask)
    process.scoutingNanoTaskCommon.add(process.scoutingPrimaryVertexPFTableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingSecondaryVertexTableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingV0TableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingPFJet2TableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingPFJetRecluster2TableTask)
    process.scoutingNanoTaskCommon.add(process.scoutingFatPFJetRecluster2TableTask)

    process.scoutingNanoTaskMC.add(
            process.genJetTable,
            process.patJetPartonsNano,
            process.genJetFlavourTable,
            process.genJetAK8Table,
            process.genJetAK8FlavourAssociation,
            process.genJetAK8FlavourTable,
            )
    process.scoutingNanoTaskMC.add(process.scoutingPFJet2MCTableTask)
    process.scoutingNanoTaskMC.add(process.scoutingPFJetRecluster2MCTableTask)
    process.scoutingNanoTaskMC.add(process.scoutingFatPFJetRecluster2MCTableTask)

    return process
