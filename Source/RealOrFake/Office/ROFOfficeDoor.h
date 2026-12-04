#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROFInteractable.h"
#include "ROFOfficeDoor.generated.h"

class UBoxComponent;
class USoundBase;

UCLASS()
class REALORFAKE_API AROFOfficeDoor : public AActor, public IROFInteractable
{
    GENERATED_BODY()
public:
    AROFOfficeDoor();
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual bool CanInteract_Implementation(APlayerController* Player) const override;
    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual void Interact_Implementation(APlayerController* Player) override;
    UPROPERTY(EditAnywhere, Category="Door") float Width = 100;
    UPROPERTY(EditAnywhere, Category="Door") float Height = 220;
    UPROPERTY(EditAnywhere, Category="Door") bool bDouble = false;
    UPROPERTY(EditAnywhere, Category="Door") bool bSliding = false;
    UPROPERTY(EditAnywhere, Category="Door") TObjectPtr<USoundBase> MechanismSound;
    UPROPERTY(VisibleAnywhere, Category="Door") TObjectPtr<USceneComponent> LeftPivot;
    UPROPERTY(VisibleAnywhere, Category="Door") TObjectPtr<USceneComponent> RightPivot;
private:
    UPROPERTY() TObjectPtr<UBoxComponent> LeftBody;
    UPROPERTY() TObjectPtr<UBoxComponent> RightBody;
    UPROPERTY() TObjectPtr<UBoxComponent> FocusArea;
    float Alpha = 0;
    float SwingSide = 1;
    bool bOpening = false;
    bool bMoving = false;
    FTransform Pose(bool bRight, float Value) const;
    bool Obstructed(float Value) const;
    void ApplyPose();
};
