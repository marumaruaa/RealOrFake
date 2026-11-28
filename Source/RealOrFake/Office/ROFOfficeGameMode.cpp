#include "ROFOfficeGameMode.h"
#include "ROFPlayerController.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AROFOfficeGameMode::AROFOfficeGameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> FirstPerson(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	if (FirstPerson.Succeeded()) DefaultPawnClass = FirstPerson.Class;
	PlayerControllerClass = AROFPlayerController::StaticClass();
}
