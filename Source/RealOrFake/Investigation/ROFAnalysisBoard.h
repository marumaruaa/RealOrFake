#pragma once
#include "Engine/StaticMeshActor.h"
#include "Office/ROFInteractable.h"
#include "ROFAnalysisBoard.generated.h"

UCLASS()
class AROFAnalysisBoard : public AStaticMeshActor, public IROFInteractable
{
    GENERATED_BODY()
  public:
    virtual bool CanInteract_Implementation(APlayerController *Player) const override;
    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual void Interact_Implementation(APlayerController *Player) override;
};
