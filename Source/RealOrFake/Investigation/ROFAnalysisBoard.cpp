#include "ROFAnalysisBoard.h"
#include "Office/ROFPlayerController.h"
bool AROFAnalysisBoard::CanInteract_Implementation(APlayerController *Player) const
{
    auto *PC = Cast<AROFPlayerController>(Player);
    return PC && PC->GetPawn() && !PC->FieldPanel && !PC->IsWorkOpen() && GetDistanceTo(PC->GetPawn()) < 250;
}
FText AROFAnalysisBoard::GetInteractionPrompt_Implementation() const
{
    return FText::FromString(TEXT("E  ·  사건 분석 보드"));
}
void AROFAnalysisBoard::Interact_Implementation(APlayerController *Player)
{
    if (CanInteract_Implementation(Player))
        CastChecked<AROFPlayerController>(Player)->OpenField(nullptr, true);
}
