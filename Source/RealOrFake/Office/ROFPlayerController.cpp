#include "ROFPlayerController.h"
#include "ROFInteractionComponent.h"
#include "Investigation/ROFInvestigation.h"
#include "ROFComputerTerminal.h"
#include "ROFWorkWidget.h"
#include "ROFPromptWidget.h"
#include "InputMappingContext.h"
#include "InputCoreTypes.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "ROFStoryState.h"
#include "ROFThirdPersonCharacter.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "ROFWorkCinematicComponent.h"

AROFPlayerController::AROFPlayerController()
{
	Interaction = CreateDefaultSubobject<UROFInteractionComponent>(TEXT("Interaction"));
	WorkCinematic=CreateDefaultSubobject<UROFWorkCinematicComponent>(TEXT("WorkCinematic"));
	WorkWidgetClass = UROFWorkWidget::StaticClass();
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> Movement(TEXT("/Game/Input/IMC_Default"));
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> Mouse(TEXT("/Game/Input/IMC_MouseLook"));
	if (Movement.Succeeded()) DefaultMappingContexts.AddUnique(Movement.Object);
	if (Mouse.Succeeded()) MobileExcludedMappingContexts.AddUnique(Mouse.Object);
}

void AROFPlayerController::BeginPlay()
{
	Super::BeginPlay();
	WorkCinematic->OnReady.AddDynamic(this,&AROFPlayerController::ShowWorkAfterCinematic);
	WorkCinematic->OnReturned.AddDynamic(this,&AROFPlayerController::FinishWorkSession);
	GetGameInstance()->GetSubsystem<UROFStoryState>()->bTravelPending=false;
	if (IsLocalController())
	{
		GetGameInstance()->GetSubsystem<UROFFieldJournal>()->Enter(GetWorld());
        PromptWidget = CreateWidget<UROFPromptWidget>(this, UROFPromptWidget::StaticClass());
		if (PromptWidget) PromptWidget->AddToViewport(0);
		SetInputMode(FInputModeGameOnly());
	}
}

void AROFPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AROFPlayerController::ToggleJournal);
    InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AROFPlayerController::HandleInteract);
}

void AROFPlayerController::HandleInteract()
{
	if (FieldPanel) return;
    if (bWorkOpen) CloseWork();
	else if (WorkCinematic->State==EROFWorkState::Exploring) Interaction->TryInteract();
}

bool AROFPlayerController::IsWorkOpen() const
{
	return bWorkOpen || (WorkCinematic && WorkCinematic->State!=EROFWorkState::Exploring);
}

void AROFPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	if (!IsLocalController() || FieldPanel) return;
	Interaction->InteractionDistance=Cast<AROFThirdPersonCharacter>(GetPawn())?650.f:250.f;
	if (bOwnsInputLock && (!IsValid(ActiveTerminal) || !GetPawn()))
	{
		WorkCinematic->ResetPresentation(); ReleaseWorkSession(false);
	}
	else if (bWorkOpen && (!WorkWidget || !WorkWidget->IsInViewport())) CloseWork();
	Interaction->RefreshFocus();
	if (PromptWidget) PromptWidget->SetPrompt(Interaction->GetPrompt());
}

void AROFPlayerController::OpenWork(AROFComputerTerminal* Terminal)
{
	if (IsWorkOpen() || bOwnsInputLock || !IsLocalController() || !GetPawn() || !IsValid(Terminal) || !WorkWidgetClass) return;
	// Also validate direct Blueprint calls, not just the E-key path.
	Interaction->RefreshFocus();
	if (Interaction->FocusedActor != Terminal) return;
	ActiveTerminal = Terminal;
	bPreviousCursor = bShowMouseCursor;
	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bOwnsInputLock = true;
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->StopJumping();
		PlayerCharacter->GetCharacterMovement()->StopMovementImmediately();
	}
	FlushPressedKeys();
	Interaction->ClearFocus();
	if (PromptWidget) PromptWidget->SetVisibility(ESlateVisibility::Hidden);
	if (!WorkCinematic->Begin(Terminal)) ReleaseWorkSession(false);
}

void AROFPlayerController::ShowWorkAfterCinematic()
{
	if (!IsValid(ActiveTerminal) || !GetPawn() || WorkWidget)
	{
		WorkCinematic->BeginExit(false); return;
	}
	WorkWidget=CreateWidget<UROFWorkWidget>(this,WorkWidgetClass);
	if (!WorkWidget) { WorkCinematic->BeginExit(false); return; }
	WorkWidget->InitializeCases(ActiveTerminal->Cases);
	bWorkOpen=true;
	WorkWidget->OnExitRequested.AddDynamic(this, &AROFPlayerController::CloseWork);
	WorkWidget->OnVerdictRequested.AddDynamic(this, &AROFPlayerController::HandleVerdict);
	WorkWidget->AddToViewport(10);
	bShowMouseCursor = true;
	FInputModeUIOnly Mode;
	Mode.SetWidgetToFocus(WorkWidget->TakeWidget());
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(Mode);
	WorkWidget->SetKeyboardFocus();
}

