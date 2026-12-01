#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ROFCombatCharacter.generated.h"

class UAnimSequence;
UCLASS(Abstract)
class REALORFAKE_API AROFCombatCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AROFCombatCharacter();
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat") float Health = 100.f;
    float LastHitTime = -100.f;
    virtual float TakeDamage(float Amount, FDamageEvent const& Event, AController* InstigatorController, AActor* Source) override;
protected:
    UPROPERTY(EditDefaultsOnly, Category="Combat") float AttackDamage = 25.f;
    UPROPERTY(EditDefaultsOnly, Category="Combat") float AttackReach = 145.f;
    UPROPERTY(EditDefaultsOnly, Category="Combat") float AttackInterval = .55f;
    void Strike(FVector Direction, TSubclassOf<AROFCombatCharacter> TargetClass);
    virtual void OnDefeated();
private:
    UPROPERTY() TObjectPtr<UAnimSequence> AttackAnimation;
    float NextAttack = 0.f;
};
