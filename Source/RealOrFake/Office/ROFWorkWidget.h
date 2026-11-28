#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ROFCaseData.h"
#include "ROFWorkWidget.generated.h"

class UMediaPlayer;
class UMediaTexture;
class UMediaSoundComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class UImage;
class UTextBlock;
class USlider;
class UButton;
class UBorder;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FROFVerdictRequested, EROFVerdict, Verdict);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FROFExitRequested);

/** CCTV terminal presentation, media transport and data-driven answer evaluation. */
UCLASS(Blueprintable)
class REALORFAKE_API UROFWorkWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UROFWorkWidget(const FObjectInitializer& ObjectInitializer);
	void InitializeCases(const TArray<TObjectPtr<UROFCaseData>>& InCases);
	void ShutdownMedia();
	void StartFracturePresentation();
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Story") bool bFracturePresentation = false;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") TObjectPtr<UMediaPlayer> MediaPlayer;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Case") TObjectPtr<UROFCaseData> CurrentCase;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Case") EROFCaseResult Result = EROFCaseResult::Unanswered;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") float PlaybackSeconds = 0;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") float DurationSeconds = 0;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") float PlaybackRate = 1;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") bool bMediaReady = false;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Media") bool bPlaying = false;
	UPROPERTY(BlueprintAssignable, Category="ROF|Work")
	FROFVerdictRequested OnVerdictRequested;
	UPROPERTY(BlueprintAssignable, Category="ROF|Work")
	FROFExitRequested OnExitRequested;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Work")
	int32 SelectionCount = 0;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="ROF|Work")
	EROFVerdict LastRequestedVerdict = EROFVerdict::Real;
protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& Geometry, const FKeyEvent& Event) override;
private:
	UPROPERTY(Transient) TObjectPtr<UBorder> FractureVeil;
	float FractureAge = 0;
	UPROPERTY() TObjectPtr<UMaterialInterface> VideoMaterial;
	UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> VideoMID;
	UPROPERTY(Transient) TObjectPtr<UMediaTexture> MediaTexture;
	UPROPERTY(Transient) TObjectPtr<UMediaSoundComponent> MediaSound;
	UPROPERTY(Transient) TObjectPtr<UImage> VideoImage;
	UPROPERTY(Transient) TObjectPtr<UTextBlock> MediaStatus;
	UPROPERTY(Transient) TObjectPtr<UTextBlock> CaseStatus;
	UPROPERTY(Transient) TObjectPtr<UTextBlock> VerdictStatus;
	UPROPERTY(Transient) TObjectPtr<UTextBlock> TimeStatus;
	UPROPERTY(Transient) TObjectPtr<UTextBlock> RateLabel;
	UPROPERTY(Transient) TObjectPtr<USlider> Timeline;
	UPROPERTY(Transient) TObjectPtr<UButton> PlayButton;
	UPROPERTY(Transient) TObjectPtr<UButton> PauseButton;
	UPROPERTY(Transient) TObjectPtr<UButton> StopButton;
	UPROPERTY(Transient) TObjectPtr<UButton> SpeedButton;
	UPROPERTY(Transient) TObjectPtr<UButton> RealButton;
	UPROPERTY(Transient) TObjectPtr<UButton> AIButton;
	UPROPERTY(Transient) TObjectPtr<UButton> ManipulatedButton;
	UPROPERTY(Transient) TObjectPtr<UButton> NextButton;
	UPROPERTY(Transient) TArray<TObjectPtr<UROFCaseData>> CaseList;
	TMap<FName, EROFVerdict> SessionAnswers;
	int32 CaseIndex = 0;
	bool bAtEnd = false;
	bool bStopped = false;
	bool bScrubbing = false;
	bool bWasPlaying = false;
	bool bUpdatingTimeline = false;
	UFUNCTION() void PlayVideo();
	UFUNCTION() void PauseVideo();
	UFUNCTION() void StopVideo();
	UFUNCTION() void CycleRate();
	UFUNCTION() void NextCase();
	UFUNCTION() void MediaOpened(FString Url);
	UFUNCTION() void MediaFailed(FString Url);
	UFUNCTION() void MediaEnded();
	UFUNCTION() void SeekVideo(float Value);
	UFUNCTION() void BeginScrub();
	UFUNCTION() void EndScrub();
	void OpenCurrentCase();
	void RefreshControls();
	void RefreshVerdict();
	UFUNCTION() void SelectReal();
	UFUNCTION() void SelectAI();
	UFUNCTION() void SelectManipulated();
	UFUNCTION() void RequestExit();
	void RequestVerdict(EROFVerdict Verdict);
};
