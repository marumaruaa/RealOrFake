#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ROFCombatCharacter.generated.h"

class UAnimSequence;
class UAnimMontage;
class USoundBase;
class UPointLightComponent;

UENUM(BlueprintType)
enum class EROFCombatAction : uint8 { Ready, Attack, Dodge, Hit, Dead };

USTRUCT(BlueprintType)
struct FROFStrike
{
    GENERATED_BODY()
    UPROPERTY(EditDefaultsOnly) TObjectPtr<UAnimSequence> Clip;
    UPROPERTY(EditDefaultsOnly) FName ContactBone;
    // Seconds in the source clip, independent of playback speed and hitstop.
    UPROPERTY(EditDefaultsOnly) float ContactStart = .34f;
    UPROPERTY(EditDefaultsOnly) float ContactEnd = .51f;
    UPROPERTY(EditDefaultsOnly) float BufferStart = .32f;
    UPROPERTY(EditDefaultsOnly) float ChainAt = .78f;
    UPROPERTY(EditDefaultsOnly) float Rate = 1.2f;
};

UCLASS(Abstract)
class REALORFAKE_API AROFCombatCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AROFCombatCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
        FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
    virtual float TakeDamage(float Amount, FDamageEvent const& Event, AController* InstigatorController, AActor* Source) override;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat") float Health = 100.f;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat") EROFCombatAction Action = EROFCombatAction::Ready;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat") int32 StrikeIndex = 0;
    float LastHitTime = -100.f;
protected:
    UPROPERTY(EditDefaultsOnly, Category="Combat") float AttackDamage = 25.f;
    UPROPERTY(EditDefaultsOnly, Category="Combat") float AttackReach = 145.f;
    UPROPERTY(EditDefaultsOnly, Category="Combat") TArray<FROFStrike> Strikes;
    UPROPERTY(EditDefaultsOnly, Category="Combat") TObjectPtr<UAnimSequence> RollClip;
    UPROPERTY(EditDefaultsOnly, Category="Combat") TObjectPtr<UAnimSequence> HitClip;
    UPROPERTY(EditDefaultsOnly, Category="Combat") TObjectPtr<UAnimSequence> DeathClip;
    float LastImpactTime = -100.f;
    void Strike(FVector Direction, TSubclassOf<AROFCombatCharacter> TargetClass);
    void Dodge(FVector Direction);
    virtual void OnDefeated();
    virtual void BeginPlay() override;
private:
    bool PlayAction(UAnimSequence* Clip, EROFCombatAction NewAction, float Rate);
    void StartStrike(int32 Index, FVector Direction);
    void TraceContact(const FROFStrike& Step);
    void HitStop();
    float ClipTime() const;
    UPROPERTY() TObjectPtr<UAnimMontage> ActiveMontage;
    UPROPERTY() TSubclassOf<AROFCombatCharacter> TargetType;
    UPROPERTY() TObjectPtr<UPointLightComponent> ImpactLight;
    UPROPERTY() TObjectPtr<USoundBase> SwingSound;
    UPROPERTY() TObjectPtr<USoundBase> ImpactSound;
    FVector AttackHeading = FVector::ForwardVector;
    FRotator DodgeHeading = FRotator::ZeroRotator;
    TOptional<float> BlockedRollScale;
    void RestoreRollMotion();
    FVector BufferedHeading = FVector::ZeroVector;
    float PreviousTime = 0.f;
    float NextActionTime = 0.f;
    bool bContactSpent = false;
    FTimerHandle HitStopTimer;
};
