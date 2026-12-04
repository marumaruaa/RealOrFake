#include "ROFWorkWidget.h"
#include "UI/CaseType.h"
#include "Investigation/ROFInvestigation.h"
#include "Components/ScrollBox.h"
#include "Sound/SoundWave.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "InputCoreTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/ScaleBox.h"
#include "Components/SizeBox.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Slider.h"
#include "MediaPlayer.h"
#include "MediaTexture.h"
#include "MediaSoundComponent.h"
#include "MediaSource.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"

UROFWorkWidget::UROFWorkWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Game/RealOrFake/UI/M_ROFVideo.M_ROFVideo"));
	if (Material.Succeeded()) VideoMaterial = Material.Object;
}

void UROFWorkWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("WorkRoot"));
	WidgetTree->RootWidget = Root;
	UBorder* Backdrop = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Backdrop"));
	Backdrop->SetBrushColor(FLinearColor(.027f, .044f, .052f, .98f));
	UCanvasPanelSlot* BackgroundSlot = Root->AddChildToCanvas(Backdrop);
	BackgroundSlot->SetAnchors(FAnchors(0, 0, 1, 1));
	BackgroundSlot->SetOffsets(FMargin(0));

	UVerticalBox* Layout = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("WorkLayout"));
	UCanvasPanelSlot* PanelSlot = Root->AddChildToCanvas(Layout);
	PanelSlot->SetAnchors(FAnchors(.06f, .06f, .94f, .94f));
	PanelSlot->SetOffsets(FMargin(0));
	const auto MakeText = [this](const TCHAR* Name, const FText& Text, int32 Size, FLinearColor Color)
	{
		UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
		Label->SetText(Text);
		FSlateFontInfo Font = CaseType::Font(FCString::Strcmp(Name,TEXT("TimeStatus")) == 0 || FCString::Strcmp(Name,TEXT("CaseStatus")) == 0 ? CaseType::Record : CaseType::Terminal, Size);
		Label->SetFont(Font);
		Label->SetColorAndOpacity(FSlateColor(Color));
		return Label;
	};
	Layout->AddChildToVerticalBox(MakeText(TEXT("Title"), FText::FromString(TEXT("영상검증지원실   /   CCTV 자료 판독")), 24, FLinearColor::White))->SetPadding(FMargin(0, 0, 0, 22));
	UHorizontalBox* CaseRow = WidgetTree->ConstructWidget<UHorizontalBox>();
	Layout->AddChildToVerticalBox(CaseRow)->SetPadding(FMargin(0, 0, 0, 8));
	CaseStatus = MakeText(TEXT("CaseStatus"), FText::GetEmpty(), 14, FLinearColor(.5f,.6f,.65f));
	CaseRow->AddChildToHorizontalBox(CaseStatus)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	NextButton = WidgetTree->ConstructWidget<UButton>();
	NextButton->SetContent(MakeText(TEXT("NextCaseLabel"), FText::FromString(TEXT("다음 자료")), 12, FLinearColor::White));
	NextButton->SetBackgroundColor(FLinearColor(.035f,.041f,.049f));
	NextButton->OnClicked.AddDynamic(this, &UROFWorkWidget::NextCase);
	CaseRow->AddChildToHorizontalBox(NextButton);

	UBorder* Video = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("VideoPlaceholder"));
	Video->SetBrushColor(FLinearColor(.012f, .017f, .022f));
	Video->SetHorizontalAlignment(HAlign_Fill);
	Video->SetVerticalAlignment(VAlign_Fill);
	Video->SetClipping(EWidgetClipping::ClipToBounds);
	UOverlay* VideoOverlay = WidgetTree->ConstructWidget<UOverlay>();
	Video->SetContent(VideoOverlay);
	UScaleBox* VideoScale = WidgetTree->ConstructWidget<UScaleBox>();
	VideoScale->SetStretch(EStretch::ScaleToFit);
	UOverlaySlot* ScaleSlot = VideoOverlay->AddChildToOverlay(VideoScale);
	ScaleSlot->SetHorizontalAlignment(HAlign_Fill);
	ScaleSlot->SetVerticalAlignment(VAlign_Fill);
	VideoImage = WidgetTree->ConstructWidget<UImage>();
	VideoImage->SetDesiredSizeOverride(FVector2D(1920,1080));
	VideoScale->SetContent(VideoImage);
	MediaStatus = MakeText(TEXT("MediaStatus"), FText::FromString(TEXT("자료를 선택하세요")), 20, FLinearColor(.55f,.65f,.72f));
	UOverlaySlot* StatusSlot = VideoOverlay->AddChildToOverlay(MediaStatus);
	StatusSlot->SetHorizontalAlignment(HAlign_Center);
	StatusSlot->SetVerticalAlignment(VAlign_Center);
	UHorizontalBox* Workspace = WidgetTree->ConstructWidget<UHorizontalBox>();
    auto* ScreenSlot = Workspace->AddChildToHorizontalBox(Video);
    ScreenSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
    UScrollBox* Archive = WidgetTree->ConstructWidget<UScrollBox>();
    USizeBox* Side = WidgetTree->ConstructWidget<USizeBox>();
    Side->SetWidthOverride(204);
    Side->SetContent(Archive);
    Workspace->AddChildToHorizontalBox(Side)->SetPadding(FMargin(18,0,0,0));
    auto AddRecord = [&](const FString& Caption,float Size,FLinearColor Color) {
        auto* Text = WidgetTree->ConstructWidget<UTextBlock>();
        Text->SetText(FText::FromString(Caption));
        Text->SetFont(CaseType::Font(CaseType::Terminal,Size));
        Text->SetAutoWrapText(true);
        Text->SetColorAndOpacity(Color);
        Archive->AddChild(Text);
    };
    const FLinearColor Heading(.75f,.8f,.76f), Muted(.52f,.61f,.6f);
    AddRecord(TEXT("수사 기록 열람"),18,Heading);
    auto* Journal = GetGameInstance()->GetSubsystem<UROFFieldJournal>();
    if (const auto* File = Journal->Current())
    {
        AddRecord(File->Title,15,Heading);
        AddRecord(File->Date,13,Muted);
        for (bool Witness : {false,true})
        {
            AddRecord(Witness ? TEXT("\n진술 목록") : TEXT("\n물증 목록"),14,Heading);
            int32 Count = 0;
            for (const auto& Note : Journal->Notes())
                if (Note.CaseId == File->Id && Note.Witness == Witness)
                {
                    AddRecord(Note.Name,14,Muted);
                    ++Count;
                }
            if (!Count) AddRecord(TEXT("등록 자료 없음"),13,Muted);
        }
    }
    else AddRecord(TEXT("등록 자료 없음"),13,Muted);
    UVerticalBoxSlot* VideoSlot = Layout->AddChildToVerticalBox(Workspace);
	VideoSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	VideoSlot->SetPadding(FMargin(0, 0, 0, 20));
	Timeline = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), TEXT("Timeline"));
	Timeline->SetSliderBarColor(FLinearColor(.13f,.17f,.2f));
	Timeline->SetSliderHandleColor(FLinearColor(.55f,.65f,.7f));
	Timeline->OnValueChanged.AddDynamic(this, &UROFWorkWidget::SeekVideo);
	Timeline->OnMouseCaptureBegin.AddDynamic(this, &UROFWorkWidget::BeginScrub);
	Timeline->OnMouseCaptureEnd.AddDynamic(this, &UROFWorkWidget::EndScrub);
	Layout->AddChildToVerticalBox(Timeline);
	TimeStatus = MakeText(TEXT("TimeStatus"), FText::FromString(TEXT("00:00 / 00:00")), 12, FLinearColor(.5f,.6f,.65f));
	Layout->AddChildToVerticalBox(TimeStatus)->SetPadding(FMargin(0,4,0,8));

	// Scale the whole strip uniformly on smaller viewports; never clip individual labels.
	UScaleBox* ControlScale = WidgetTree->ConstructWidget<UScaleBox>();
	ControlScale->SetStretch(EStretch::ScaleToFit);
	ControlScale->SetStretchDirection(EStretchDirection::DownOnly);
	Layout->AddChildToVerticalBox(ControlScale);
	USizeBox* ControlSize = WidgetTree->ConstructWidget<USizeBox>();
	ControlSize->SetWidthOverride(1240);
	ControlScale->SetContent(ControlSize);
	UBorder* Frame = WidgetTree->ConstructWidget<UBorder>();
	Frame->SetBrush(FSlateRoundedBoxBrush(FLinearColor(.019f, .023f, .029f), 3.f, FLinearColor(.12f, .14f, .16f), 1.f));
	Frame->SetPadding(FMargin(12, 10));
	ControlSize->SetContent(Frame);
	UHorizontalBox* Choices = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("Controls"));
	Frame->SetContent(Choices);
	FButtonStyle CCTVStyle;
	CCTVStyle.SetNormal(FSlateRoundedBoxBrush(FLinearColor(.035f, .041f, .049f), 3.f, FLinearColor(.19f, .22f, .25f), 1.f));
	CCTVStyle.SetHovered(FSlateRoundedBoxBrush(FLinearColor(.075f, .09f, .105f), 3.f, FLinearColor(.38f, .45f, .49f), 1.f));
	CCTVStyle.SetPressed(FSlateRoundedBoxBrush(FLinearColor(.014f, .019f, .024f), 3.f, FLinearColor(.27f, .34f, .38f), 1.f));
	CCTVStyle.SetDisabled(FSlateRoundedBoxBrush(FLinearColor(.021f, .025f, .03f), 3.f, FLinearColor(.075f, .09f, .105f), 1.f));
	if (auto* Click = LoadObject<USoundWave>(nullptr,TEXT("/Game/RealOrFake/CaseAudio/Select.Select")))
        CCTVStyle.PressedSlateSound.SetResourceObject(Click);
    CCTVStyle.SetNormalPadding(FMargin(8, 6));
	CCTVStyle.SetPressedPadding(FMargin(8, 7, 8, 5));
	const auto MakeButton = [this, &MakeText, &CCTVStyle, Choices](const TCHAR* Name, const TCHAR* Caption, float Weight, bool bEnabled)
	{
		UBorder* Shadow = WidgetTree->ConstructWidget<UBorder>();
		Shadow->SetBrush(FSlateRoundedBoxBrush(FLinearColor(.002f, .003f, .004f), 4.f));
		Shadow->SetPadding(FMargin(1, 1, 1, 3));
		UHorizontalBoxSlot* ButtonSlot = Choices->AddChildToHorizontalBox(Shadow);
		FSlateChildSize Proportion(ESlateSizeRule::Fill);
		Proportion.Value = Weight;
		ButtonSlot->SetSize(Proportion);
		ButtonSlot->SetPadding(FMargin(4, 0));
		UBorder* Rim = WidgetTree->ConstructWidget<UBorder>();
		Rim->SetBrushColor(FLinearColor(.095f, .11f, .13f));
		Rim->SetPadding(FMargin(0, 1, 0, 0));
		Shadow->SetContent(Rim);
		UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
		Button->SetStyle(CCTVStyle);
		Button->SetIsEnabled(bEnabled);
		UTextBlock* Text = MakeText(*FString::Printf(TEXT("%sLabel"), Name), FText::FromString(Caption), 16,
			bEnabled ? FLinearColor(.78f, .83f, .86f) : FLinearColor(.28f, .32f, .35f));
		Text->SetJustification(ETextJustify::Center);
		Text->SetShadowOffset(FVector2D(0, 1));
		Text->SetShadowColorAndOpacity(FLinearColor(0, 0, 0, .8f));
		Button->SetContent(Text);
		Rim->SetContent(Button);
		return Button;
	};
	const auto AddSeparator = [this, Choices]()
	{
		UBorder* Separator = WidgetTree->ConstructWidget<UBorder>();
		Separator->SetBrushColor(FLinearColor(.1f, .12f, .14f));
		Separator->SetPadding(FMargin(1, 0));
		Choices->AddChildToHorizontalBox(Separator)->SetPadding(FMargin(10, 1));
	};
	PlayButton = MakeButton(TEXT("PlayButton"), TEXT("재생"), 85, true);
	PauseButton = MakeButton(TEXT("PauseButton"), TEXT("일시정지"), 85, true);
	StopButton = MakeButton(TEXT("StopButton"), TEXT("정지"), 85, true);
	SpeedButton = MakeButton(TEXT("SpeedButton"), TEXT("1x"), 65, true);
	RateLabel = Cast<UTextBlock>(SpeedButton->GetContent());
	SpeedButton->SetToolTipText(FText::FromString(TEXT("지원되는 배속 순환: 0.5x / 1x / 1.5x / 2x")));
	PlayButton->OnClicked.AddDynamic(this, &UROFWorkWidget::PlayVideo);
	PauseButton->OnClicked.AddDynamic(this, &UROFWorkWidget::PauseVideo);
	StopButton->OnClicked.AddDynamic(this, &UROFWorkWidget::StopVideo);
	SpeedButton->OnClicked.AddDynamic(this, &UROFWorkWidget::CycleRate);
	AddSeparator();
	UButton* Real = MakeButton(TEXT("RealButton"), TEXT("REAL"), 185, true);
	UButton* AI = MakeButton(TEXT("AIButton"), TEXT("AI"), 185, true);
	UButton* Manipulated = MakeButton(TEXT("ManipulatedButton"), TEXT("MANIPULATED"), 220, true);
	RealButton = Real;
	AIButton = AI;
	ManipulatedButton = Manipulated;
	Real->OnClicked.AddDynamic(this, &UROFWorkWidget::SelectReal);
	AI->OnClicked.AddDynamic(this, &UROFWorkWidget::SelectAI);
	Manipulated->OnClicked.AddDynamic(this, &UROFWorkWidget::SelectManipulated);
	AddSeparator();
	UButton* Exit = MakeButton(TEXT("ExitButton"), TEXT("닫기"), 110, true);
	Exit->OnClicked.AddDynamic(this, &UROFWorkWidget::RequestExit);
	VerdictStatus = MakeText(TEXT("VerdictStatus"), FText::GetEmpty(), 13, FLinearColor(.6f,.7f,.75f));
	VerdictStatus->SetAutoWrapText(true);
	Layout->AddChildToVerticalBox(VerdictStatus)->SetPadding(FMargin(0,8,0,0));
	FractureVeil=WidgetTree->ConstructWidget<UBorder>();
	FractureVeil->SetBrushColor(FLinearColor::Black);
	FractureVeil->SetVisibility(ESlateVisibility::HitTestInvisible);
	FractureVeil->SetRenderOpacity(0);
	UCanvasPanelSlot* VeilSlot=Root->AddChildToCanvas(FractureVeil);
	VeilSlot->SetAnchors(FAnchors(0,0,1,1));
	VeilSlot->SetOffsets(FMargin(0));
	RefreshControls();
}

