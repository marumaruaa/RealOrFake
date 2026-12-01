#include "ROFCombatCharacter.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequence.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AROFCombatCharacter::AROFCombatCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    const TCHAR* Folder = TEXT("/Game/RealOrFake/Combat/");
    const FName Bones[] = {TEXT("hand_r"), TEXT("hand_l"), TEXT("foot_r")};
    for (int32 Index = 0; Index < 3; ++Index)
    {
        FROFStrike& Step = Strikes.AddDefaulted_GetRef();
        Step.Clip = ConstructorHelpers::FObjectFinder<UAnimSequence>(*FString::Printf(TEXT("%sMM_Attack_0%d"), Folder, Index+1)).Object;
        Step.ContactBone = Bones[Index];
    }
    Strikes[1].ContactStart = .37f;
    Strikes[1].ChainAt = .76f;
    Strikes[2].ContactStart = .27f;
    Strikes[2].ContactEnd = .60f;
    RollClip = ConstructorHelpers::FObjectFinder<UAnimSequence>(TEXT("/Game/RealOrFake/Combat/AS_QuinnGroundRoll")).Object;
    HitClip = ConstructorHelpers::FObjectFinder<UAnimSequence>(TEXT("/Game/Characters/Mannequins/Anims/Rifle/HitReact/MM_HitReact_Front_Lgt_01")).Object;
    DeathClip = ConstructorHelpers::FObjectFinder<UAnimSequence>(TEXT("/Game/Characters/Mannequins/Anims/Death/MM_Death_Front_01")).Object;
    SwingSound = ConstructorHelpers::FObjectFinder<USoundBase>(TEXT("/Game/RealOrFake/Combat/SW_Swing")).Object;
    ImpactSound = ConstructorHelpers::FObjectFinder<USoundBase>(TEXT("/Game/RealOrFake/Combat/SW_Impact")).Object;
    ImpactLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ContactFlash"));
    ImpactLight->SetupAttachment(GetRootComponent());
    ImpactLight->SetLightColor(FLinearColor(1.f,.48f,.18f));
    ImpactLight->SetCastShadows(false);
    ImpactLight->SetAttenuationRadius(125.f);
    ImpactLight->SetIntensity(0.f);
}

void AROFCombatCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    if (auto* Anim = GetMesh()->GetAnimInstance())
        Anim->SetRootMotionMode(ERootMotionMode::RootMotionFromMontagesOnly);
}

bool AROFCombatCharacter::PlayAction(UAnimSequence* Clip, EROFCombatAction NewAction, float Rate)
{
    auto* Anim = GetMesh()->GetAnimInstance();
    if (!Clip || !Anim) return false;
    auto* Montage = Anim->PlaySlotAnimationAsDynamicMontage(Clip, TEXT("DefaultSlot"), .09f, .15f, Rate);
    if (!Montage) return false;
    RestoreRollMotion();
    ActiveMontage = Montage;
    Action = NewAction;
    PreviousTime = 0.f;
    BufferedHeading = FVector::ZeroVector;
    if (Controller) Controller->StopMovement();
    ConsumeMovementInputVector();
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->bOrientRotationToMovement = false;
    return true;
}

float AROFCombatCharacter::ClipTime() const
{
    return GetMesh()->GetAnimInstance()->Montage_GetPosition(ActiveMontage);
}

void AROFCombatCharacter::Strike(FVector Direction, TSubclassOf<AROFCombatCharacter> TargetClass)
{
    if (Strikes.IsEmpty() || !GetCharacterMovement()->IsMovingOnGround()) return;
    if (Action == EROFCombatAction::Attack)
    {
        const FROFStrike& Step = Strikes[StrikeIndex];
        const float Position = ClipTime();
        if (StrikeIndex+1 < Strikes.Num() && Position >= Step.BufferStart && Position <= Step.ChainAt && BufferedHeading.IsZero())
            BufferedHeading = Direction;
        return;
    }
    if (Action != EROFCombatAction::Ready || GetWorld()->GetTimeSeconds() < NextActionTime) return;
    TargetType = TargetClass;
    StartStrike(0,Direction);
}

void AROFCombatCharacter::StartStrike(int32 Index, FVector Direction)
{
    if (!PlayAction(Strikes[Index].Clip, EROFCombatAction::Attack, Strikes[Index].Rate)) return;
    StrikeIndex = Index;
    AttackHeading = Direction.GetSafeNormal2D();
    bContactSpent = false;
}

void AROFCombatCharacter::Dodge(FVector Direction)
{
    if (Action != EROFCombatAction::Ready || GetWorld()->GetTimeSeconds() < NextActionTime || !GetCharacterMovement()->IsMovingOnGround()) return;
    if (PlayAction(RollClip, EROFCombatAction::Dodge, 1.25f))
        DodgeHeading = Direction.Rotation();
}

void AROFCombatCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (ImpactLight->Intensity > 0 && GetWorld()->GetTimeSeconds()-LastImpactTime > .07f)
        ImpactLight->SetIntensity(0);
    if (Action == EROFCombatAction::Ready || Action == EROFCombatAction::Dead) return;
    auto* Anim = GetMesh()->GetAnimInstance();
    if (!Anim || !Anim->Montage_IsActive(ActiveMontage))
    {
        RestoreRollMotion();
        NextActionTime = GetWorld()->GetTimeSeconds() + (IsPlayerControlled() ? .08f : .40f);
        Action = EROFCombatAction::Ready;
        ActiveMontage = nullptr;
        GetCharacterMovement()->bOrientRotationToMovement = true;
        return;
    }
    if (Action == EROFCombatAction::Dodge && ClipTime()<.19f)
        SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(),DodgeHeading,DeltaSeconds,1650.f));
    if (Action != EROFCombatAction::Attack) return;
    const FROFStrike& Step = Strikes[StrikeIndex];
    const float Position = ClipTime();
    if (Position < Step.ContactStart)
        SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(),AttackHeading.Rotation(),DeltaSeconds,720.f));
    if (PreviousTime < Step.ContactStart && Position >= Step.ContactStart)
        UGameplayStatics::PlaySoundAtLocation(this,SwingSound,GetActorLocation(),.65f);
    if (!bContactSpent && Position >= Step.ContactStart && PreviousTime <= Step.ContactEnd)
        TraceContact(Step);
    PreviousTime = Position;
    if (!BufferedHeading.IsZero() && Position >= Step.ChainAt)
        StartStrike(StrikeIndex+1,BufferedHeading);
}

void AROFCombatCharacter::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp,
    bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
    Super::NotifyHit(MyComp,Other,OtherComp,bSelfMoved,HitLocation,HitNormal,NormalImpulse,Hit);
    if (Action==EROFCombatAction::Dodge && bSelfMoved && !BlockedRollScale.IsSet() &&
        FMath::Abs(HitNormal.Z)<.5f && FVector::DotProduct(DodgeHeading.Vector(),HitNormal)<-.55f)
    {
        BlockedRollScale = GetAnimRootMotionTranslationScale();
        SetAnimRootMotionTranslationScale(0.f);
    }
}

void AROFCombatCharacter::RestoreRollMotion()
{
    if (BlockedRollScale.IsSet())
    {
        SetAnimRootMotionTranslationScale(BlockedRollScale.GetValue());
        BlockedRollScale.Reset();
    }
}

void AROFCombatCharacter::TraceContact(const FROFStrike& Step)
{
    const FVector Tip = GetMesh()->GetSocketLocation(Step.ContactBone);
    const FVector Start = FVector(GetActorLocation().X, GetActorLocation().Y, Tip.Z);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ROFMelee),false,this);
    if (!GetWorld()->SweepSingleByChannel(Hit,Start,Tip,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeSphere(18.f),Params)) return;
    auto* Target = Cast<AROFCombatCharacter>(Hit.GetActor());
    if (!Target || !Target->IsA(TargetType)) return;
    bContactSpent = true;
    if (UGameplayStatics::ApplyDamage(Target,AttackDamage,GetController(),this,nullptr) <= 0) return;
    LastImpactTime = GetWorld()->GetTimeSeconds();
    ImpactLight->SetWorldLocation(Hit.ImpactPoint + Hit.ImpactNormal*12);
    ImpactLight->SetIntensity(850.f);
    UGameplayStatics::PlaySoundAtLocation(this,ImpactSound,Hit.ImpactPoint);
    HitStop();
    Target->HitStop();
}

void AROFCombatCharacter::HitStop()
{
    GetMesh()->GlobalAnimRateScale = .04f;
    GetWorldTimerManager().SetTimer(HitStopTimer,FTimerDelegate::CreateWeakLambda(this,[this]()
    {
        GetMesh()->GlobalAnimRateScale = 1.f;
    }),.045f,false);
}

float AROFCombatCharacter::TakeDamage(float Amount, FDamageEvent const& Event, AController* InstigatorController, AActor* Source)
{
    if (Health <= 0 || Amount <= 0) return 0;
    if (Action == EROFCombatAction::Dodge && ClipTime() >= .14f && ClipTime() <= .46f) return 0;
    const float Applied = FMath::Clamp(Super::TakeDamage(Amount,Event,InstigatorController,Source),0.f,Health);
    if (Applied > 0)
    {
        Health -= Applied;
        LastHitTime = GetWorld()->GetTimeSeconds();
        if (Health <= 0) OnDefeated();
        else PlayAction(HitClip, EROFCombatAction::Hit, 1.45f);
    }
    return Applied;
}

void AROFCombatCharacter::OnDefeated()
{
    PlayAction(DeathClip, EROFCombatAction::Dead, 1.f);
    Action = EROFCombatAction::Dead;
    GetCharacterMovement()->DisableMovement();
    SetActorEnableCollision(false);
}
