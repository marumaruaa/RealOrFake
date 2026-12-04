#include "ROFTerminalPresentationWidgets.h"
#include "ROFPlayerController.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/TextBlock.h"
#include "InputCoreTypes.h"
#include "UI/CaseType.h"

void UROFBootWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (!WidgetTree) WidgetTree=NewObject<UWidgetTree>(this,TEXT("WidgetTree"));
	UBorder* Panel=WidgetTree->ConstructWidget<UBorder>();
	Panel->SetBrushColor(FLinearColor(.008f,.015f,.025f,1));
	Panel->SetPadding(FMargin(28));
	WidgetTree->RootWidget=Panel;
	UVerticalBox* Lines=WidgetTree->ConstructWidget<UVerticalBox>(); Panel->SetContent(Lines);
	UTextBlock* Title=WidgetTree->ConstructWidget<UTextBlock>();
	Title->SetText(FText::FromString(TEXT("영상검증지원실")));
	Title->SetColorAndOpacity(FLinearColor(.6f,.85f,.9f,1));
	FSlateFontInfo Font=CaseType::Font(CaseType::Terminal,26); Title->SetFont(Font);
	Lines->AddChildToVerticalBox(Title)->SetPadding(FMargin(0,70,0,32));
	StatusText=WidgetTree->ConstructWidget<UTextBlock>();
	Font.Size=19; StatusText->SetFont(Font);
	StatusText->SetColorAndOpacity(FLinearColor(.45f,.65f,.7f,1));
	Lines->AddChildToVerticalBox(StatusText);
	SetProgress(0);
}
void UROFBootWidget::SetProgress(float Progress)
{
	if (StatusText) StatusText->SetText(FText::FromString(Progress<.45f?TEXT("업무 단말기 준비 중"):Progress<.95f?TEXT("영상 자료실 연결 중"):TEXT("자료 열람 준비 완료")));
}
void UROFCinematicInputWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized(); SetIsFocusable(true);
	if (!WidgetTree) WidgetTree=NewObject<UWidgetTree>(this,TEXT("WidgetTree"));
	UBorder* Surface=WidgetTree->ConstructWidget<UBorder>();
	Surface->SetBrushColor(FLinearColor::Transparent); WidgetTree->RootWidget=Surface;
}
FReply UROFCinematicInputWidget::NativeOnPreviewKeyDown(const FGeometry& Geometry,const FKeyEvent& Event)
{
	if (Event.GetKey()==EKeys::Escape)
	{
		if (auto* PC=Cast<AROFPlayerController>(GetOwningPlayer())) PC->CloseWork();
		return FReply::Handled();
	}
	// No queued movement, jump or repeated interact input during a camera transition.
	return FReply::Handled();
}

