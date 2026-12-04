#pragma once
#include "Fonts/CompositeFont.h"
#include "Fonts/SlateFontInfo.h"
#include "Misc/Paths.h"

namespace CaseType
{
enum EFace { Dialogue, Terminal, Print, Pen, Record };
inline FSlateFontInfo Font(EFace Face, float Size)
{
    static const TArray<TSharedPtr<const FCompositeFont>> Faces = [] {
        TArray<TSharedPtr<const FCompositeFont>> Result;
        for (const TCHAR* File : {TEXT("Pretendard.otf"), TEXT("NotoSansKR.ttf"), TEXT("NanumMyeongjo.ttf"), TEXT("NanumPen.ttf"), TEXT("D2Coding.ttf")})
        {
            const FString Dir = FPaths::ProjectContentDir() / TEXT("Slate/CaseFonts");
            auto Family = MakeShared<FCompositeFont>(TEXT("Regular"), Dir / File, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
            Family->FallbackTypeface.Typeface.Fonts.Emplace(TEXT("Regular"), Dir / TEXT("Pretendard.otf"), EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
            Result.Add(Family);
        }
        return Result;
    }();
    return FSlateFontInfo(Faces[Face], Size);
}
}
