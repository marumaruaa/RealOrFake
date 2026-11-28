#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ROFInteractable.generated.h"

class APlayerController;

UINTERFACE(BlueprintType)
class REALORFAKE_API UROFInteractable : public UInterface
{
	GENERATED_BODY()
};

/** Shared contract for terminals, documents, doors, and other usable actors. */
class REALORFAKE_API IROFInteractable
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="ROF|Interaction")
	bool CanInteract(APlayerController* Player) const;
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="ROF|Interaction")
	FText GetInteractionPrompt() const;
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="ROF|Interaction")
	void Interact(APlayerController* Player);
};
