#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROFInteractable.h"
#include "ROFComputerTerminal.generated.h"

class UStaticMeshComponent;
class UROFCaseData;
class AROFPortal;
class ULightComponent;
class USceneComponent;
class UWidgetComponent;
class USoundBase;

UCLASS(Blueprintable)
class REALORFAKE_API AROFComputerTerminal : public AActor, public IROFInteractable
{
	GENERATED_BODY()
public:
	AROFComputerTerminal();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Terminal")
	TObjectPtr<UStaticMeshComponent> TerminalMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ROF|Terminal")
	bool bInteractionEnabled = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ROF|Terminal")
	FText InteractionPrompt;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Cases")
	TArray<TObjectPtr<UROFCaseData>> Cases;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> CinematicRig;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> SitTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> LookTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> ShoulderTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> DetailTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> MouseTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USceneComponent> MonitorTarget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<UWidgetComponent> BootScreen;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<UStaticMeshComponent> MouseProp;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Cinematic", meta=(ClampMin="3",ClampMax="8")) float EntryDuration=4.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Cinematic", meta=(ClampMin="1",ClampMax="3")) float ExitDuration=2.2f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Cinematic", meta=(ClampMin="0.1",ClampMax="1")) float ForcedExitDuration=.35f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<USoundBase> BootSound;
	void SetBootDisplay(bool bEnabled, float Progress=0);
	// Centimeters in the terminal's rotation frame; independent of monitor mesh scale.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Fracture") FVector PortalOffset = FVector(180,-120,-5);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Fracture") FRotator PortalRotation = FRotator(0,0,0);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Fracture", meta=(ClampMin="0.35",ClampMax="1")) float LightMinimumMultiplier = .65f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ROF|Fracture", meta=(ClampMin="1",ClampMax="4")) float LightDipDuration = 1.5f;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Fracture") TObjectPtr<AROFPortal> SpawnedPortal;
	void BeginFracture();
	virtual void Tick(float DeltaSeconds) override;
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
private:
	void EnsurePortal();
	void RestoreLights();
	TMap<TWeakObjectPtr<ULightComponent>,float> OriginalLights;
	float DipAge = -1;
	virtual bool CanInteract_Implementation(APlayerController* Player) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual void Interact_Implementation(APlayerController* Player) override;
};
