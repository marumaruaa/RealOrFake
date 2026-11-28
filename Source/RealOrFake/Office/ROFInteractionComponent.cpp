#include "ROFInteractionComponent.h"
#include "ROFInteractable.h"
#include "ROFPlayerController.h"
#include "Engine/World.h"

UROFInteractionComponent::UROFInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UROFInteractionComponent::RefreshFocus()
{
	ClearFocus();
	APlayerController* Player = Cast<APlayerController>(GetOwner());
	const AROFPlayerController* OfficePlayer = Cast<AROFPlayerController>(Player);
	if (!Player || !Player->IsLocalController() || !Player->GetPawn() ||
		(OfficePlayer && OfficePlayer->IsWorkOpen()) || !GetWorld()) return;

	FVector Origin;
	FRotator Rotation;
	Player->GetPlayerViewPoint(Origin, Rotation);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ROFInteraction), false);
	Params.AddIgnoredActor(Player->GetPawn());
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Origin,
		Origin + Rotation.Vector() * FMath::Max(1.f, InteractionDistance), ECC_Visibility, Params))
	{
		AActor* Candidate = Hit.GetActor();
		if (IsValid(Candidate) && Candidate->Implements<UROFInteractable>() &&
			IROFInteractable::Execute_CanInteract(Candidate, Player))
		{
			FocusedActor = Candidate;
		}
	}
}

bool UROFInteractionComponent::TryInteract()
{
	// Retrace at the time of input: stale focus cannot bypass range or occlusion.
	RefreshFocus();
	if (!IsValid(FocusedActor)) return false;
	IROFInteractable::Execute_Interact(FocusedActor, Cast<APlayerController>(GetOwner()));
	return true;
}

void UROFInteractionComponent::ClearFocus() { FocusedActor = nullptr; }

FText UROFInteractionComponent::GetPrompt() const
{
	return IsValid(FocusedActor) ? IROFInteractable::Execute_GetInteractionPrompt(FocusedActor) : FText::GetEmpty();
}
