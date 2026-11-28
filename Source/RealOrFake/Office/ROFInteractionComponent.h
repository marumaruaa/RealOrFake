#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ROFInteractionComponent.generated.h"

UCLASS(ClassGroup=(ROF), meta=(BlueprintSpawnableComponent))
class REALORFAKE_API UROFInteractionComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UROFInteractionComponent();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ROF|Interaction", meta=(ClampMin="1", Units="cm"))
	float InteractionDistance = 250.f;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Interaction")
	TObjectPtr<AActor> FocusedActor;
	UFUNCTION(BlueprintCallable, Category="ROF|Interaction")
	void RefreshFocus();
	UFUNCTION(BlueprintCallable, Category="ROF|Interaction")
	bool TryInteract();
	void ClearFocus();
	FText GetPrompt() const;
};
