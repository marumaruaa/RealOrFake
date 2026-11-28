#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ROFPromptWidget.generated.h"

class UTextBlock;

UCLASS()
class REALORFAKE_API UROFPromptWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void SetPrompt(const FText& Text);
protected:
	virtual void NativeOnInitialized() override;
private:
	UPROPERTY() TObjectPtr<UTextBlock> PromptText;
};
