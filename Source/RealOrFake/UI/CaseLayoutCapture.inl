#if WITH_DEV_AUTOMATION_TESTS
#include "Blueprint/UserWidget.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/UserInterfaceSettings.h"
#include "Engine/World.h"
#include "HAL/FileManager.h"
#include "HAL/IConsoleManager.h"
#include "ImageUtils.h"
#include "Investigation/ROFInvestigation.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Widgets/Text/STextBlock.h"
#include "Office/ROFWorkWidget.h"
#include "Slate/WidgetRenderer.h"
#include "UObject/UObjectIterator.h"

namespace
{
FString CaseControlGeometry(const TSharedRef<SWidget>& Widget, FString& Rows)
{
    FString Caption;
    if (!Widget->GetVisibility().IsVisible()) return Caption;
    if (Widget->GetType() == FName(TEXT("STextBlock")))
        Caption = StaticCastSharedRef<STextBlock>(Widget)->GetText().ToString();
    FChildren* Children = Widget->GetChildren();
    for (int32 I=0;I<Children->Num();++I)
        Caption += CaseControlGeometry(Children->GetChildAt(I),Rows);
    if (Widget->GetType() == FName(TEXT("SButton")))
    {
        const auto& Geometry = Widget->GetCachedGeometry();
        const auto Center = Geometry.LocalToAbsolute(Geometry.GetLocalSize()*.5);
        Rows += FString::Printf(TEXT("%.1f\t%.1f\t%s\n"),Center.X,Center.Y,*Caption.Replace(TEXT("\n"),TEXT(" ")));
    }
    return Caption;
}
}

// Capture the live UI at native layout resolution even on a smaller laptop display.
static FAutoConsoleCommandWithWorldAndArgs CaptureCaseLayout(
    TEXT("rof.UI.CaptureLayouts"), TEXT("Capture the open case UI at supported resolutions."),
    FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args,UWorld* World) {
        if (!World || World->WorldType != EWorldType::PIE || Args.Num() != 1) return;
        for (TObjectIterator<UUserWidget> It; It; ++It)
        {
            if (It->GetWorld() != World || !It->IsInViewport() ||
                !(It->IsA<UROFWorkWidget>() || It->IsA<UROFFieldPanel>())) continue;
            const FString Directory = FPaths::ProjectSavedDir() / TEXT("UIReview/Layouts");
            IFileManager::Get().MakeDirectory(*Directory,true);
            if (Args[0] == TEXT("Controls"))
            {
                FString Rows;
                CaseControlGeometry(It->TakeWidget(),Rows);
                FFileHelper::SaveStringToFile(Rows,*(Directory / TEXT("Controls.tsv")),FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
                return;
            }
            for (FIntPoint Size : {FIntPoint(1366,768),FIntPoint(1920,1080),FIntPoint(2560,1440)})
            {
                const float Scale = GetDefault<UUserInterfaceSettings>()->GetDPIScaleBasedOnSize(Size);
                FWidgetRenderer Renderer(true);
                auto* Target = FWidgetRenderer::CreateTargetFor(FVector2D(Size),TF_Bilinear,true);
                Renderer.DrawWidget(Target,It->TakeWidget(),Scale,FVector2D(Size),0.f);
                const FString File = FString::Printf(TEXT("%s_%dx%d.png"),*FPaths::MakeValidFileName(Args[0]),Size.X,Size.Y);
                TUniquePtr<FArchive> Writer(IFileManager::Get().CreateFileWriter(*(Directory/File)));
                if (Writer) FImageUtils::ExportRenderTarget2DAsPNG(Target,*Writer);
            }
            return;
        }
    }));
#endif
