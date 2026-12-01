#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROFInteractable.h"
#include "ROFStorageDoor.generated.h"

UCLASS()
class REALORFAKE_API AROFStorageDoor : public AActor, public IROFInteractable
{
    GENERATED_BODY()
public:
    AROFStorageDoor();
    virtual bool CanInteract_Implementation(APlayerController* Player) const override;
    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual void Interact_Implementation(APlayerController* Player) override;
    virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Panel;
    bool bOpening = false;
    float Progress = 0.f;
};
