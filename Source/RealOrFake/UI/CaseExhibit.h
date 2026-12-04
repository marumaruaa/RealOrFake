#pragma once

#include "UI/CaseType.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

// Printed facsimiles use the original exhibit text verbatim. Decorative fields contain no case facts.
inline TSharedRef<SWidget> MakeExhibitBody(const FString& Id,const FString& Text,float Scale)
{
    const bool Hand = Id == TEXT("o_note") || Id == TEXT("o_beautymemo") || Id == TEXT("o_entry");
    const bool Till = Id == TEXT("o_order") || Id == TEXT("o_receipt");
    const bool Phone = Id == TEXT("o_phone");
    const bool News = Id == TEXT("o_news");
    const bool Form = Id == TEXT("o_repair") || Id == TEXT("o_roster") || Id == TEXT("o_shoe") || Id == TEXT("o_entry");
    auto Ink = Phone ? FLinearColor(.68f,.75f,.7f) : FLinearColor(.055f,.048f,.041f);
    auto Stock = Hand ? FLinearColor(.91f,.81f,.55f) : Till ? FLinearColor(.94f,.93f,.86f) :
        Phone ? FLinearColor(.045f,.065f,.063f) : FLinearColor(.82f,.8f,.73f);
    auto Body = SNew(SVerticalBox);
    auto Rule = [&](float Height) {
        Body->AddSlot().AutoHeight().Padding(0,5)[SNew(SBox).HeightOverride(Height)
            [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink.CopyWithNewOpacity(.45f))]];
    };
    if (Phone || News || Form) Rule(News ? 3 : 1);
    auto Font = CaseType::Font(Hand ? CaseType::Pen : Till ? CaseType::Record : Phone ? CaseType::Terminal : CaseType::Print,(Hand ? 24 : 18)*Scale);
    Body->AddSlot().AutoHeight().Padding(3,10)[SNew(STextBlock).Font(Font).ColorAndOpacity(Ink)
        .LineHeightPercentage(News ? 1.4f : 1.24f).Text(FText::FromString(Text)).AutoWrapText(true)];
    if (Form)
    {
        auto Row = SNew(SHorizontalBox);
        const TCHAR* Left = Id == TEXT("o_repair") ? TEXT("접수 내역") : Id == TEXT("o_entry") ? TEXT("입장") :
            Id == TEXT("o_roster") ? TEXT("회원") : TEXT("상품");
        const TCHAR* Right = Id == TEXT("o_repair") ? TEXT("인수 확인") : Id == TEXT("o_entry") ? TEXT("퇴장") :
            Id == TEXT("o_roster") ? TEXT("출석 확인") : TEXT("수선 확인");
        for (const TCHAR* Column : {Left,Right})
            Row->AddSlot().FillWidth(1).Padding(1)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                .BorderBackgroundColor(FLinearColor(.68f,.69f,.61f)).Padding(5)
                [SNew(STextBlock).Font(CaseType::Font(CaseType::Record,12*Scale)).ColorAndOpacity(Ink).Text(FText::FromString(Column))]];
        Body->AddSlot().AutoHeight()[Row];
        Rule(1);
    }
    if (News)
    {
        Rule(1);
        auto Columns = SNew(SHorizontalBox);
        for (int32 Col=0;Col<3;++Col)
        {
            auto Newsprint = SNew(SVerticalBox);
            Columns->AddSlot().FillWidth(1).Padding(5,3)[Newsprint];
            for (int32 I=0;I<5;++I)
                Newsprint->AddSlot().AutoHeight().Padding(0,2,I==4 ? 20+9*Col : 0,0)
                    [SNew(SBox).HeightOverride(1.5f)[SNew(SBorder).Padding(0).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                    .BorderBackgroundColor(Ink.CopyWithNewOpacity(.36f))]];
        }
        Body->AddSlot().AutoHeight()[Columns];
    }

    if (Till)
    {
        auto Bars = SNew(SHorizontalBox);
        FRandomStream Pattern(2014);
        for (int32 I=0;I<47;++I)
            Bars->AddSlot().AutoWidth().Padding(0,0,Pattern.RandRange(1,3),0)[SNew(SBox).WidthOverride(Pattern.RandRange(1,4)).HeightOverride(17)
                [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Ink)]];
        Body->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0,10)[Bars];
    }
    return SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Stock)
        .Padding(FMargin(18,12))[Body];
}
