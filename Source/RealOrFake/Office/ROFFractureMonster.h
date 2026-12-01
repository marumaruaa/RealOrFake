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
    void AssignPost(int32 Zone, int32 Seat);
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) int32 ZoneIndex = INDEX_NONE;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) FVector Home;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) bool bEngaged = false;
protected:
    virtual void OnDefeated() override;
private:
    void WalkTo(class AAIController& AI, FVector Goal);
    FVector LastGoal = FVector::ZeroVector;
    int32 FormationSide = 1;
    float NextDecision = 0.f;
    float LastSight = -100.f;
    float NextPersonalAttack = 0.f;
    bool bWasAttacking = false;
};
