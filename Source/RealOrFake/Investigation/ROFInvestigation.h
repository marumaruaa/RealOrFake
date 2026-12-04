#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Office/ROFInteractable.h"
#include "Blueprint/UserWidget.h"
#include "ROFInvestigation.generated.h"

USTRUCT()
struct FFieldQuestion
{
	GENERATED_BODY()
	UPROPERTY()
	FString Id;
	UPROPERTY()
	FString Text;
	UPROPERTY()
	FString Answer;
	UPROPERTY()
	FString Requires;
	UPROPERTY()
	FString Grants;
};
USTRUCT()
struct FFieldSubject
{
	GENERATED_BODY()
	UPROPERTY()
	FString Id;
	UPROPERTY()
	FString Name;
	UPROPERTY()
	FString Place;
	UPROPERTY()
	FString Person;
	UPROPERTY()
	FString Time;
	UPROPERTY()
	FString Detail;
	UPROPERTY()
	FString Grants;
	UPROPERTY()
	FVector Position = FVector::ZeroVector;
	UPROPERTY()
	float Yaw = 180;
	UPROPERTY()
	FString Period;
	UPROPERTY()
	FString BodyMesh;
	UPROPERTY()
	FString HeadMesh;
	UPROPERTY()
	FVector BodyScale = FVector::OneVector;
	UPROPERTY()
	bool Seated = false;
	UPROPERTY()
	bool Phone = false;
	UPROPERTY()
	TArray<FFieldQuestion> Questions;
	bool IsWitness() const
	{
		return !Questions.IsEmpty();
	}
};
USTRUCT()
struct FFieldInference
{
 GENERATED_BODY()
 UPROPERTY() FString Id;
 UPROPERTY() FString Evidence;
 UPROPERTY() FString Testimony;
 UPROPERTY() FString Kind;
 UPROPERTY() FString Title;
 UPROPERTY() FString Detail;
};
USTRUCT()
struct FFieldCase
{
	GENERATED_BODY()
	UPROPERTY()
	FString Id;
	UPROPERTY()
	FString Title;
	UPROPERTY()
	FString Map;
	UPROPERTY()
	FString Date;
	UPROPERTY()
	TArray<FFieldSubject> Subjects;
 UPROPERTY() TArray<FFieldInference> Inferences;
};
struct FFieldNote
{
	FString CaseId, Name, Place, Person, Time, Date, Detail;
	bool Witness = false;
 FString Id;
};
UCLASS()
class UROFFieldJournal : public UGameInstanceSubsystem
{
	GENERATED_BODY()
  public:
	virtual void Initialize(FSubsystemCollectionBase &Collection) override;
	void Enter(UWorld *World);
	const FFieldCase *Current() const
	{
		return Cases.IsValidIndex(CurrentIndex) ? &Cases[CurrentIndex] : nullptr;
	}
	UFUNCTION(BlueprintPure)
	bool Has(const FString &Id) const;
	UFUNCTION(BlueprintCallable)
	void SetPeriodForNextEntry(const FString &CaseId, const FString &Period)
	{
		Periods.Add(CaseId, Period);
	}
	bool Collect(const FString &Id, const FFieldSubject &Subject, const FString &Detail);
	const TArray<FFieldNote> &Notes() const
	{
		return Records;
	}
	bool Acquire(const FString &Id);
 FString Connect(const FString& Evidence,const FString& Testimony);

  private:
	TArray<FFieldNote> Records;
	TMap<FString, FString> Periods;
	TArray<FFieldCase> Cases;
	int32 CurrentIndex = INDEX_NONE;
	TSet<FString> Known;
};
UCLASS()
class AROFFieldSubject : public AActor, public IROFInteractable
{
	GENERATED_BODY()
  public:
	AROFFieldSubject();
	FFieldSubject Data;
	void Present();
	virtual void Tick(float Delta) override;
	virtual bool CanInteract_Implementation(APlayerController *Player) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual void Interact_Implementation(APlayerController *Player) override;

  private:
	UPROPERTY()
	TObjectPtr<class UBoxComponent> Bounds;
	UPROPERTY()
	TObjectPtr<USceneComponent> Torso;
	UPROPERTY()
	TObjectPtr<UMaterialInterface> Finish;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Cube;
	UPROPERTY()
	TObjectPtr<USceneComponent> Head;
	TMap<FColor, UMaterialInstanceDynamic *> Palette;
	float Phase = 0;
	TWeakObjectPtr<APlayerController> Listener;
	void AddObjectDetail(FVector Offset, FVector Size, FLinearColor Color);
};
UCLASS()
class UROFFieldPanel : public UUserWidget
{
	GENERATED_BODY()
  public:
	UPROPERTY()
	TObjectPtr<AROFFieldSubject> Subject;
	void Draw();
 bool bAnalysis=false;
    virtual void NativeTick(const FGeometry&, float) override;
    void RequestClose();
    void Cue(const TCHAR* Name);
    int32 Page = 0;
    bool bZoom = false;
    bool bClosing = false;
    TSharedPtr<class SScrollBox> Scroll;
    double OpenTime = 0, CloseTime = 0;
    double HighlightTime = -10;
    void Tabs();
 UFUNCTION(BlueprintCallable) void PickCard(const FString& Id);
 UFUNCTION(BlueprintCallable) void ConnectCards();
	UFUNCTION(BlueprintCallable)
	void SelectQuestion(int32 Index);
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry &, const FKeyEvent &) override;
	virtual void ReleaseSlateResources(bool ReleaseChildren) override;

  private:
	TSharedPtr<class SVerticalBox> Lines;
	FString Reply, Notice, Evidence, Testimony;
 void DrawBoard(UROFFieldJournal& Journal);
 void DrawResults(UROFFieldJournal& Journal);
	void Line(const FString &Text, float Size, FLinearColor Color);
	void Button(const FString &Text, TFunction<void()> Action);
};
