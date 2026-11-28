#include "ROFPortal.h"
#include "ROFStoryState.h"
#include "ROFPlayerController.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"

AROFPortal::AROFPortal()
{
	PrimaryActorTick.bCanEverTick = true;
	InteractionBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBounds"));
	SetRootComponent(InteractionBounds);
	InteractionBounds->SetBoxExtent(FVector(18,78,115));
	InteractionBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionBounds->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Black(TEXT("/Game/RealOrFake/Fracture/M_PortalCore"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlowMaterial(TEXT("/Game/RealOrFake/Fracture/M_PortalGlow"));
	Core = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlackCore"));
	Core->SetupAttachment(RootComponent);
	Core->SetStaticMesh(Sphere.Object);
	Core->SetRelativeScale3D(FVector(.14f,1.3f,2.15f));
	Core->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (Black.Succeeded()) Core->SetMaterial(0,Black.Object);
	for (int32 I=0; I<20; ++I)
	{
		auto* Piece = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Crack_%02d"),I));
		Piece->SetupAttachment(RootComponent);
		Piece->SetStaticMesh(Cube.Object);
		Piece->SetRelativeScale3D(FVector(.1f,.13f,.28f));
		Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (GlowMaterial.Succeeded()) Piece->SetMaterial(0,GlowMaterial.Object);
		const float Angle=I*2*PI/20;
		Piece->SetRelativeLocation(FVector(0,FMath::Sin(Angle)*70,FMath::Cos(Angle)*110));
		Piece->SetRelativeRotation(FRotator(0,0,-I*18.f));
		Fragments.Add(Piece);
	}
	Glow=CreateDefaultSubobject<UPointLightComponent>(TEXT("PortalGlow"));
	Glow->SetupAttachment(RootComponent);
	Glow->SetLightColor(FLinearColor(.45f,.015f,1.f));
	Glow->SetIntensity(180);
	Glow->SetAttenuationRadius(240);
	Glow->SetCastShadows(false);
	Destination=TSoftObjectPtr<UWorld>(FSoftObjectPath(TEXT("/Game/RealOrFake/Maps/L_Fracture_Test.L_Fracture_Test")));
}
void AROFPortal::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age+=DeltaSeconds;
	for (int32 I=0;I<Fragments.Num();++I)
	{
		const float Angle=I*2*PI/20;
		const float Offset=FMath::Sin(Age*1.7f+I*2.1f)*FMath::Clamp(DistortionAmplitude,0.f,6.f);
		Fragments[I]->SetRelativeLocation(FVector(Offset,FMath::Sin(Angle)*(70+Offset),FMath::Cos(Angle)*(110+Offset)));
	}
}
bool AROFPortal::CanInteract_Implementation(APlayerController* Player) const
{
	const auto* PC=Cast<AROFPlayerController>(Player);
	const auto* State=GetGameInstance()?GetGameInstance()->GetSubsystem<UROFStoryState>():nullptr;
	return PC && PC->GetPawn() && !PC->IsWorkOpen() && !bTravelRequested && State && !State->bTravelPending &&
		(bReturnToOffice || State->OccurredEvents.Contains(EventId)) &&
		FVector::Dist2D(PC->GetPawn()->GetActorLocation(),GetActorLocation())<=240.f;
}
FText AROFPortal::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(bReturnToOffice?TEXT("E - RETURN TO OFFICE"):TEXT("E - ENTER FRACTURE"));
}
void AROFPortal::Interact_Implementation(APlayerController* Player)
{
	if (!CanInteract_Implementation(Player)) return;
	// PIE remaps soft world references; travel must use the original disk package.
	const FString LevelPackage=UWorld::RemovePIEPrefix(Destination.ToSoftObjectPath().GetLongPackageName());
	if (Destination.IsNull() || !FPackageName::DoesPackageExist(LevelPackage))
	{
		UE_LOG(LogTemp,Error,TEXT("ROF portal destination missing: %s"),*Destination.ToString());
		return;
	}
	bTravelRequested=true;
	GetGameInstance()->GetSubsystem<UROFStoryState>()->bTravelPending=true;
	UGameplayStatics::OpenLevel(this,FName(*LevelPackage));
}
