#include "ROFThirdPersonCharacter.h"
#include "ROFFractureMonster.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimInstance.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "UObject/ConstructorHelpers.h"

AROFThirdPersonCharacter::AROFThirdPersonCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(34,96);
	bUseControllerRotationYaw=false;
	GetCharacterMovement()->bOrientRotationToMovement=true;
	GetCharacterMovement()->RotationRate=FRotator(0,540,0);
	GetCharacterMovement()->MaxWalkSpeed=450;
	GetCharacterMovement()->JumpZVelocity=500;
	CameraBoom=CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength=320;
	CameraBoom->SetRelativeLocation(FVector(0,0,65));
	// Offset the camera at the arm endpoint so the collision sweep includes the shoulder offset.
	CameraBoom->SocketOffset=FVector(0,55,10);
	CameraBoom->bUsePawnControlRotation=true;
	CameraBoom->bDoCollisionTest=true;
	CameraBoom->ProbeChannel=ECC_Camera;
	CameraBoom->ProbeSize=15.f;
	CameraBoom->bEnableCameraLag=true;
	CameraBoom->CameraLagSpeed=12.f;
	CameraBoom->CameraLagMaxDistance=35.f;
	FollowCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom,USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation=false;
	// Temporary female mannequin; replace this mesh/AnimBP in the ROF Blueprint when the office-worker asset is available.
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> Body(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple"));
	static ConstructorHelpers::FClassFinder<UAnimInstance> Anim(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"));
	GetMesh()->SetSkeletalMesh(Body.Object);
	GetMesh()->SetRelativeLocation(FVector(0,0,-96));
	GetMesh()->SetRelativeRotation(FRotator(0,-90,0));
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetOwnerNoSee(false);
	GetMesh()->SetOnlyOwnerSee(false);
	GetMesh()->SetAnimInstanceClass(Anim.Class);
	static ConstructorHelpers::FObjectFinder<UInputAction> MoveAsset(TEXT("/Game/Input/Actions/IA_Move"));
	static ConstructorHelpers::FObjectFinder<UInputAction> LookAsset(TEXT("/Game/Input/Actions/IA_Look"));
	static ConstructorHelpers::FObjectFinder<UInputAction> MouseAsset(TEXT("/Game/Input/Actions/IA_MouseLook"));
	static ConstructorHelpers::FObjectFinder<UInputAction> JumpAsset(TEXT("/Game/Input/Actions/IA_Jump"));
	MoveAction=MoveAsset.Object; LookAction=LookAsset.Object; MouseLookAction=MouseAsset.Object; JumpAction=JumpAsset.Object;
}
void AROFThirdPersonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindKey(EKeys::V, IE_Pressed, this, &AROFThirdPersonCharacter::ToggleView);
    PlayerInputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &AROFThirdPersonCharacter::Attack);
    PlayerInputComponent->BindKey(EKeys::LeftAlt, IE_Pressed, this, &AROFThirdPersonCharacter::Roll);
    PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Pressed, this, &AROFThirdPersonCharacter::StartSprint);
    PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Released, this, &AROFThirdPersonCharacter::EndSprint);
	if (auto* Input=Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AROFThirdPersonCharacter::Move);
		Input->BindAction(LookAction,ETriggerEvent::Triggered,this,&AROFThirdPersonCharacter::Look);
		Input->BindAction(MouseLookAction,ETriggerEvent::Triggered,this,&AROFThirdPersonCharacter::Look);
		Input->BindAction(JumpAction,ETriggerEvent::Started,this,&ACharacter::Jump);
		Input->BindAction(JumpAction,ETriggerEvent::Completed,this,&ACharacter::StopJumping);
	}
}
void AROFThirdPersonCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller || Action != EROFCombatAction::Ready) return;
	const FVector2D Axis=Value.Get<FVector2D>();
	const FRotator Heading(0,Controller->GetControlRotation().Yaw,0);
	AddMovementInput(Heading.Vector(),Axis.Y);
	AddMovementInput(FRotationMatrix(Heading).GetUnitAxis(EAxis::Y),Axis.X);
}
void AROFThirdPersonCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis=Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X); AddControllerPitchInput(Axis.Y);
}

