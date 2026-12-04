#include "ROFOfficeDoor.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AROFOfficeDoor::AROFOfficeDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Frame")));
    LeftPivot = CreateDefaultSubobject<USceneComponent>(TEXT("LeftPivot"));
    RightPivot = CreateDefaultSubobject<USceneComponent>(TEXT("RightPivot"));
    LeftPivot->SetupAttachment(RootComponent);
    RightPivot->SetupAttachment(RootComponent);
    auto Body = [&](const TCHAR* Name, USceneComponent* Parent)
    {
        auto* Box = CreateDefaultSubobject<UBoxComponent>(Name);
        Box->SetupAttachment(Parent);
        Box->SetCollisionProfileName(TEXT("BlockAllDynamic"));
        Box->SetGenerateOverlapEvents(false);
        return Box;
    };
    LeftBody = Body(TEXT("LeftBody"), LeftPivot);
    RightBody = Body(TEXT("RightBody"), RightPivot);
    FocusArea = Body(TEXT("FocusArea"), RootComponent);
    FocusArea->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    FocusArea->SetCollisionResponseToAllChannels(ECR_Ignore);
    FocusArea->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
    FocusArea->SetCanEverAffectNavigation(false);
}

FTransform AROFOfficeDoor::Pose(bool Right, float Value) const
{
    const float Side = Right ? -1.f : 1.f;
    const float Travel = FMath::SmoothStep(0.f,1.f,Value);
    const float X = -Side * (Width * .5f + (bSliding ? Width * .5f * Travel : 0.f));
    return FTransform(FRotator(0,bSliding ? 0.f : Side * SwingSide * 90.f * Travel,0),FVector(X,0,0));
}

void AROFOfficeDoor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    const float Half = Width / (bDouble ? 4.f : 2.f);
    LeftBody->SetBoxExtent(FVector(Half,2,Height*.5f));
    RightBody->SetBoxExtent(LeftBody->GetUnscaledBoxExtent());
    LeftBody->SetRelativeLocation(FVector(Half,0,Height*.5f));
    RightBody->SetRelativeLocation(FVector(-Half,0,Height*.5f));
    RightBody->SetCollisionEnabled(bDouble ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    FocusArea->SetBoxExtent(FVector(Width*.5f,3,Height*.5f));
    FocusArea->SetRelativeLocation(FVector(0,0,Height*.5f));
    ApplyPose();
}

void AROFOfficeDoor::ApplyPose()
{
    LeftPivot->SetRelativeTransform(Pose(false,Alpha));
    RightPivot->SetRelativeTransform(Pose(true,Alpha));
}

bool AROFOfficeDoor::Obstructed(float Value) const
{
    const FCollisionObjectQueryParams Pawns(ECC_Pawn);
    for (int32 Index=0; Index<(bDouble ? 2 : 1); ++Index)
    {
        const auto* Box = Index ? RightBody.Get() : LeftBody.Get();
        const FTransform World = Pose(Index!=0,Value) * GetActorTransform();
        if (GetWorld()->OverlapAnyTestByObjectType(World.TransformPosition(Box->GetRelativeLocation()),
            World.GetRotation(),Pawns,FCollisionShape::MakeBox(Box->GetScaledBoxExtent()),FCollisionQueryParams(TEXT("DoorClearance"),false,this))) return true;
    }
    return false;
}

bool AROFOfficeDoor::CanInteract_Implementation(APlayerController* PC) const
{
    return !bMoving && PC && PC->GetPawn() && FVector::Dist2D(PC->GetPawn()->GetActorLocation(),GetActorLocation()) <= 250.f;
}
FText AROFOfficeDoor::GetInteractionPrompt_Implementation() const
{
    return bOpening ? NSLOCTEXT("OfficeDoor","Close","[E] 문 닫기") : NSLOCTEXT("OfficeDoor","Open","[E] 문 열기");
}
void AROFOfficeDoor::Interact_Implementation(APlayerController* PC)
{
    if (!CanInteract_Implementation(PC)) return;
    bOpening = !bOpening;
    if (bOpening && Alpha == 0.f) SwingSide = GetActorTransform().InverseTransformPosition(PC->GetPawn()->GetActorLocation()).Y > 0 ? -1.f : 1.f;
    bMoving = true;
    SetActorTickEnabled(true);
    if (MechanismSound) UGameplayStatics::PlaySoundAtLocation(this,MechanismSound,GetActorLocation(),.55f,bOpening ? 1.f : .91f);
}
void AROFOfficeDoor::Tick(float Dt)
{
    Super::Tick(Dt);
    const float Target = bOpening ? 1.f : 0.f;
    const float End = FMath::FInterpConstantTo(Alpha,Target,Dt,1.f/.8f);
    while (!FMath::IsNearlyEqual(Alpha,End))
    {
        const float Next = FMath::FInterpConstantTo(Alpha,End,.025f,1.f);
        if (Obstructed(Next))
        {
            if (!bOpening) bOpening = true;
            return;
        }
        Alpha = Next;
        ApplyPose();
    }
    if (FMath::IsNearlyEqual(Alpha,Target)) { bMoving = false; SetActorTickEnabled(false); }
}
