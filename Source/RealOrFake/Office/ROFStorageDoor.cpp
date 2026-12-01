#include "ROFStorageDoor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AROFStorageDoor::AROFStorageDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Frame")));
    Panel = CreateDefaultSubobject<USceneComponent>(TEXT("SlidingLeaf"));
    Panel->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Steel(TEXT("/Game/RealOrFake/Dungeon/Materials/MI_DungeonMetal"));
    auto Part = [&](FName Name, FVector Position, FVector Size, bool bSteel)
    {
        auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Mesh->SetupAttachment(Panel);
        Mesh->SetStaticMesh(Cube.Object);
        Mesh->SetRelativeLocation(Position);
        Mesh->SetRelativeScale3D(Size / 100.f);
        if (bSteel) Mesh->SetMaterial(0, Steel.Object);
        Mesh->SetCollisionProfileName(Name == TEXT("Leaf") ? TEXT("BlockAllDynamic") : TEXT("NoCollision"));
        Mesh->SetCanEverAffectNavigation(false);
    };
    Part(TEXT("Leaf"), FVector(0,0,114), FVector(7,155,228), true);
    Part(TEXT("KickPlate"), FVector(-4,0,22), FVector(1,145,37), false);
    Part(TEXT("PullTop"), FVector(-7,53,116), FVector(7,3,3), false);
    Part(TEXT("PullBottom"), FVector(-7,53,91), FVector(7,3,3), false);
    Part(TEXT("Pull"), FVector(-11,53,103.5), FVector(3,3,28), false);
}
bool AROFStorageDoor::CanInteract_Implementation(APlayerController* Player) const
{
    return !bOpening && Player && Player->GetPawn() &&
        FVector::Dist2D(Player->GetPawn()->GetActorLocation(), GetActorLocation()) < 290.f;
}
FText AROFStorageDoor::GetInteractionPrompt_Implementation() const
{
    return NSLOCTEXT("StorageRoom", "OpenDoor", "[E] Open corridor door");
}
void AROFStorageDoor::Interact_Implementation(APlayerController* Player)
{
    if (!CanInteract_Implementation(Player)) return;
    bOpening = true;
    SetActorTickEnabled(true);
}
void AROFStorageDoor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Progress = FMath::Min(1.f, Progress + DeltaSeconds / .85f);
    Panel->SetRelativeLocation(FVector(0,-162.f*FMath::SmoothStep(0.f,1.f,Progress),0));
    if (Progress >= 1.f) SetActorTickEnabled(false);
}
