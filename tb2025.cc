#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"

#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include "G4PhysListFactory.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisExecutive.hh"

#ifdef G4MULTITHREADED
#include "G4MTRunManager.hh"
#else
#include "G4RunManager.hh"
#endif

int main(int argc, char** argv)
{
  G4cout << "Starting application ..."  << G4endl;

  G4UIExecutive* ui = 0;
  if ( argc == 1 ) {
    ui = new G4UIExecutive(argc, argv);
  }


  // Run manager
  #ifdef G4MULTITHREADED
    G4MTRunManager* runManager = new G4MTRunManager;
    runManager->SetNumberOfThreads((G4Threading::G4GetNumberOfCores())/3);
    G4cout << "Multithreaded" << G4endl;
  #else
    G4RunManager* runManager = new G4RunManager;
    G4cout << "Single threaded" << G4endl;
  #endif


  // Run manager
  // G4RunManager * runManager = new G4RunManager;

  // Mandatory initialization classes
  runManager->SetUserInitialization(new DetectorConstruction);

  // Physics list
   G4PhysListFactory factory;
   G4VModularPhysicsList *physicsList = factory.GetReferencePhysList("FTFP_BERT");
   runManager->SetUserInitialization(physicsList);

  // Optional user action classes
  runManager->SetUserInitialization(new ActionInitialization());

  // Initialize G4 kernel
  runManager->Initialize();

  // Initialize visualization
  G4VisManager* visManager = new G4VisExecutive;
  visManager->Initialize();

  // Get the pointer to the User Interface manager
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  // Process macro or start UI session
  if ( ! ui ) {
    // batch mode
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command+fileName);
  }
  else {
    // interactive mode
    UImanager->ApplyCommand("/control/execute ogl.mac");
    ui->SessionStart();
    delete ui;
  }

  // Delete the managers
  delete visManager;
  delete runManager;

  G4cout << "Application successfuly closed!"  << G4endl;

  return 0;
}
