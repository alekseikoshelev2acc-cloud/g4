#include "RunAction.hh"
#include "G4AnalysisManager.hh"
#include "G4Run.hh"
#include "EventAction.hh"
#include <fstream>
#include <cstdlib>
#include "iostream"

using namespace std;

RunAction::RunAction() : G4UserRunAction()
{
}

RunAction::~RunAction() {}

void RunAction::BeginOfRunAction(const G4Run*)
{	
	//Truncing our file at the beginning of the run
    ofstream out("output.txt", ios::trunc);
    if(!out.is_open())
    {
        cout << "Impossible to open the file" << endl;
    }
    out.close();
    
    
    //Declaring the object with DPS method
    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
    analysisManager->OpenFile("Muons_vs_Theta.csv");
    
    /*//Opening file
    //analysisManager->OpenFile("photons_creation_time_1.1.csv");
    analysisManager->OpenFile("photons_arrival_position.root");

    //Creating a 1D Histogram with 100 bins between 0 and 950 ns
    //analysisManager->CreateH1("Photon creatiom time", "Photon creatiom time:", 1000, 0., 30.0);
    //Arrival time histogram 
    //analysisManager->CreateH1("ArrivalTime", "Photon arrival time:", 1000, 0., 30.);
    //Positions 2D histogram
    analysisManager->CreateH2(
    "DetectorHitMap", 
    "Detector hit map: ;X (cm);Y (cm)", 
    100, -2.5, 2.5, 
    20,  -0.5, 0.5
);*/
    //Creating a 1D Histogram with 66 bins between 0 and 66 deg (detected muons)
    analysisManager->CreateH1(
        "N_vs_Theta",
        "Muons flux",
        264, 0., 66.
    );

    //Same but for all muons
    analysisManager->CreateH1(
        "N_sim",
        "Muons flux",
        264, 0., 66.
    );
    //Same for the final, normilised histogram 
    analysisManager->CreateH1(
        "NdetoverNsim_vs_Theta",
        "Muons flux",
        264, 0., 66.
    );
}



void RunAction::EndOfRunAction(const G4Run*)
{
    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
    //Necessary for the multithreaded mode
    if (IsMaster()) {
        auto hDet = analysisManager->GetH1(0);
        auto hSim = analysisManager->GetH1(1);
        //Normalising each bin by the total number of simulated photons at this bin
        for (int i = 0; i < 264; i++) 
        {
            G4double nSim = hSim->bin_height(i);
            G4double nDet = hDet->bin_height(i);
            if (nSim > 0.) {
                G4double binCenter = hDet->axis().bin_center(i);
                G4double efficiency = nDet / nSim;
                analysisManager->FillH1(2, binCenter, efficiency);
            }
        }
    }
    //Writting and closing histogram
    analysisManager->Write();
    analysisManager->CloseFile(false);
}
