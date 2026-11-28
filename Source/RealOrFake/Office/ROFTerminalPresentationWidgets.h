#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ROFTerminalPresentationWidgets.generated.h"
class UTextBlock;
UCLASS()
class REALORFAKE_API UROFBootWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void SetProgress(float Progress);
protected:
	virtual void NativeOnInitialized() override;
private:
	UPROPERTY(Transient) TObjectPtr<UTextBlock> StatusText;
};
UCLASS()
class REALORFAKE_API UROFCinematicInputWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& Geometry, const FKeyEvent& Event) override;
};

