#include "ROFFractureGameMode.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFPlayerController.h"
#include "ROFCombatHUD.h"
#include "ROFFractureMonster.h"
#include "NavigationSystem.h"
#include "GameFramework/WorldSettings.h"

namespace
{
    struct FGuardRoom
    {
        const TCHAR* Name;
        FVector2D Center;
        FVector2D Extent;
        FVector2D Posts[2];
    };
    const FGuardRoom Rooms[] = {
        {TEXT("EAST A"), {2600,-1000}, {1000,780}, {{2390,-1010},{2770,-1080}}},
        {TEXT("EAST B"), {2600,1000}, {1000,850}, {{2430,920},{2780,1120}}},
        {TEXT("CENTRAL HALL"), {0,0}, {1080,1030}, {{-350,-600},{-30,-680}}}
    };
}

AROFFractureGameMode::AROFFractureGameMode()
{
    DefaultPawnClass = AROFThirdPersonCharacter::StaticClass();
    HUDClass = AROFCombatHUD::StaticClass();
    PlayerControllerClass = AROFPlayerController::StaticClass();
}

void AROFFractureGameMode::StartPlay()
{
    Super::StartPlay();
    if (GetWorld()->GetWorldSettings()->ActorHasTag(TEXT("SuspendFieldPopulation")))
    {
        Remaining = 0;
        return;
    }
    auto* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    for (int32 Zone=0; Zone<UE_ARRAY_COUNT(Rooms); ++Zone)
    {
        for (int32 Seat=0; Seat<2; ++Seat)
        {
            FNavLocation Floor;
            const FVector Post(Rooms[Zone].Posts[Seat],30);
            if (Nav && Nav->ProjectPointToNavigation(Post,Floor,FVector(100,100,100)))
            {
                auto* Guard = GetWorld()->SpawnActor<AROFFractureMonster>(Floor.Location+FVector(0,0,90),FRotator(0,180,0));
                if (Guard)
                {
                    Guard->AssignPost(Zone,Seat);
                    Guards.Add(Guard);
                    continue;
                }
            }
            UE_LOG(LogTemp,Error,TEXT("ROF failed to place guard in %s at post %d"),Rooms[Zone].Name,Seat);
        }
    }
}

int32 AROFFractureGameMode::ZoneAt(FVector Position) const
{
    if (Position.Z > 410 || Position.Z < -100) return INDEX_NONE;
    for (int32 Index=0; Index<UE_ARRAY_COUNT(Rooms); ++Index)
    {
        const FVector2D Delta = FVector2D(Position)-Rooms[Index].Center;
        if (FMath::Abs(Delta.X)<=Rooms[Index].Extent.X && FMath::Abs(Delta.Y)<=Rooms[Index].Extent.Y) return Index;
    }
    return INDEX_NONE;
}

FString AROFFractureGameMode::ZoneName(int32 Zone) const
{
    return Zone>=0 && Zone<UE_ARRAY_COUNT(Rooms) ? Rooms[Zone].Name : TEXT("");
}

int32 AROFFractureGameMode::LivingInZone(int32 Zone) const
{
    int32 Count=0;
    for (const auto& Guard : Guards)
        if (IsValid(Guard) && Guard->ZoneIndex==Zone && Guard->Health>0) ++Count;
    return Count;
}

bool AROFFractureGameMode::CanAttack() const
{
    if (GetWorld()->GetTimeSeconds()<NextGroupAttack) return false;
    for (const auto& Guard : Guards)
        if (IsValid(Guard) && Guard->Action==EROFCombatAction::Attack) return false;
    return true;
}

void AROFFractureGameMode::AttackEnded()
{
    NextGroupAttack = GetWorld()->GetTimeSeconds()+.65f;
}

void AROFFractureGameMode::GuardDefeated(AROFFractureMonster* Guard)
{
    if (Guards.Remove(Guard)>0)
    {
        --Remaining;
        bEncounterCleared = Remaining==0;
    }
}
