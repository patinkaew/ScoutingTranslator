# ScoutingTranslator

A collection of useful simple wrappers to translate ```Run3Scouting*``` data formats to respective ```reco``` and/or ```pat``` formats.

This is under heavily development, so expect breaking changes.

## Features

Simple wrappers to translate ```Run3Scouting*``` data formats to respective ```reco``` and/or ```pat``` formats:
- ```Run3ScoutingMuon``` &rarr; ```reco::Muon``` / ```pat::Muon```
- ```Run3ScoutingElectron``` &rarr; ```reco::GsfElectron``` / ```pat::Electron```
- ```Run3ScoutingPhoton``` &rarr; ```reco::Photon``` / ```pat::Photon```
- ```Run3ScoutingParticle``` &rarr; ```reco::PFCandidate```
- ```Run3ScoutingPFJet``` &rarr; ```reco::PFJet``` / ```pat::Jet```
- ```Run3ScoutingTrack``` &rarr; ```reco::Track```
- ```Run3ScoutingVertex``` &rarr; ```reco::Vertex```

When ```pat``` versions are available, these are more preferred since it includes more information. In fact, only jet retains complete information when translating ```Run3ScoutingPFJet``` &rarr; ```reco::PFJet```. For muon, electron, and photon, the translation to ```reco``` is the intemediate step to ```pat```, so in most cases, ones should use translation to ```pat```.

For a created ```pat``` object, a scouting object is also added as transient ```UserData``` as ones can also access the attributes contained in the original scouting object as well. This allows ones to access attributes difficult to added to ```reco``` or ```pat``` objects.

All wrappers are written as standalone functions so they can be reused in any modules. Several ```EDProducers``` are included.

In addition, PFCandidate-Track association is also included.

To test the capatibilities, the following new derived objects can be created from scouting objects:
- ScoutingPV:
    - from full tracks matched to PFCandidates (scouting primary vertices are pixel vertices)
- ScoutingSV
- ScoutingV0
- ScoutingPFJet
    - improve GenJet matching
- ScoutingPFJetRecluster
    - add HLT JEC
    - add HLTPNet tagger
    - improve GenJet matching
    - add GenPartonMatch, JetFlavourInfo
    - add JetCharge
- ScoutingFatPFJetRecluster
    - add HLT JEC
    - add HLTPNetAK8 tagger
    - improve GenJet matching
    - add GenPartonMatch, JetFlavourInfo
    - add JetCharge

A set of simple customisations to add several new objects to ScoutingNano are all included. These are designed to extended base ScoutingNano.

## Setup

The current main branch is tested with ```CMSSW_16_0_1```, but this package might work with other recent versions as well.

First, set up CMSSW directory as usual:
```
cmsrel CMSSW_16_0_1
cd CMSSW_16_0_1/src
cmsenv
```

This package is designed to be included in ```PhysicsTools```.
If you need other packages under ```PhysicsTools``` (e.g. ```PhysicsTools/Scouting```, ```PhysicsTools/PatAlgos```, ```PhysicsTools/NanoAOD```), you should add them first.
Otherwise, you can initiate ```src``` directory and create ```PhysicsTools```:
```
git cms-init
mkdir PhysicsTools
```

Doing ```git cms-init``` should setup CMSSW directory correctly so that if you need other packages later, you can add them.

Then, we can clone this package
```
cd PhysicsTools
git clone git@github.com:patinkaew/ScoutingTranslator.git
```

Next, compile
```
cd ../..
scram b -j
```

You may test the setup by running ScoutingNano, for example:
```
cmsDriver.py NANO \
  -s NANO:@Scout \
  --mc --process NANO \
  --eventcontent NANOAODSIM --datatier NANOAODSIM \
  -n 10 \
  --era Run3_2025 \
  --conditions <GT> \
  --filein <infile.root> \
  --fileout <outfile.root> \
  --python_file <cmssw_config.py> \
  --nThreads 4 \
  --customise Configuration/DataProcessing/Utils.addMonitoring \
  --customise PhysicsTools/ScoutingTranslator/ScoutingNanoCustomisation_cff.addAll
```
