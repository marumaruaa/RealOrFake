#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ROFThirdPersonCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;
UCLASS(Blueprintable)
class REALORFAKE_API AROFThirdPersonCharacter : public ACharacter
{
	GENERATED_BODY()
public:
	AROFThirdPersonCharacter();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> FollowCamera;
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
private:
	UPROPERTY() TObjectPtr<UInputAction> MoveAction;
	UPROPERTY() TObjectPtr<UInputAction> LookAction;
	UPROPERTY() TObjectPtr<UInputAction> MouseLookAction;
	UPROPERTY() TObjectPtr<UInputAction> JumpAction;
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
};