FReply UROFWorkWidget::NativeOnPreviewKeyDown(const FGeometry& Geometry, const FKeyEvent& Event)
{
	if (Event.GetKey() == EKeys::Escape || Event.GetKey() == EKeys::E)
	{
		if (!Event.IsRepeat()) RequestExit();
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(Geometry, Event);
}

void UROFWorkWidget::RequestVerdict(EROFVerdict Verdict)
{
	if (bFracturePresentation || !CurrentCase || !bMediaReady || (Verdict == EROFVerdict::Manipulated && !CurrentCase->bAllowManipulated)) return;
	LastRequestedVerdict = Verdict;
	++SelectionCount;
	SessionAnswers.Add(CurrentCase->CaseId, Verdict);
	RefreshVerdict();
	OnVerdictRequested.Broadcast(Verdict);
}
void UROFWorkWidget::SelectReal() { RequestVerdict(EROFVerdict::Real); }
void UROFWorkWidget::SelectAI() { RequestVerdict(EROFVerdict::AI); }
void UROFWorkWidget::SelectManipulated() { RequestVerdict(EROFVerdict::Manipulated); }
void UROFWorkWidget::RequestExit() { OnExitRequested.Broadcast(); }

void UROFWorkWidget::InitializeCases(const TArray<TObjectPtr<UROFCaseData>>& InCases)
{
	CaseList = InCases;
	CaseIndex = 0;
	MediaPlayer = NewObject<UMediaPlayer>(this);
	MediaPlayer->PlayOnOpen = false;
	MediaPlayer->OnMediaOpened.AddDynamic(this, &UROFWorkWidget::MediaOpened);
	MediaPlayer->OnMediaOpenFailed.AddDynamic(this, &UROFWorkWidget::MediaFailed);
	MediaPlayer->OnEndReached.AddDynamic(this, &UROFWorkWidget::MediaEnded);
	MediaTexture = NewObject<UMediaTexture>(this);
	MediaTexture->NewStyleOutput = true;
	MediaTexture->AutoClear = true;
	MediaTexture->SetMediaPlayer(MediaPlayer);
	MediaTexture->UpdateResource();
	if (VideoMaterial)
	{
		VideoMID = UMaterialInstanceDynamic::Create(VideoMaterial, this);
		VideoMID->SetTextureParameterValue(TEXT("VideoTexture"), MediaTexture);
		VideoImage->SetBrushFromMaterial(VideoMID);
	}
	if (GetOwningPlayer())
	{
		MediaSound = NewObject<UMediaSoundComponent>(GetOwningPlayer());
		MediaSound->bIsUISound = true;
		MediaSound->bAllowSpatialization = false;
		MediaSound->SetMediaPlayer(MediaPlayer);
		MediaSound->RegisterComponent();
		MediaSound->Start();
	}
	OpenCurrentCase();
}

void UROFWorkWidget::OpenCurrentCase()
{
	bMediaReady = false; bPlaying = false; bAtEnd = false; bStopped = false; bScrubbing = false;
	PlaybackSeconds = 0; DurationSeconds = 0; PlaybackRate = 1;
	RateLabel->SetText(FText::FromString(TEXT("1x")));
	MediaPlayer->Close();
	CurrentCase = CaseList.IsValidIndex(CaseIndex) ? CaseList[CaseIndex] : nullptr;
	VideoImage->SetVisibility(ESlateVisibility::Hidden);
	MediaStatus->SetVisibility(ESlateVisibility::HitTestInvisible);
	MediaStatus->SetText(FText::FromString(TEXT("자료 불러오는 중")));
	CaseStatus->SetText(CurrentCase ? FText::Format(FText::FromString(TEXT("영상 자료   /   {0}     {1}")), FText::FromName(CurrentCase->CaseId), CurrentCase->Title) : FText::FromString(TEXT("NO CASE")));
	RefreshVerdict();
	RefreshControls();
	if (!VideoMID || !CurrentCase || !CurrentCase->VideoSource || !MediaPlayer->OpenSource(CurrentCase->VideoSource)) MediaFailed(TEXT(""));
}

void UROFWorkWidget::MediaOpened(FString Url)
{
	bMediaReady = true;
	MediaPlayer->SetLooping(false);
	MediaStatus->SetText(FText::FromString(TEXT("판독 대기   ·   재생을 눌러 확인")));
	RefreshControls();
}
void UROFWorkWidget::MediaFailed(FString Url)
{
	bMediaReady = false; bPlaying = false;
	MediaStatus->SetText(FText::FromString(TEXT("영상을 열 수 없습니다. 사건의 Video Source와 파일 경로를 확인하세요.")));
	MediaStatus->SetVisibility(ESlateVisibility::HitTestInvisible);
	VideoImage->SetVisibility(ESlateVisibility::Hidden);
	RefreshControls();
}
void UROFWorkWidget::MediaEnded()
{
	bAtEnd = true; bPlaying = false;
	RefreshControls();
}
void UROFWorkWidget::PlayVideo()
{
	if (!MediaPlayer || !bMediaReady) return;
	if ((bAtEnd || bStopped) && !MediaPlayer->Seek(FTimespan::Zero())) return;
	if (MediaPlayer->SetRate(PlaybackRate))
	{
		bAtEnd = false; bStopped = false;
		VideoImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		MediaStatus->SetVisibility(ESlateVisibility::Hidden);
	}
	RefreshControls();
}
void UROFWorkWidget::PauseVideo()
{
	if (MediaPlayer && bMediaReady) MediaPlayer->Pause();
	RefreshControls();
}
void UROFWorkWidget::StopVideo()
{
	if (!MediaPlayer || !bMediaReady) return;
	if (MediaPlayer->Pause() && MediaPlayer->Seek(FTimespan::Zero()))
	{
		bStopped = true; bAtEnd = false; PlaybackSeconds = 0;
		VideoImage->SetVisibility(ESlateVisibility::Hidden);
		MediaStatus->SetVisibility(ESlateVisibility::HitTestInvisible);
		MediaStatus->SetText(FText::FromString(TEXT("재생 정지")));
	}
	RefreshControls();
}
void UROFWorkWidget::CycleRate()
{
	if (!MediaPlayer || !bMediaReady) return;
	const float Rates[] = { .5f, 1.f, 1.5f, 2.f };
	int32 Index = 1;
	for (int32 N = 0; N < 4; ++N) if (FMath::IsNearlyEqual(Rates[N], PlaybackRate)) Index = N;
	for (int32 N = 1; N <= 4; ++N)
	{
		const float Candidate = Rates[(Index + N) % 4];
		if (!MediaPlayer->SupportsRate(Candidate, false) && !MediaPlayer->SupportsRate(Candidate, true)) continue;
		if (MediaPlayer->IsPlaying() && !MediaPlayer->SetRate(Candidate)) continue;
		PlaybackRate = Candidate;
		RateLabel->SetText(FText::FromString(FString::Printf(TEXT("%gx"), PlaybackRate)));
		break;
	}
}
void UROFWorkWidget::BeginScrub()
{
	bScrubbing = true;
	bWasPlaying = MediaPlayer && MediaPlayer->IsPlaying();
	if (bWasPlaying) MediaPlayer->Pause();
}
void UROFWorkWidget::EndScrub()
{
	bScrubbing = false;
	SeekVideo(Timeline->GetValue());
	if (bWasPlaying) PlayVideo();
}
void UROFWorkWidget::SeekVideo(float Value)
{
	if (bUpdatingTimeline || !bMediaReady || !MediaPlayer || !MediaPlayer->SupportsSeeking()) return;
	if (MediaPlayer->Seek(FTimespan::FromSeconds(FMath::Clamp(Value, 0.f, 1.f) * DurationSeconds)))
	{
		bAtEnd = false; bStopped = false;
		VideoImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		MediaStatus->SetVisibility(ESlateVisibility::Hidden);
	}
}
void UROFWorkWidget::NextCase()
{
	if (CaseList.Num() < 2) return;
	CaseIndex = (CaseIndex + 1) % CaseList.Num();
	OpenCurrentCase();
}
void UROFWorkWidget::RefreshVerdict()
{
	Result = EROFCaseResult::Unanswered;
	const EROFVerdict* Answer = CurrentCase ? SessionAnswers.Find(CurrentCase->CaseId) : nullptr;
	if (!Answer) { VerdictStatus->SetText(FText::GetEmpty()); return; }
	LastRequestedVerdict = *Answer;
	if (CurrentCase->UsesFracturePolicy())
	{
		Result = CurrentCase->IsFractureSubmission(*Answer) || *Answer != CurrentCase->SystemVerdict
			? EROFCaseResult::Incorrect : EROFCaseResult::Correct;
		VerdictStatus->SetText(FText::FromString(FString(Result == EROFCaseResult::Incorrect ? TEXT("INCORRECT") : TEXT("CORRECT"))
			+ TEXT("  |  SYSTEM VERDICT: ") + CurrentCase->SystemVerdictLabel()));
		return;
	}
	const FString Label = *Answer == EROFVerdict::Real ? TEXT("REAL") : (*Answer == EROFVerdict::AI ? TEXT("AI") : TEXT("MANIPULATED"));
	if (CurrentCase->CorrectAnswer == EROFVerdict::Unset)
	{
		Result = EROFCaseResult::AwaitingAnswerKey;
		VerdictStatus->SetText(FText::FromString(Label + TEXT(" 선택 / 정답 미설정 — 채점 대기")));
	}
	else
	{
		Result = *Answer == CurrentCase->CorrectAnswer ? EROFCaseResult::Correct : EROFCaseResult::Incorrect;
		VerdictStatus->SetText(FText::FromString(Label + (Result == EROFCaseResult::Correct ? TEXT(" / 정답") : TEXT(" / 오답"))));
	}
}
void UROFWorkWidget::RefreshControls()
{
	bPlaying = MediaPlayer && MediaPlayer->IsPlaying();
	PlayButton->SetIsEnabled(bMediaReady && !bPlaying);
	PauseButton->SetIsEnabled(bMediaReady && bPlaying && MediaPlayer->CanPause());
	StopButton->SetIsEnabled(bMediaReady && MediaPlayer->SupportsSeeking());
	SpeedButton->SetIsEnabled(bMediaReady);
	Timeline->SetIsEnabled(bMediaReady && MediaPlayer->SupportsSeeking() && DurationSeconds > 0);
	RealButton->SetIsEnabled(bMediaReady && CurrentCase);
	AIButton->SetIsEnabled(bMediaReady && CurrentCase);
	ManipulatedButton->SetIsEnabled(bMediaReady && CurrentCase && CurrentCase->bAllowManipulated);
	NextButton->SetVisibility(CaseList.Num() > 1 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	if (bFracturePresentation)
	{
		for (UButton* Control : {PlayButton.Get(),PauseButton.Get(),StopButton.Get(),SpeedButton.Get(),RealButton.Get(),AIButton.Get(),ManipulatedButton.Get(),NextButton.Get()}) Control->SetIsEnabled(false);
		Timeline->SetIsEnabled(false);
	}
}
void UROFWorkWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!MediaPlayer) return;
	if (MediaPlayer->HasError() && bMediaReady) MediaFailed(TEXT(""));
	DurationSeconds = FMath::Max(0.f, static_cast<float>(MediaPlayer->GetDuration().GetTotalSeconds()));
	PlaybackSeconds = bStopped ? 0.f : (bAtEnd ? DurationSeconds : FMath::Max(0.f, static_cast<float>(MediaPlayer->GetTime().GetTotalSeconds())));
	if (!bScrubbing)
	{
		bUpdatingTimeline = true;
		Timeline->SetValue(DurationSeconds > 0 ? PlaybackSeconds / DurationSeconds : 0);
		bUpdatingTimeline = false;
	}
	const int32 Elapsed = static_cast<int32>(PlaybackSeconds);
	const int32 Total = static_cast<int32>(DurationSeconds);
	const TCHAR* TransportState = bAtEnd ? TEXT("END") : (MediaPlayer->IsPlaying() ? TEXT("PLAYING") : (bStopped ? TEXT("STOPPED") : TEXT("PAUSED")));
	TimeStatus->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d / %02d:%02d  |  %s"), Elapsed/60, Elapsed%60, Total/60, Total%60, TransportState)));
	const FIntPoint Dimensions = MediaPlayer->GetVideoTrackDimensions(INDEX_NONE, INDEX_NONE);
	if (Dimensions.X > 0 && Dimensions.Y > 0) VideoImage->SetDesiredSizeOverride(FVector2D(Dimensions));
	if (bFracturePresentation && CurrentCase)
	{
		FractureAge+=InDeltaTime;
		const float Phase=FractureAge/FMath::Clamp(CurrentCase->SequenceDuration,4.f,12.f);
		const float Strength=FMath::Clamp(CurrentCase->GlitchIntensity,0.f,.25f);
		if (Phase>=.5f) MediaStatus->SetText(FText::FromString(TEXT("SYSTEM INTEGRITY ERROR")));
		else if (Phase>=.17f) MediaStatus->SetText(FText::FromString(TEXT("SYSTEM VERDICT: ") + CurrentCase->SystemVerdictLabel()));
		// One slow distortion interval and one dark veil pulse, never a strobe.
		if (Phase>=.33f && Phase<.83f)
		{
			VideoImage->SetRenderTranslation(FVector2D(FMath::Sin(FractureAge*4)*Strength*24,0));
			VideoImage->SetColorAndOpacity(FLinearColor(1,1-Strength,1));
		}
		const float Fade=FMath::Sin(FMath::Clamp((Phase-.83f)/.17f,0.f,1.f)*PI)*Strength;
		FractureVeil->SetRenderOpacity(FMath::Max(0.f,Fade));
	}
	RefreshControls();
}

void UROFWorkWidget::StartFracturePresentation()
{
	bFracturePresentation=true;
	FractureAge=0;
	PauseVideo();
	MediaStatus->SetVisibility(ESlateVisibility::HitTestInvisible);
	MediaStatus->SetColorAndOpacity(FSlateColor(FLinearColor(.9f,.12f,.2f)));
	MediaStatus->SetText(FText::FromString(TEXT("INCORRECT")));
}
void UROFWorkWidget::ShutdownMedia()
{
	bMediaReady = false; bPlaying = false;
	if (MediaSound) { MediaSound->Stop(); MediaSound->SetMediaPlayer(nullptr); MediaSound->DestroyComponent(); MediaSound = nullptr; }
	if (MediaPlayer)
	{
		MediaPlayer->OnMediaOpened.RemoveAll(this);
		MediaPlayer->OnMediaOpenFailed.RemoveAll(this);
		MediaPlayer->OnEndReached.RemoveAll(this);
		MediaPlayer->Close();
	}
}
void UROFWorkWidget::NativeDestruct()
{
	ShutdownMedia();
	Super::NativeDestruct();
}
