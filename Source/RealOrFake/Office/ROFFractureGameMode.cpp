#include "ROFFractureGameMode.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFPlayerController.h"
#include "ROFCombatHUD.h"
#include "ROFFractureMonster.h"
AROFFractureGameMode::AROFFractureGameMode()
{
	DefaultPawnClass=AROFThirdPersonCharacter::StaticClass();
    HUDClass = AROFCombatHUD::StaticClass();
	PlayerControllerClass=AROFPlayerController::StaticClass();
}
void AROFFractureGameMode::StartPlay()
{
    Super::StartPlay();
    // First-floor Encounter_RightA marker in L_Fracture_Test.
    Monster = GetWorld()->SpawnActor<AROFFractureMonster>(FVector(2600,-1000,100), FRotator(0,180,0));
}
