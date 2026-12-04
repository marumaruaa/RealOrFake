#include "ROFPromptWidget.h"
#include "UI/CaseType.h"
#include "ROFThirdPersonCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

void UROFPromptWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Root;
	PromptText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("InteractionPrompt"));
	FSlateFontInfo Font = CaseType::Font(CaseType::Dialogue,18);
	PromptText->SetFont(Font);
	PromptText->SetShadowOffset(FVector2D(1, 1));
	PromptText->SetShadowColorAndOpacity(FLinearColor::Black);
	UCanvasPanelSlot* PromptSlot = Root->AddChildToCanvas(PromptText);
	PromptSlot->SetAnchors(FAnchors(.5f, .8f));
	PromptSlot->SetAlignment(FVector2D(.5f, .5f));
	PromptSlot->SetAutoSize(true);
	PromptSlot->SetPosition(FVector2D::ZeroVector);
	// Office interaction still traces from the camera; it does not require a visual crosshair.
	if (Cast<AROFThirdPersonCharacter>(GetOwningPlayerPawn()))
	{
	UTextBlock* Crosshair = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Crosshair"));
	Crosshair->SetText(FText::FromString(TEXT("+")));
	Font.Size = 16;
	Crosshair->SetFont(Font);
	Crosshair->SetShadowOffset(FVector2D(1, 1));
	Crosshair->SetShadowColorAndOpacity(FLinearColor::Black);
	UCanvasPanelSlot* CrosshairSlot = Root->AddChildToCanvas(Crosshair);
	CrosshairSlot->SetAnchors(FAnchors(.5f, .5f));
	CrosshairSlot->SetAlignment(FVector2D(.5f, .5f));
	CrosshairSlot->SetPosition(FVector2D::ZeroVector);
	CrosshairSlot->SetAutoSize(true);
	}
	SetVisibility(ESlateVisibility::HitTestInvisible);
	SetPrompt(FText::GetEmpty());
}

void UROFPromptWidget::SetPrompt(const FText& Text)
{
	if (!PromptText) return;
	if (!PromptText->GetText().EqualTo(Text)) PromptText->SetText(Text);
	PromptText->SetVisibility(Text.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}
