#pragma once
#include "Widgets/SCompoundWidget.h"
#include "Layout/ArrangedWidget.h"
#include "Rendering/DrawElements.h"

class SCaseThread : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SCaseThread) {}
        SLATE_DEFAULT_SLOT(FArguments,Content)
    SLATE_END_ARGS()
    void Construct(const FArguments& Args) { ChildSlot[Args._Content.Widget]; }
    TWeakPtr<SWidget> Evidence, Testimony;
    double HighlightTime = -10;

    virtual int32 OnPaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& Clip,
        FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle& Style,bool Enabled) const override
    {
        const int32 Top = SCompoundWidget::OnPaint(Args,G,Clip,Out,Layer,Style,Enabled);
        auto A = Evidence.Pin(), B = Testimony.Pin();
        if (!A || !B) return Top;
        TSet<TSharedRef<SWidget>> Pins{A.ToSharedRef(),B.ToSharedRef()};
        TMap<TSharedRef<SWidget>,FArrangedWidget> Found;
        if (!FindChildGeometries(G,Pins,Found)) return Top;
        auto End = [&](const TSharedRef<SWidget>& Card,bool Right) {
            const FGeometry& Box = Found.FindChecked(Card).Geometry;
            return FVector2f(G.AbsoluteToLocal(Box.LocalToAbsolute(FVector2D(Right ? Box.GetLocalSize().X-5 : 5,12))));
        };
        const FVector2f From = End(A.ToSharedRef(),true), To = End(B.ToSharedRef(),false);
        const float Pulse = FMath::Clamp(1.-(FPlatformTime::Seconds()-HighlightTime)/.35,0.,1.);
        FSlateDrawElement::MakeLines(Out,Top+1,G.ToPaintGeometry(),
            {From,(From+To)*.5f+FVector2f(0,4),To},ESlateDrawEffect::None,
            FLinearColor(.5f,.026f,.015f)*Style.GetColorAndOpacityTint(),true,2+2*Pulse);
        return Top+1;
    }
};
