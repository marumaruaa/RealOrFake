#pragma once
#include "CoreMinimal.h"
#include "ROFCombatCharacter.h"
#include "ROFThirdPersonCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;
UCLASS(Blueprintable)
class REALORFAKE_API AROFThirdPersonCharacter : public AROFCombatCharacter
{
	GENERATED_BODY()
public:
	AROFThirdPersonCharacter();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> FollowCamera;
protected:
	virtual void PawnClientRestart() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
private:
	UPROPERTY(VisibleInstanceOnly, Category="Dungeon Camera")
	bool bFirstPerson = true;
	void ToggleView();
	void ApplyView();
    virtual void OnDefeated() override;
    void Attack();
    void Roll();
    virtual void Jump() override;
    virtual void CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult) override;
    void StartSprint();
    void EndSprint();
    FTimerHandle RetryTimer;
	UPROPERTY() TObjectPtr<UInputAction> MoveAction;
	UPROPERTY() TObjectPtr<UInputAction> LookAction;
	UPROPERTY() TObjectPtr<UInputAction> MouseLookAction;
	UPROPERTY() TObjectPtr<UInputAction> JumpAction;
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
};
