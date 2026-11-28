#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROFInteractable.h"
#include "ROFPortal.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UPointLightComponent;
UCLASS(Blueprintable)
class REALORFAKE_API AROFPortal : public AActor, public IROFInteractable
{
	GENERATED_BODY()
public:
	AROFPortal();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UBoxComponent> InteractionBounds;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Core;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TArray<TObjectPtr<UStaticMeshComponent>> Fragments;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Glow;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Portal") bool bReturnToOffice = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Portal") FName EventId = TEXT("CASE001_FRACTURE_PORTAL");
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Portal") TSoftObjectPtr<UWorld> Destination;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Portal", meta=(ClampMin="0",ClampMax="6")) float DistortionAmplitude = 2.f;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly) bool bTravelRequested = false;
	virtual bool CanInteract_Implementation(APlayerController* Player) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual void Interact_Implementation(APlayerController* Player) override;
	virtual void Tick(float DeltaSeconds) override;
private:
	float Age = 0;
};
