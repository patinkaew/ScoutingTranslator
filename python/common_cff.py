# common variables for both AK4PFJet and AK8PFJet
from PhysicsTools.NanoAOD.common_cff import *
PFJetVariables = cms.PSet(
    P4Vars,
    area = Var("jetArea()", float, doc="jet catchment area, for JECs",precision=10),
    chHEF = Var("chargedHadronEnergyFraction()", float, doc="charged Hadron Energy Fraction", precision=10),
    neHEF = Var("neutralHadronEnergyFraction()", float, doc="neutral Hadron Energy Fraction", precision=10),
    chEmEF = Var("chargedEmEnergyFraction()", float, doc="charged Electromagnetic Energy Fraction", precision=10),
    neEmEF = Var("neutralEmEnergyFraction()", float, doc="neutral Electromagnetic Energy Fraction", precision=10),
    hfHEF = Var("HFHadronEnergyFraction()",float,doc="hadronic Energy Fraction in HF",precision=10),
    hfEmEF = Var("HFEMEnergyFraction()",float,doc="electromagnetic Energy Fraction in HF",precision=10),
    muEF = Var("muonEnergyFraction()", float, doc="muon Energy Fraction", precision=10),
    chHadMultiplicity = Var("chargedHadronMultiplicity()", "int16", doc="number of charged hadrons in the jet"),
    neHadMultiplicity = Var("neutralHadronMultiplicity()", int, doc="number of neutral hadrons in the jet"),
    hfHadMultiplicity = Var("HFHadronMultiplicity()", int, doc="number of HF hadrons in the jet"),
    hfEMMultiplicity = Var("HFEMMultiplicity()", int, doc="number of HF EMs in the jet"),
    muMultiplicity = Var("muonMultiplicity()", int, doc="number of muons in the jet"),
    elMultiplicity = Var("electronMultiplicity()", int, doc="number of electrons in the jet"),
    phMultiplicity = Var("photonMultiplicity()", int, doc="number of photons in the jet"),
    nConstituents = Var("numberOfDaughters()", int, doc="number of particles in the jet"),
)
