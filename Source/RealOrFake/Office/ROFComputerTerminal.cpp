#include "ROFComputerTerminal.h"
#include "ROFPlayerController.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "ROFStoryState.h"
#include "ROFPortal.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/Light.h"
#include "Components/LightComponent.h"
#include "Components/WidgetComponent.h"
#include "ROFTerminalPresentationWidgets.h"
#include "Materials/MaterialInterface.h"

AROFComputerTerminal::AROFComputerTerminal()
{
	PrimaryActorTick.bCanEverTick = true;
	TerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TerminalMesh"));
	SetRootComponent(TerminalMesh);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube"));
	if (Cube.Succeeded()) TerminalMesh->SetStaticMesh(Cube.Object);
	TerminalMesh->SetCollisionProfileName(TEXT("BlockAll"));
	TerminalMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	InteractionPrompt = NSLOCTEXT("ROF", "UseComputer", "E - 컴퓨터 사용");
	CinematicRig=CreateDefaultSubobject<USceneComponent>(TEXT("CinematicRig"));
	CinematicRig->SetupAttachment(RootComponent);
	// The monitor's nonuniform scale must not squash camera offsets (units are cm).
	CinematicRig->SetAbsolute(false,false,true);
	SitTarget=CreateDefaultSubobject<USceneComponent>(TEXT("SitTarget"));
	SitTarget->SetupAttachment(CinematicRig); SitTarget->SetRelativeLocation(FVector(0,-115,10));
	LookTarget=CreateDefaultSubobject<USceneComponent>(TEXT("LookTarget"));
	LookTarget->SetupAttachment(CinematicRig); LookTarget->SetRelativeLocation(FVector(0,-6,0));
	ShoulderTarget=CreateDefaultSubobject<USceneComponent>(TEXT("ShoulderTarget"));
	ShoulderTarget->SetupAttachment(CinematicRig); ShoulderTarget->SetRelativeLocation(FVector(-65,-175,50));
	DetailTarget=CreateDefaultSubobject<USceneComponent>(TEXT("DetailTarget"));
	DetailTarget->SetupAttachment(CinematicRig); DetailTarget->SetRelativeLocation(FVector(-65,-75,15));
	MouseTarget=CreateDefaultSubobject<USceneComponent>(TEXT("MouseTarget"));
	MouseTarget->SetupAttachment(CinematicRig); MouseTarget->SetRelativeLocation(FVector(-45,-45,-35));
	MouseProp=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MouseProp"));
	MouseProp->SetupAttachment(MouseTarget); MouseProp->SetRelativeLocation(FVector(0,0,2));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MouseMaterial(TEXT("/Game/RealOrFake/Fracture/M_PortalCore"));
	MouseProp->SetStaticMesh(Sphere.Object); MouseProp->SetRelativeScale3D(FVector(.08f,.12f,.04f));
	if (MouseMaterial.Succeeded()) MouseProp->SetMaterial(0,MouseMaterial.Object);
	MouseProp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MonitorTarget=CreateDefaultSubobject<USceneComponent>(TEXT("MonitorTarget"));
	MonitorTarget->SetupAttachment(CinematicRig); MonitorTarget->SetRelativeLocation(FVector(0,-55,8));
	BootScreen=CreateDefaultSubobject<UWidgetComponent>(TEXT("BootScreen"));
	BootScreen->SetupAttachment(CinematicRig);
	BootScreen->SetRelativeLocation(FVector(0,-5.5f,0));
	BootScreen->SetRelativeRotation(FRotator(0,-90,0));
	BootScreen->SetRelativeScale3D(FVector(.09f));
	BootScreen->SetDrawSize(FVector2D(640,360));
	BootScreen->SetWidgetSpace(EWidgetSpace::World);
	BootScreen->SetTwoSided(true);
	BootScreen->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BootScreen->SetWidgetClass(UROFBootWidget::StaticClass());
	BootScreen->SetVisibility(false);
}

void AROFComputerTerminal::SetBootDisplay(bool bEnabled,float Progress)
{
	BootScreen->SetVisibility(bEnabled);
	if (bEnabled)
	{
		BootScreen->InitWidget();
		if (auto* Widget=Cast<UROFBootWidget>(BootScreen->GetUserWidgetObject())) Widget->SetProgress(Progress);
	}
}

bool AROFComputerTerminal::CanInteract_Implementation(APlayerController* Player) const
{
	const AROFPlayerController* Controller = Cast<AROFPlayerController>(Player);
	return bInteractionEnabled && Controller && !Controller->IsWorkOpen();
}

FText AROFComputerTerminal::GetInteractionPrompt_Implementation() const { return InteractionPrompt; }

void AROFComputerTerminal::Interact_Implementation(APlayerController* Player)
{
	if (CanInteract_Implementation(Player)) Cast<AROFPlayerController>(Player)->OpenWork(this);
}

void AROFComputerTerminal::BeginPlay()
{
	Super::BeginPlay();
	const auto* State=GetGameInstance()->GetSubsystem<UROFStoryState>();
	if (State && State->OccurredEvents.Contains(TEXT("CASE001_FRACTURE_PORTAL"))) EnsurePortal();
}
void AROFComputerTerminal::EnsurePortal()
{
	if (IsValid(SpawnedPortal) || !GetWorld() || GetWorld()->bIsTearingDown) return;
	for (TActorIterator<AROFPortal> It(GetWorld());It;++It)
		if (!It->bReturnToOffice && It->EventId==TEXT("CASE001_FRACTURE_PORTAL")) { SpawnedPortal=*It; return; }
	const FVector Location=GetActorLocation()+GetActorQuat().RotateVector(PortalOffset);
	const FRotator Rotation=(GetActorQuat()*PortalRotation.Quaternion()).Rotator();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnedPortal=GetWorld()->SpawnActor<AROFPortal>(AROFPortal::StaticClass(),Location,Rotation,Params);
}
void AROFComputerTerminal::BeginFracture()
{
	if (IsValid(SpawnedPortal) || DipAge>=0 || GetWorld()->bIsTearingDown) return;
	for (TActorIterator<ALight> It(GetWorld());It;++It)
	{
		ULightComponent* Light=It->GetLightComponent();
		if (Light && Light->Mobility!=EComponentMobility::Static) OriginalLights.Add(Light,Light->Intensity);
	}
	DipAge=0;
}
void AROFComputerTerminal::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (DipAge<0) return;
	DipAge+=DeltaSeconds;
	const float Alpha=FMath::Clamp(DipAge/FMath::Max(1.f,LightDipDuration),0.f,1.f);
	const float Multiplier=1-(1-FMath::Clamp(LightMinimumMultiplier,.35f,1.f))*FMath::Sin(Alpha*PI);
	for (const auto& Pair:OriginalLights) if (Pair.Key.IsValid()) Pair.Key->SetIntensity(Pair.Value*Multiplier);
	if (Alpha>=1) { RestoreLights(); DipAge=-1; EnsurePortal(); }
}
void AROFComputerTerminal::RestoreLights()
{
	for (const auto& Pair:OriginalLights) if (Pair.Key.IsValid()) Pair.Key->SetIntensity(Pair.Value);
	OriginalLights.Empty();
}
void AROFComputerTerminal::EndPlay(const EEndPlayReason::Type Reason)
{
	RestoreLights();
	Super::EndPlay(Reason);
}

