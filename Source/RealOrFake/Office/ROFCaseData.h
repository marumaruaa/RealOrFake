#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ROFCaseData.generated.h"

class UMediaSource;
UENUM(BlueprintType)
enum class EROFVerdict : uint8 { Real, AI, Manipulated, Unset };
UENUM(BlueprintType)
enum class EROFCaseResult : uint8 { Unanswered, AwaitingAnswerKey, Correct, Incorrect };
UENUM(BlueprintType)
enum class EROFFeedbackPolicy : uint8 { Normal, ForcedIncorrect };

/** One editable evidence item. Unset never implies a correct or incorrect answer. */
UCLASS(BlueprintType)
class REALORFAKE_API UROFCaseData : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Case") FName CaseId;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Case") FText Title;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Case") TObjectPtr<UMediaSource> VideoSource;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Case") EROFVerdict CorrectAnswer = EROFVerdict::Unset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Case") bool bAllowManipulated = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story") EROFVerdict GroundTruth = EROFVerdict::Unset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story") EROFVerdict SystemVerdict = EROFVerdict::Unset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story") EROFFeedbackPolicy FeedbackPolicy = EROFFeedbackPolicy::Normal;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story") EROFVerdict TriggerAnswer = EROFVerdict::AI;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story") FName EventId;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story", meta=(ClampMin="4", ClampMax="12")) float SequenceDuration = 6.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Story", meta=(ClampMin="0", ClampMax="0.25")) float GlitchIntensity = .12f;
	bool UsesFracturePolicy() const
	{
		return CaseId == TEXT("CASE_001") && EventId == TEXT("CASE001_FRACTURE_PORTAL") &&
			FeedbackPolicy == EROFFeedbackPolicy::ForcedIncorrect;
	}
	bool IsFractureSubmission(EROFVerdict Answer) const { return UsesFracturePolicy() && Answer == TriggerAnswer; }
	FString SystemVerdictLabel() const
	{
		return SystemVerdict == EROFVerdict::Real ? TEXT("REAL") : SystemVerdict == EROFVerdict::AI ? TEXT("AI") : SystemVerdict == EROFVerdict::Manipulated ? TEXT("MANIPULATED") : TEXT("UNSET");
	}
};
