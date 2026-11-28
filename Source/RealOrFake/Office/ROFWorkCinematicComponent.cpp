#include "ROFWorkCinematicComponent.h"
#include "ROFComputerTerminal.h"
#include "ROFTerminalPresentationWidgets.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

UROFWorkCinematicComponent::UROFWorkCinematicComponent()
{
	PrimaryComponentTick.bCanEverTick=true;
}
void UROFWorkCinematicComponent::SetState(EROFWorkState NewState)
{
	if (State==NewState) return;
	State=NewState;
	UE_LOG(LogTemp,Log,TEXT("ROF WorkState: %s"),*UEnum::GetValueAsString(State));
	OnStateChanged.Broadcast(State);
}
void UROFWorkCinematicComponent::GuardInput()
{
	auto* PC=Cast<APlayerController>(GetOwner());
	if (!PC) return;
	if (!InputGuard) InputGuard=CreateWidget<UROFCinematicInputWidget>(PC,UROFCinematicInputWidget::StaticClass());
	if (InputGuard)
	{
		InputGuard->AddToViewport(9);
		FInputModeUIOnly Mode; Mode.SetWidgetToFocus(InputGuard->TakeWidget());
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode); InputGuard->SetKeyboardFocus();
	}
	PC->bShowMouseCursor=false;
}
void UROFWorkCinematicComponent::RemoveGuard()
{
	if (InputGuard) { InputGuard->RemoveFromParent(); InputGuard=nullptr; }
}
bool UROFWorkCinematicComponent::Begin(AROFComputerTerminal* InTerminal)
{
	auto* PC=Cast<APlayerController>(GetOwner());
	if (State!=EROFWorkState::Exploring || !PC || !IsValid(InTerminal)) return false;
	ACharacter* Pawn=Cast<ACharacter>(PC->GetPawn());
	if (!Pawn || !Pawn->GetCharacterMovement()->IsMovingOnGround()) return false;
	Camera=GetWorld()->SpawnActor<ACameraActor>();
	if (!Camera) return false;
	Terminal=InTerminal; Character=Pawn; PreviousView=PC->GetViewTarget();
	FRotator ViewRotation; PC->GetPlayerViewPoint(SavedLocation,ViewRotation);
	SavedRotation=ViewRotation.Quaternion(); SavedControlRotation=PC->GetControlRotation();
	SavedFov=PC->PlayerCameraManager->GetFOVAngle();
	SegmentLocation=SavedLocation; SegmentRotation=SavedRotation; SegmentFov=SavedFov;
	Camera->SetActorLocationAndRotation(SavedLocation,SavedRotation);
	Camera->GetCameraComponent()->SetFieldOfView(SavedFov);
	Camera->GetCameraComponent()->bConstrainAspectRatio=false;
	bWasHidden=Pawn->IsHidden(); Pawn->SetActorHiddenInGame(true);
	SavedMovementMode=Pawn->GetCharacterMovement()->MovementMode;
	SavedCustomMovementMode=Pawn->GetCharacterMovement()->CustomMovementMode;
	Pawn->StopJumping(); Pawn->GetCharacterMovement()->StopMovementImmediately();
	Pawn->GetCharacterMovement()->DisableMovement();
	PC->SetViewTarget(Camera); PC->FlushPressedKeys();
	Segment=0; Elapsed=0; SetState(EROFWorkState::MovingToChair); GuardInput();
	return true;
}
void UROFWorkCinematicComponent::PlayBootTone()
{
	auto* T=Terminal.Get(); if (!T) return;
	USoundBase* Sound=T->BootSound;
	if (!Sound)
	{
		BootTone=NewObject<USoundWaveProcedural>(this);
		BootTone->SetSampleRate(24000); BootTone->NumChannels=1; BootTone->Duration=.18f;
		TArray<int16> PCM; PCM.SetNum(4320);
		for(int32 I=0;I<PCM.Num();++I)
		{
			const float Time=I/24000.f;
			const float Envelope=FMath::Sin(PI*I/(PCM.Num()-1));
			PCM[I]=static_cast<int16>(2000*Envelope*Envelope*FMath::Sin(2*PI*(660.f+180.f*Time)*Time));
		}
		BootTone->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),PCM.Num()*sizeof(int16));
		Sound=BootTone;
	}
	BootAudio=UGameplayStatics::SpawnSound2D(this,Sound,.25f,1,0,nullptr,false,false);
}
bool UROFWorkCinematicComponent::MoveCamera(const FVector& Position,const FQuat& Rotation,float Fov)
{
	if (!Camera) return false;
	FHitResult Hit; FCollisionQueryParams Params(SCENE_QUERY_STAT(ROFCinematicCamera),false);
	Params.AddIgnoredActor(Character.Get()); Params.AddIgnoredActor(Camera);
	// Every rendered step is swept; a blocked/invalid arrangement cancels safely instead of clipping.
	if (GetWorld()->SweepSingleByChannel(Hit,Camera->GetActorLocation(),Position,FQuat::Identity,ECC_Visibility,FCollisionShape::MakeSphere(6),Params)) return false;
	Camera->SetActorLocationAndRotation(Position,Rotation);
	Camera->GetCameraComponent()->SetFieldOfView(Fov);
	return true;
}
void UROFWorkCinematicComponent::BeginExit(bool bForced)
{
	if (State==EROFWorkState::Exploring || State==EROFWorkState::StandingUp || State==EROFWorkState::ForcedExit) return;
	if (!Camera || !Terminal.IsValid()) { CompleteReturn(); return; }
	SegmentLocation=Camera->GetActorLocation(); SegmentRotation=Camera->GetActorQuat();
	SegmentFov=Camera->GetCameraComponent()->FieldOfView; Elapsed=0;
	SetState(bForced?EROFWorkState::ForcedExit:EROFWorkState::StandingUp); GuardInput();
}
void UROFWorkCinematicComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime,TickType,ThisTickFunction);
	if (State==EROFWorkState::Exploring) return;
	if (!Terminal.IsValid() || !Character.IsValid() || !Camera) { CompleteReturn(); return; }
	if (State==EROFWorkState::UsingComputer) return;
	Elapsed+=DeltaTime;
	auto* T=Terminal.Get();
	const bool bReturning=State==EROFWorkState::StandingUp || State==EROFWorkState::ForcedExit;
	const float Duration=bReturning?(State==EROFWorkState::ForcedExit?FMath::Clamp(T->ForcedExitDuration,.1f,1.f):FMath::Clamp(T->ExitDuration,1.f,3.f)):FMath::Clamp(T->EntryDuration,3.f,8.f)/4;
	const float Alpha=FMath::Clamp(Elapsed/Duration,0.f,1.f);
	const float Ease=Alpha*Alpha*(3-2*Alpha);
	FVector TargetLocation=SavedLocation; FQuat TargetRotation=SavedRotation; float TargetFov=SavedFov;
	if (!bReturning)
	{
		const USceneComponent* Points[]={T->ShoulderTarget,T->SitTarget,T->DetailTarget,T->MonitorTarget};
		TargetLocation=Points[Segment]->GetComponentLocation();
		const FVector Look=(Segment==2?T->MouseTarget:T->LookTarget)->GetComponentLocation();
		TargetRotation=(Look-TargetLocation).Rotation().Quaternion();
		TargetFov=Segment==3?65.f:80.f;
		if (Segment>=2) T->SetBootDisplay(true,FMath::Clamp((Segment-2+Alpha)/2,0.f,1.f));
	}
	if (!MoveCamera(FMath::Lerp(SegmentLocation,TargetLocation,Ease),FQuat::Slerp(SegmentRotation,TargetRotation,Ease),FMath::Lerp(SegmentFov,TargetFov,Ease)))
	{
		UE_LOG(LogTemp,Warning,TEXT("ROF cinematic camera path blocked; safely restoring exploration"));
		CompleteReturn(); return;
	}
	if (Alpha<1) return;
	if (bReturning) { CompleteReturn(); return; }
	SegmentLocation=TargetLocation; SegmentRotation=TargetRotation; SegmentFov=TargetFov; Elapsed=0;
	++Segment;
	if (Segment==1) SetState(EROFWorkState::SittingDown);
	if (Segment==2) PlayBootTone();
	if (Segment==4)
	{
		T->SetBootDisplay(true,1); SetState(EROFWorkState::UsingComputer); RemoveGuard(); OnReady.Broadcast();
	}
}
void UROFWorkCinematicComponent::CompleteReturn()
{
	ResetPresentation(); OnReturned.Broadcast();
}
void UROFWorkCinematicComponent::ResetPresentation()
{
	RemoveGuard();
	if (BootAudio) { BootAudio->Stop(); BootAudio->DestroyComponent(); BootAudio=nullptr; }
	BootTone=nullptr;
	if (Terminal.IsValid()) Terminal->SetBootDisplay(false);
	if (Character.IsValid())
	{
		Character->SetActorHiddenInGame(bWasHidden);
		Character->GetCharacterMovement()->SetMovementMode(SavedMovementMode,SavedCustomMovementMode);
	}
	if (auto* PC=Cast<APlayerController>(GetOwner()))
	{
		if (PreviousView.IsValid()) PC->SetViewTarget(PreviousView.Get());
		else if (PC->GetPawn()) PC->SetViewTarget(PC->GetPawn());
		if (Character.IsValid()) PC->SetControlRotation(SavedControlRotation);
	}
	if (Camera) { Camera->Destroy(); Camera=nullptr; }
	Terminal.Reset(); Character.Reset(); PreviousView.Reset(); SetState(EROFWorkState::Exploring);
}
void UROFWorkCinematicComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	ResetPresentation(); Super::EndPlay(Reason);
}
