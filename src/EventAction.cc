#include "EventAction.hh"
#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"

using namespace std;

EventAction::EventAction()
	: G4UserEventAction(),
	fTotalEdep(0.),
	fTotalTrackLength(0.)
{
}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*)
{
	// Initializing counters at the beginning of each event
	fTotalEdep = 0.0;
	fTotalTrackLength = 0.0;
	for (int i = 0; i < 4; i++) fScintHit[i] = false;
}

void EventAction::EndOfEventAction(const G4Event*)
{
	G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
	//ofstream out("output.txt", ios::app);
	//out << fTotalEdep << " " << fTotalTrackLength << endl;
    //out.close();
	//Counting muons per theta 
	analysisManager->FillH1(1, fTheta / deg);
	//If the muon passed throw all 4 scintillators, 
    if (fScintHit[0] && fScintHit[1] && fScintHit[2] && fScintHit[3]) {
        analysisManager->FillH1(0, fTheta / deg);
    }
}