void AROFThirdPersonCharacter::Attack()
{
    if (Controller) Strike(FRotator(0, Controller->GetControlRotation().Yaw, 0).Vector(), AROFFractureMonster::StaticClass());
}
void AROFThirdPersonCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = 700;
}
void AROFThirdPersonCharacter::Jump()
{
    if (Action == EROFCombatAction::Ready) Super::Jump();
}
void AROFThirdPersonCharacter::Roll()
{
    auto* PC = Cast<APlayerController>(Controller);
    if (!PC) return;
    const FRotator Heading(0, PC->GetControlRotation().Yaw, 0);
    const int32 Forward = int32(PC->IsInputKeyDown(EKeys::W)) - int32(PC->IsInputKeyDown(EKeys::S));
    const int32 Right = int32(PC->IsInputKeyDown(EKeys::D)) - int32(PC->IsInputKeyDown(EKeys::A));
    const FVector Direction = Heading.Vector()*Forward + FRotationMatrix(Heading).GetUnitAxis(EAxis::Y)*Right;
    Dodge(Direction.IsNearlyZero() ? -GetActorForwardVector() : Direction.GetSafeNormal());
}
void AROFThirdPersonCharacter::CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult)
{
    Super::CalcCamera(DeltaTime,OutResult);
    if (bFirstPerson && Controller)
    {
        // Anchor to the collision capsule so montage root motion moves the view
        // through the world without transferring the mannequin's head rotation.
        const FRotator LookRotation = Controller->GetControlRotation();
        const FVector Eye = GetActorLocation() + FVector::UpVector * BaseEyeHeight;
        // Lean forward slightly when looking down, so the breastplate does not
        // fill the lower half of the frame and obscure both knees.
        const float DownwardLean = FMath::GetMappedRangeValueClamped(
            FVector2D(30.f, 85.f), FVector2D(0.f, 22.f), -FRotator::NormalizeAxis(LookRotation.Pitch));
        const FVector Desired = Eye + FRotator(0, LookRotation.Yaw, 0).Vector() * (14.f + DownwardLean);
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(DungeonEye), false, this);
        const bool bBlocked = GetWorld()->SweepSingleByChannel(Hit, Eye, Desired, FQuat::Identity,
            ECC_Camera, FCollisionShape::MakeSphere(10.f), Params);
        OutResult.Location = bBlocked ? Hit.Location : Desired;
        OutResult.Rotation = FRotator(LookRotation.Pitch, LookRotation.Yaw, 0);
        OutResult.FOV = 100.f;
        OutResult.PerspectiveNearClipPlane = 4.f;
        return;
    }
    const float T = (GetWorld()->GetTimeSeconds() - FMath::Max(LastImpactTime,LastHitTime)) / .13f;
    if (T >= 0 && T < 1)
        OutResult.Rotation.Pitch += .65f * (1-T) * FMath::Sin(2*PI*T);
}
void AROFThirdPersonCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();
    ApplyView();
}

void AROFThirdPersonCharacter::ToggleView()
{
    bFirstPerson = !bFirstPerson;
    ApplyView();
}

void AROFThirdPersonCharacter::ApplyView()
{
    if (bFirstPerson)
        GetMesh()->HideBoneByName(TEXT("neck_01"), PBO_None);
    else
        GetMesh()->UnHideBoneByName(TEXT("neck_01"));
}

void AROFThirdPersonCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Controller && IsLocallyControlled() && Action == EROFCombatAction::Ready)
    {
        GetCharacterMovement()->bOrientRotationToMovement = !bFirstPerson;
        GetCharacterMovement()->bUseControllerDesiredRotation = bFirstPerson;
    }
    else
    {
        GetCharacterMovement()->bUseControllerDesiredRotation = false;
    }
}
void AROFThirdPersonCharacter::EndSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = 450;
}
void AROFThirdPersonCharacter::OnDefeated()
{
    Super::OnDefeated();
    if (auto* PC = Cast<APlayerController>(Controller)) PC->DisableInput(PC);
    GetWorldTimerManager().SetTimer(RetryTimer, FTimerDelegate::CreateWeakLambda(this, [this]()
    {
        UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
    }), 2.f, false);
}
