#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "Randomize.hh"
#include <cmath>
#include "EventAction.hh"
using namespace std;

PrimaryGeneratorAction::PrimaryGeneratorAction(EventAction* eventAction)
	: G4VUserPrimaryGeneratorAction(),
	fParticleGun(nullptr),
	fEventAction(eventAction)
{
	// Creating the particle gun object
	fParticleGun = new G4ParticleGun(1);

	// Calling the G4particeTable
	G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();

	// Definition of the muon
	G4ParticleDefinition* particle = particleTable->FindParticle("mu-");

	// Config of the particle
	fParticleGun->SetParticleDefinition(particle);

}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
	// Memory reset
	delete fParticleGun;
}

//Initialisation of the first step
void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
	//Implementing flat energy spectrum between emin and emax
	//Here because of the multithreaded mode
	G4double emin = 20 * MeV;
	G4double emax = 1000 * MeV;
    G4double energy = emin + G4UniformRand() * (emax - emin);
    fParticleGun->SetParticleEnergy(energy);
	//Config of the shooting direction and particle gun position
	//Implementing flat zenith angle distibution between the inclination angle and the maximal angle
	//Inclination angle 
	G4double theta0 = 0 * rad;
	//Max angle s
	G4double Dtheta = 1.15 * rad;
	//Randomising cos(theta) (see uniform sampling of a sphere)
	G4double Ctheta = cos(Dtheta) + G4UniformRand() * (1-cos(Dtheta));
	G4double theta = theta0 + acos(Ctheta);
	//Saving the zenith angle 
    fEventAction->SetTheta(theta);
	//Implementing flat azimuthal angle distibution
	//Max angle 
	G4double Dphi =  twopi * rad;
	G4double phi = G4UniformRand() * Dphi;
	fParticleGun->SetParticleMomentumDirection(G4ThreeVector(sin(pi-theta)*sin(phi), cos(pi-theta), sin(pi-theta)*cos(phi)));
	//Implementing flat x distibution 
	G4double xposmin = -23.5 * cm;
	G4double xposmax = 23.5 * cm;
	G4double xpos = xposmin + G4UniformRand() * (xposmax - xposmin);
	//Implementing flat z distibution 
    G4double zposmin = -47 * cm;
	G4double zposmax = 47 * cm;
	G4double zpos = zposmin + G4UniformRand() * (zposmax - zposmin);

	fParticleGun->SetParticlePosition(G4ThreeVector(xpos, 23.5 * cm, zpos));
	
	fParticleGun->GeneratePrimaryVertex(anEvent);

}