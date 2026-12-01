#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ROFFractureGameMode.generated.h"

class AROFFractureMonster;
UCLASS(Blueprintable)
class REALORFAKE_API AROFFractureGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AROFFractureGameMode();
    virtual void StartPlay() override;
    int32 ZoneAt(FVector Position) const;
    FString ZoneName(int32 Zone) const;
    int32 LivingInZone(int32 Zone) const;
    bool CanAttack() const;
    void AttackEnded();
    void GuardDefeated(AROFFractureMonster* Guard);
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) int32 Remaining = 6;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) bool bEncounterCleared = false;
private:
    UPROPERTY() TArray<TObjectPtr<AROFFractureMonster>> Guards;
    float NextGroupAttack = 0;
};
