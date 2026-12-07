#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"

class EventAction : public G4UserEventAction
{
public:
    EventAction();
    virtual ~EventAction();

    virtual void BeginOfEventAction(const G4Event* event) override;
    virtual void EndOfEventAction(const G4Event* event) override; 
    //Saving theta hit angle
    void SetTheta(G4double theta) { fTheta = theta; }
    //True if all 4 scintillators are touched
    void MarkScintHit(G4int id) { if (id >= 0 && id < 4) fScintHit[id] = true; }

    void AddEdep(G4double edep) { fTotalEdep += edep; }
    void AddTrackLength(G4double length) { fTotalTrackLength += length; }

    G4double fTotalEdep;
    G4double fTotalTrackLength;
    private:
    G4double fTheta;

    G4bool fScintHit[4] = {false, false, false, false};
};

#endif