void AROFPlayerController::CloseWork()
{
	if (!bWorkOpen && !bOwnsInputLock) return;
	if (WorkCinematic->State==EROFWorkState::StandingUp || WorkCinematic->State==EROFWorkState::ForcedExit) return;
	GetWorldTimerManager().ClearTimer(FractureTimer);
	RemoveWorkWidget();
	// Story exits bypass the normal 2.2-second withdrawal and resolve only after camera restoration.
	WorkCinematic->BeginExit(bFracturePending);
}

void AROFPlayerController::RemoveWorkWidget()
{
	bWorkOpen = false;
	if (WorkWidget)
	{
		WorkWidget->ShutdownMedia();
		WorkWidget->OnExitRequested.RemoveDynamic(this, &AROFPlayerController::CloseWork);
		WorkWidget->OnVerdictRequested.RemoveDynamic(this, &AROFPlayerController::HandleVerdict);
		WorkWidget->RemoveFromParent();
		WorkWidget = nullptr;
	}
}

void AROFPlayerController::FinishWorkSession() { ReleaseWorkSession(true); }

void AROFPlayerController::ReleaseWorkSession(bool bRunStoryEvent)
{
	GetWorldTimerManager().ClearTimer(FractureTimer);
	RemoveWorkWidget();
	AROFComputerTerminal* FractureTerminal=bRunStoryEvent && bFracturePending?ActiveTerminal.Get():nullptr;
	bFracturePending=false; ActiveTerminal=nullptr;
	if (bOwnsInputLock)
	{
		// Balance only our locks; do not clear locks owned by another system.
		SetIgnoreMoveInput(false);
		SetIgnoreLookInput(false);
		bOwnsInputLock = false;
	}
	bShowMouseCursor = bPreviousCursor;
	FlushPressedKeys();
	SetInputMode(FInputModeGameOnly());
	if (PromptWidget) PromptWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	if (IsValid(FractureTerminal)) FractureTerminal->BeginFracture();
}

void AROFPlayerController::HandleVerdict(EROFVerdict Verdict)
{
	if (!WorkWidget || !ActiveTerminal || !WorkWidget->CurrentCase || !WorkWidget->CurrentCase->IsFractureSubmission(Verdict)) return;
	UROFStoryState* State=GetGameInstance()->GetSubsystem<UROFStoryState>();
	if (!State || !State->ClaimEvent(WorkWidget->CurrentCase->EventId)) return;
	bFracturePending=true;
	WorkWidget->StartFracturePresentation();
	GetWorldTimerManager().SetTimer(FractureTimer,this,&AROFPlayerController::CloseWork,FMath::Clamp(WorkWidget->CurrentCase->SequenceDuration,4.f,12.f),false);
}

void AROFPlayerController::OnUnPossess()
{
	CloseField();
	WorkCinematic->ResetPresentation();
	ReleaseWorkSession(false);
	Super::OnUnPossess();
}

void AROFPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
	WorkCinematic->ResetPresentation();
	ReleaseWorkSession(false);
	if (PromptWidget)
		PromptWidget->RemoveFromParent();
	CloseField();
	Super::EndPlay(Reason);
}

void AROFPlayerController::ToggleJournal()
{
	if (FieldPanel)
		CloseField();
	else
		OpenField(nullptr);
}
void AROFPlayerController::OpenField(AROFFieldSubject *Subject, bool bAnalysis)
{
	if (FieldPanel || IsWorkOpen() || !GetPawn() || !IsLocalController())
		return;
	FieldPanel = CreateWidget<UROFFieldPanel>(this);
	if (!FieldPanel)
		return;
	FieldPanel->Subject = Subject;
 FieldPanel->bAnalysis = bAnalysis;
	FieldPanel->SetIsFocusable(true);
	FieldPanel->AddToViewport(50);
	FieldPanel->Draw();
	bPreviousCursor = bShowMouseCursor;
	bShowMouseCursor = true;
	FlushPressedKeys();
	if (ACharacter *FieldCharacter = Cast<ACharacter>(GetPawn()))
	{
		FieldCharacter->StopJumping();
		FieldCharacter->GetCharacterMovement()->StopMovementImmediately();
	}
	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	if (PromptWidget)
		PromptWidget->SetVisibility(ESlateVisibility::Collapsed);
	FInputModeUIOnly Mode;
	Mode.SetWidgetToFocus(FieldPanel->TakeWidget());
	SetInputMode(Mode);
	FieldPanel->SetKeyboardFocus();
}
void AROFPlayerController::CloseField()
{
	if (!FieldPanel)
		return;
	FieldPanel->RemoveFromParent();
	FieldPanel = nullptr;
	SetIgnoreMoveInput(false);
	SetIgnoreLookInput(false);
	bShowMouseCursor = bPreviousCursor;
	FlushPressedKeys();
	SetInputMode(FInputModeGameOnly());
	if (PromptWidget)
		PromptWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
}
