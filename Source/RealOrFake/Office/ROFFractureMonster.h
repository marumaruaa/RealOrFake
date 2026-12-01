#pragma once
#include "ROFCombatCharacter.h"
#include "ROFFractureMonster.generated.h"

UCLASS()
class REALORFAKE_API AROFFractureMonster : public AROFCombatCharacter
{
    GENERATED_BODY()
public:
    AROFFractureMonster();
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void OnDefeated() override;
};
