#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ROFFractureGameMode.generated.h"
UCLASS(Blueprintable)
class REALORFAKE_API AROFFractureGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AROFFractureGameMode();
    virtual void StartPlay() override;
    UPROPERTY() TObjectPtr<class AROFFractureMonster> Monster;
    bool bEncounterCleared = false;
};
