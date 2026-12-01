#pragma once
#include "GameFramework/HUD.h"
#include "ROFCombatHUD.generated.h"

UCLASS()
class AROFCombatHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    void DrawHealth(const FString& Label, float X, float Y, float Width, const class AROFCombatCharacter* Fighter);
};
