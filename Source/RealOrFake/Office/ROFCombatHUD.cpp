#include "ROFCombatHUD.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFFractureMonster.h"
#include "ROFFractureGameMode.h"
#include "Engine/Canvas.h"

void AROFCombatHUD::DrawHealth(const FString& Label, float X, float Y, float Width, const AROFCombatCharacter* Fighter)
{
    const bool Hit = GetWorld()->GetTimeSeconds() - Fighter->LastHitTime < .35f;
    DrawRect(FLinearColor::Black, X, Y, Width, 12);
    DrawRect(Hit ? FLinearColor::White : FLinearColor(.8f,.12f,.08f), X+2, Y+2, (Width-4)*Fighter->Health/100.f, 8);
    DrawText(FString::Printf(TEXT("%s  %.0f / 100"), *Label, Fighter->Health), FLinearColor::White, X, Y-22);
}

void AROFCombatHUD::DrawHUD()
{
    Super::DrawHUD();
    const auto* Player = Cast<AROFThirdPersonCharacter>(GetOwningPawn());
    const auto* Mode = GetWorld()->GetAuthGameMode<AROFFractureGameMode>();
    if (!Canvas || !Player || !Mode) return;
    DrawHealth(TEXT("QUINN"), 32, Canvas->ClipY-48, 200, Player);
    if (Player->Health <= 0 || Mode->bEncounterCleared)
        DrawText(Player->Health <= 0 ? TEXT("DEFEATED - RETRYING") : TEXT("COMBAT COMPLETE"), FLinearColor::White, Canvas->ClipX*.4f, Canvas->ClipY*.25f, nullptr, 1.5f);
    else if (IsValid(Mode->Monster) && Player->GetDistanceTo(Mode->Monster) < 1500)
        DrawHealth(TEXT("FRACTURE GUARD"), Canvas->ClipX*.5f-110, 60, 220, Mode->Monster);
}
