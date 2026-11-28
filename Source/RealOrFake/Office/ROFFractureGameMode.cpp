#include "ROFFractureGameMode.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFPlayerController.h"
AROFFractureGameMode::AROFFractureGameMode()
{
	DefaultPawnClass=AROFThirdPersonCharacter::StaticClass();
	PlayerControllerClass=AROFPlayerController::StaticClass();
}
