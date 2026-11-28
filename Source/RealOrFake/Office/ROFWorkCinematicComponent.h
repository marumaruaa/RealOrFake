#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ROFWorkCinematicComponent.generated.h"

class AROFComputerTerminal;
class ACameraActor;
class ACharacter;
class UROFCinematicInputWidget;
class UAudioComponent;
class USoundWaveProcedural;
UENUM(BlueprintType)
enum class EROFWorkState : uint8 { Exploring, MovingToChair, SittingDown, UsingComputer, StandingUp, ForcedExit };
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FROFCinematicComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FROFWorkStateChanged, EROFWorkState, State);

/** Camera-only fallback until authored seated/hand animations are available. Never teleports the pawn. */
UCLASS(ClassGroup=(ROF), meta=(BlueprintSpawnableComponent))
class REALORFAKE_API UROFWorkCinematicComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UROFWorkCinematicComponent();
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Cinematic") EROFWorkState State=EROFWorkState::Exploring;
	UPROPERTY(BlueprintAssignable) FROFCinematicComplete OnReady;
	UPROPERTY(BlueprintAssignable) FROFCinematicComplete OnReturned;
	UPROPERTY(BlueprintAssignable) FROFWorkStateChanged OnStateChanged;
	bool Begin(AROFComputerTerminal* InTerminal);
	void BeginExit(bool bForced);
	void ResetPresentation();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
private:
	void SetState(EROFWorkState NewState);
	void GuardInput();
	void RemoveGuard();
	void PlayBootTone();
	bool MoveCamera(const FVector& Position, const FQuat& Rotation, float Fov);
	void CompleteReturn();
	UPROPERTY(Transient) TObjectPtr<ACameraActor> Camera;
	UPROPERTY(Transient) TObjectPtr<UROFCinematicInputWidget> InputGuard;
	UPROPERTY(Transient) TObjectPtr<UAudioComponent> BootAudio;
	UPROPERTY(Transient) TObjectPtr<USoundWaveProcedural> BootTone;
	TWeakObjectPtr<AROFComputerTerminal> Terminal;
	TWeakObjectPtr<ACharacter> Character;
	TWeakObjectPtr<AActor> PreviousView;
	FVector SavedLocation, SegmentLocation;
	FQuat SavedRotation, SegmentRotation;
	FRotator SavedControlRotation;
	float SavedFov=90, SegmentFov=90, Elapsed=0;
	int32 Segment=0;
	bool bWasHidden=false;
	EMovementMode SavedMovementMode=MOVE_Walking;
	uint8 SavedCustomMovementMode=0;
};
