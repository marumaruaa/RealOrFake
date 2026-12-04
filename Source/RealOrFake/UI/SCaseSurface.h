#pragma once
#include "Widgets/SCompoundWidget.h"
#include "Rendering/DrawElements.h"
#include "Brushes/SlateDynamicImageBrush.h"
#include "Misc/Paths.h"
#include "Styling/CoreStyle.h"

enum class ECaseSurface { Subtitle, Cork, Notebook, Sheet };
class SCaseSurface : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SCaseSurface) : _Surface(ECaseSurface::Sheet) {}
        SLATE_ARGUMENT(ECaseSurface, Surface)
        SLATE_DEFAULT_SLOT(FArguments, Content)
    SLATE_END_ARGS()
    void Construct(const FArguments& Args)
    {
        Surface = Args._Surface;
        ChildSlot[Args._Content.Widget];
    }
    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& G, const FSlateRect& Clip,
        FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle& Style, bool Enabled) const override
    {
        const FVector2f Size(G.GetLocalSize());
        const auto* White = FCoreStyle::Get().GetBrush("WhiteBrush");
        auto Rect = [&](float X,float Y,float W,float H,FLinearColor Color) {
            FSlateDrawElement::MakeBox(Out,Layer,G.ToPaintGeometry(FVector2f(W,H),FSlateLayoutTransform(FVector2f(X,Y))),White,ESlateDrawEffect::None,Color * Style.GetColorAndOpacityTint());
        };
        if (Surface == ECaseSurface::Subtitle)
        {
            TArray<FSlateGradientStop> Stops;
            Stops.Emplace(FVector2f(0,0),FLinearColor(.013f,.019f,.023f,.62f));
            Stops.Emplace(FVector2f(0,Size.Y*.28),FLinearColor(.012f,.018f,.022f,.94f));
            FSlateDrawElement::MakeGradient(Out,Layer,G.ToPaintGeometry(),Stops,Orient_Horizontal,ESlateDrawEffect::None);
        }
        else
        {
            const bool Cork = Surface == ECaseSurface::Cork;
            Rect(3,5,Size.X,Size.Y,FLinearColor(0,0,0,.28f));
            Rect(0,0,Size.X,Size.Y,Cork ? FLinearColor(.23f,.132f,.072f) : FLinearColor(.87f,.832f,.726f));
            static const FString Dir = FPaths::ProjectContentDir() / TEXT("Slate/CaseSurfaces");
            static const FSlateDynamicImageBrush CorkGrain(FName(*(Dir / TEXT("Cork.png"))),FVector2f(128,128),FLinearColor::White,ESlateBrushTileType::Both);
            static const FSlateDynamicImageBrush PaperGrain(FName(*(Dir / TEXT("Paper.png"))),FVector2f(128,128),FLinearColor::White,ESlateBrushTileType::Both);
            FSlateDrawElement::MakeBox(Out,Layer,G.ToPaintGeometry(),Cork ? &CorkGrain : &PaperGrain,ESlateDrawEffect::None,Style.GetColorAndOpacityTint());
            if (Surface == ECaseSurface::Notebook)
            {
                Rect(12,0,4,Size.Y,FLinearColor(.29f,.23f,.16f));
                Rect(21,0,1,Size.Y,FLinearColor(.64f,.32f,.27f));
                for(float Y=65;Y<Size.Y-8;Y+=29) Rect(24,Y,Size.X-34,1,FLinearColor(.32f,.38f,.37f,.13f));
            }
        }
        return SCompoundWidget::OnPaint(Args,G,Clip,Out,Layer+2,Style,Enabled);
    }
private:
    ECaseSurface Surface;
};
