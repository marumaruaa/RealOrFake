#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ROFStoryState.generated.h"

/** Session persistence across OpenLevel; deliberately independent of map actors. */
UCLASS()
class REALORFAKE_API UROFStoryState : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TSet<FName> OccurredEvents;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bTravelPending = false;
	bool ClaimEvent(FName Id)
	{
		if (Id.IsNone() || OccurredEvents.Contains(Id)) return false;
		OccurredEvents.Add(Id);
		return true;
	}
};
