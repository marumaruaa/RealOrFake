#pragma once

#include "CoreMinimal.h"
#include "RealOrFakePlayerController.h"
#include "ROFCaseData.h"
#include "ROFPlayerController.generated.h"

class UROFInteractionComponent;
class UROFWorkWidget;
class UROFPromptWidget;
class AROFComputerTerminal;
class UROFWorkCinematicComponent;

UCLASS(Blueprintable)
class REALORFAKE_API AROFPlayerController : public ARealOrFakePlayerController
{
	GENERATED_BODY()
public:
	AROFPlayerController();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Interaction")
	TObjectPtr<UROFInteractionComponent> Interaction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ROF|Cinematic") TObjectPtr<UROFWorkCinematicComponent> WorkCinematic;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="ROF|UI")
	TSubclassOf<UROFWorkWidget> WorkWidgetClass;
	UPROPERTY(Transient, BlueprintReadOnly, Category="ROF|UI")
	TObjectPtr<UROFWorkWidget> WorkWidget;
	UPROPERTY(Transient, BlueprintReadOnly, Category="ROF|UI")
	bool bWorkOpen = false;
	UFUNCTION(BlueprintPure, Category="ROF|UI") bool IsWorkOpen() const;
	UFUNCTION(BlueprintCallable, Category="ROF|UI") void OpenWork(AROFComputerTerminal* Terminal);
	UFUNCTION(BlueprintCallable, Category="ROF|UI") void CloseWork();
UPROPERTY(Transient, BlueprintReadOnly) TObjectPtr<class UROFFieldPanel> FieldPanel;
 void OpenField(class AROFFieldSubject* Subject, bool bAnalysis=false);
 UFUNCTION(BlueprintCallable) void CloseField();
 void ToggleJournal();
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;
	virtual void OnUnPossess() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
private:
	UFUNCTION() void ShowWorkAfterCinematic();
	UFUNCTION() void FinishWorkSession();
	void RemoveWorkWidget();
	void ReleaseWorkSession(bool bRunStoryEvent);
	UFUNCTION() void HandleVerdict(EROFVerdict Verdict);
	FTimerHandle FractureTimer;
	bool bFracturePending = false;
	void HandleInteract();
	UPROPERTY(Transient) TObjectPtr<UROFPromptWidget> PromptWidget;
	UPROPERTY(Transient) TObjectPtr<AROFComputerTerminal> ActiveTerminal;
	bool bOwnsInputLock = false;
	bool bPreviousCursor = false;
};
