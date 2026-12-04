#include "ROFInvestigation.h"
#include "UI/CaseType.h"
#include "UI/SCaseThread.h"
#include "Brushes/SlateColorBrush.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/CoreStyle.h"

FString UROFFieldJournal::Connect(const FString &Evidence, const FString &Testimony)
{
    const auto *Case = Current();
    if (!Case || Evidence.IsEmpty() || Testimony.IsEmpty())
        return TEXT("양쪽에서 카드 한 장씩 선택하세요.");
    auto Collected = [&](const FString &Id, bool Witness) {
        return Notes().ContainsByPredicate([&](const FFieldNote &Note) {
            return Note.CaseId == Case->Id && Note.Id == Id && Note.Witness == Witness;
        });
    };
    if (!Collected(Evidence, false) || !Collected(Testimony, true))
        return TEXT("수첩에 등록된 카드만 연결할 수 있습니다.");
    for (const auto &Rule : Case->Inferences)
    {
        if (Rule.Evidence != Evidence || Rule.Testimony != Testimony)
            continue;
        if (!Acquire(Rule.Id))
            return TEXT("이미 기록한 연결입니다.  ") + Rule.Title;
        return Rule.Kind + TEXT(" 발견  ·  ") + Rule.Title + TEXT("\n") + Rule.Detail;
    }
    return TEXT("두 자료만으로 뒷받침할 수 있는 추론이 없습니다.");
}
void UROFFieldPanel::PickCard(const FString &Id)
{
    if (!bAnalysis)
        return;
    auto *J = GetGameInstance()->GetSubsystem<UROFFieldJournal>();
    for (const auto &N : J->Notes())
    {
        if (N.CaseId != J->Current()->Id || N.Id != Id)
            continue;
        FString &Selected = N.Witness ? Testimony : Evidence;
        Cue(TEXT("Select"));
        Selected = Selected == Id ? FString() : Id;
        Notice.Reset();
        Draw();
        return;
    }
}
void UROFFieldPanel::ConnectCards()
{
    if (!bAnalysis)
        return;
    Notice = GetGameInstance()->GetSubsystem<UROFFieldJournal>()->Connect(Evidence, Testimony);
    Cue(TEXT("Thread"));
    HighlightTime = FPlatformTime::Seconds();
    Draw();
}
void UROFFieldPanel::DrawBoard(UROFFieldJournal &J)
{
    Line(TEXT("사건 분석 보드"), 26, FLinearColor::White);
    Line(TEXT("물적 증거와 진술을 한 장씩 골라 대조하세요."), 15, FLinearColor(.8f, .78f, .67f));
    Button(TEXT("선택한 두 자료 연결"), [this]() { ConnectCards(); });
    if (!Notice.IsEmpty())
        Line(Notice, 16, FLinearColor(.92f, .76f, .48f));
    TSharedRef<SHorizontalBox> Columns = SNew(SHorizontalBox);
    auto Thread = SNew(SCaseThread)[Columns];
    Thread->HighlightTime = HighlightTime;
    Lines->AddSlot().AutoHeight()[Thread];
    static const FButtonStyle PaperStyle = [] {
        FButtonStyle S;
        S.SetNormal(FSlateColorBrush(FLinearColor::White));
        S.SetHovered(FSlateColorBrush(FLinearColor(.94f,.91f,.79f)));
        S.SetPressed(FSlateColorBrush(FLinearColor(.83f,.79f,.64f)));
        return S;
    }();
    for (bool Witness : {false, true})
    {
        TSharedRef<SVerticalBox> Stack = SNew(SVerticalBox);
        Columns->AddSlot().FillWidth(1).Padding(4)[Stack];
        Stack->AddSlot().AutoHeight().Padding(
            0, 6)[SNew(STextBlock).Text(FText::FromString(Witness ? TEXT("인물 진술") : TEXT("물적 증거")))];
        int32 Count = 0;
        for (const auto &N : J.Notes())
        {
            if (N.CaseId != J.Current()->Id || N.Witness != Witness)
                continue;
            ++Count;
            const bool Selected = (Witness ? Testimony : Evidence) == N.Id;
            auto Color = Selected ? FLinearColor(.97f,.84f,.53f) : Witness ? FLinearColor(.85f,.74f,.46f) : FLinearColor(.86f,.85f,.78f);
            TSharedPtr<SButton> Card;
            auto Mount = SNew(SOverlay);
            Stack->AddSlot().AutoHeight().Padding(2,6)[Mount];
            const auto* White = FCoreStyle::Get().GetBrush("WhiteBrush");
            Mount->AddSlot().Padding(3,4,0,0)[SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(0,0,0,.24f))];
            Mount->AddSlot().Padding(0,0,3,4)[SAssignNew(Card,SButton).ButtonStyle(&PaperStyle).ButtonColorAndOpacity(Color).ContentPadding(FMargin(16,12)).OnClicked_Lambda(
                [this, Id = N.Id]() {
                    PickCard(Id);
                    return FReply::Handled();
                })[SNew(STextBlock)
                       .Font(CaseType::Font(Witness ? CaseType::Pen : CaseType::Print,Witness ? 20 : 15))
                       .ColorAndOpacity(FLinearColor(.047f,.036f,.028f))
                       .AutoWrapText(true)
                       .Text(FText::FromString((Selected ? TEXT("●  ") : TEXT("○  ")) + N.Name + TEXT("  ·  ") +
                                               N.Time + TEXT("\n") + N.Place + TEXT("\n") + N.Detail))]];
            static const FSlateRoundedBoxBrush Pin(FLinearColor(.44f,.055f,.032f),5.f);
            Mount->AddSlot().HAlign(Witness ? HAlign_Left : HAlign_Right).VAlign(VAlign_Top).Padding(3,8,4,0)
                [SNew(SBox).Visibility(EVisibility::HitTestInvisible).WidthOverride(8).HeightOverride(8)[SNew(SBorder).Padding(0).BorderImage(&Pin)]];
            if (!Witness)
                Mount->AddSlot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(12,0)
                    [SNew(SBox).Visibility(EVisibility::HitTestInvisible).WidthOverride(35).HeightOverride(6)
                        [SNew(SBorder).BorderImage(White).Padding(0).BorderBackgroundColor(FLinearColor(.72f,.65f,.46f,.82f))]];
            if (Selected) (Witness ? Thread->Testimony : Thread->Evidence) = Card;
        }
        if (!Count)
            Stack->AddSlot().AutoHeight()[SNew(STextBlock)
                                              .Text(FText::FromString(TEXT("현장에서 확보한 자료가 없습니다.")))
                                              .AutoWrapText(true)];
    }
}
void UROFFieldPanel::DrawResults(UROFFieldJournal &J)
{
    Line(TEXT("사건 분석 기록"), 19, FLinearColor(.85f, .65f, .32f));
    bool Found = false;
    for (const auto &R : J.Current()->Inferences)
    {
        if (!J.Has(R.Id))
            continue;
        Found = true;
        Line(R.Kind + TEXT("  ·  ") + R.Title, 17, FLinearColor::White);
        Line(R.Detail, 15, FLinearColor(.87f, .84f, .75f));
        for (const auto &N : J.Notes())
            if (N.CaseId == J.Current()->Id && (N.Id == R.Evidence || N.Id == R.Testimony))
                Line(TEXT("근거  ·  ") + N.Name + TEXT("  /  ") + N.Place, 13, FLinearColor(.75f, .76f, .7f));
    }
    if (!Found)
        Line(TEXT("아직 기록된 분석이 없습니다."), 14, FLinearColor::Gray);
}

#include "UI/CaseLayoutCapture.inl"
