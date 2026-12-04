#include "ROFInvestigation.h"
#include "GameFramework/WorldSettings.h"
#include "UI/CaseType.h"
#include "UI/SCaseSurface.h"
#include "UI/CaseExhibit.h"
#include "Sound/SoundWave.h"
#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateNoResource.h"
#include "Office/ROFPlayerController.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/CoreStyle.h"

void UROFFieldJournal::Initialize(FSubsystemCollectionBase &Collection)
{
	Super::Initialize(Collection);
	FString Dir = FPaths::ProjectContentDir() / TEXT("Investigation");
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *(Dir / TEXT("*.json")), true, false);
	Files.Sort();
	for (const FString &File : Files)
	{
		FString Json;
		FFieldCase Entry;
		if (FFileHelper::LoadFileToString(Json, *(Dir / File)) &&
		    FJsonObjectConverter::JsonObjectStringToUStruct(Json, &Entry) && !Entry.Id.IsEmpty())
			Cases.Add(MoveTemp(Entry));
		else
			UE_LOG(LogTemp, Error, TEXT("Investigation case could not load: %s"), *File);
	}
	if (Cases.Num())
		CurrentIndex = 0;
}
void UROFFieldJournal::Enter(UWorld *World)
{
	const FString MapName = UGameplayStatics::GetCurrentLevelName(World, true);
	for (int32 i = 0; i < Cases.Num(); ++i)
	{
		if (Cases[i].Map != MapName)
			continue;
		CurrentIndex = i;
        if (World->GetWorldSettings()->ActorHasTag(TEXT("SuspendFieldPopulation"))) return;
		if (UGameplayStatics::GetActorOfClass(World, AROFFieldSubject::StaticClass()))
			return;
		const FString Period = Periods.FindRef(Cases[i].Id);
		TSet<FString> Overrides;
		for (const auto &Row : Cases[i].Subjects)
			if (!Period.IsEmpty() && Row.Period == Period)
				Overrides.Add(Row.Id);
		for (const FFieldSubject &Item : Cases[i].Subjects)
		{
			if (Item.Period.IsEmpty() ? Overrides.Contains(Item.Id) : Item.Period != Period)
				continue;
			auto *Actor = World->SpawnActor<AROFFieldSubject>(AROFFieldSubject::StaticClass(), Item.Position,
			                                                  FRotator(0, Item.Yaw, 0));
			if (Actor)
			{
				Actor->Data = Item;
				Actor->Present();
			}
		}
		break;
	}
}
bool UROFFieldJournal::Has(const FString &Id) const
{
	return Current() && Known.Contains(Current()->Id + TEXT("/") + Id);
}
bool UROFFieldJournal::Acquire(const FString &Id)
{
	if (Id.IsEmpty() || !Current() || Has(Id))
		return false;
	Known.Add(Current()->Id + TEXT("/") + Id);
	return true;
}
bool UROFFieldJournal::Collect(const FString &Id, const FFieldSubject &Subject, const FString &Detail)
{
	if (!Acquire(Id))
		return false;
	Records.Add({Current()->Id, Subject.Name, Subject.Place, Subject.Person, Subject.Time, Current()->Date, Detail,
	             Subject.IsWitness(), Id});
	return true;
}
AROFFieldSubject::AROFFieldSubject()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = .05f;
	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("Focus"));
	SetRootComponent(Bounds);
	Bounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Bounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	Bounds->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Torso = CreateDefaultSubobject<USceneComponent>(TEXT("Torso"));
	Torso->SetupAttachment(Bounds);
	Head = CreateDefaultSubobject<USceneComponent>(TEXT("Head"));
	Head->SetupAttachment(Torso);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> C(TEXT("/Engine/BasicShapes/Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> M(
	    TEXT("/Game/LevelPrototyping/Materials/M_FlatCol"));
	Cube = C.Object;
	Finish = M.Object;
}
void AROFFieldSubject::AddObjectDetail(FVector Offset, FVector Size, FLinearColor Color)
{
	auto *Mesh = NewObject<UStaticMeshComponent>(this);
	Mesh->SetupAttachment(Bounds);
	Mesh->SetStaticMesh(Cube);
	Mesh->SetRelativeLocation(Offset);
	Mesh->SetRelativeScale3D(Size / 100);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetCanEverAffectNavigation(false);
	const FColor Key = Color.ToFColor(false);
	auto *&MID = Palette.FindOrAdd(Key);
	if (!MID && Finish)
	{
		MID = UMaterialInstanceDynamic::Create(Finish, this);
		TArray<FMaterialParameterInfo> Names;
		TArray<FGuid> Guids;
		MID->GetAllVectorParameterInfo(Names, Guids);
		for (auto &N : Names)
			MID->SetVectorParameterValue(N.Name, Color);
	}
	Mesh->SetMaterial(0, MID);
	Mesh->RegisterComponent();
}
void AROFFieldSubject::Present()
{
	const FLinearColor Ink(0.028f, 0.024f, 0.022f), Paper(0.88f, 0.84f, 0.7f);
	if (!Data.IsWitness())
	{
		Bounds->SetBoxExtent(FVector(13, 10, 4));
		AddObjectDetail({}, FVector(23, 16, 1.4), Data.Phone ? Ink : Paper);
		if (Data.Phone)
			AddObjectDetail(FVector(0, 0, 1), FVector(18, 13, 0.5f), FLinearColor(0.12f, 0.2f, 0.22f));
		else
			for (int i = 0; i < 5; ++i)
				AddObjectDetail(FVector(i * 2.8 - 6, 0, 0.9f), FVector(0.42f, 11 - i % 3, 0.3f), Ink);
		SetActorTickEnabled(false);
		return;
	}
	Bounds->SetBoxExtent(FVector(22, 27, Data.Seated ? 52 : 75));
	Bounds->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Torso->SetRelativeLocation(FVector(0, 0, -7));
	Head->SetRelativeLocation(FVector(0, 0, 41 * Data.BodyScale.Z));
	Phase = (GetTypeHash(Data.Id) % 1000) * 0.013f;
	auto AttachMesh = [this](USceneComponent *Parent, const FString &Path, FVector Location) {
		UStaticMesh *Asset = LoadObject<UStaticMesh>(nullptr, *Path);
		if (!Asset)
		{
			UE_LOG(LogTemp, Error, TEXT("Missing witness mesh for %s: %s"), *Data.Id, *Path);
			return;
		}
		auto *Mesh = NewObject<UStaticMeshComponent>(this);
		Mesh->SetupAttachment(Parent);
		Mesh->SetStaticMesh(Asset);
		Mesh->SetRelativeLocation(Location);
		Mesh->SetRelativeScale3D(Data.BodyScale);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetCanEverAffectNavigation(false);
		Mesh->RegisterComponent();
	};
	AttachMesh(Torso, Data.BodyMesh, FVector(0, 0, 7));
	AttachMesh(Head, Data.HeadMesh, FVector::ZeroVector);
}
void AROFFieldSubject::Tick(float Delta)
{
	Super::Tick(Delta);
	Phase += Delta;
	Torso->SetRelativeLocation(FVector(0, 0.55f * FMath::Sin(0.8f * Phase), -7 + 0.55f * FMath::Sin(1.7 * Phase)));
	float Desired = 7 * FMath::Sin(0.57f * Phase);
	if (Listener.IsValid())
	{
		auto *PC = Cast<AROFPlayerController>(Listener.Get());
		if (PC && PC->FieldPanel && PC->FieldPanel->Subject == this && PC->GetPawn())
		{
			const float Yaw = (PC->GetPawn()->GetActorLocation() - GetActorLocation()).Rotation().Yaw;
			if (!Data.Seated)
				SetActorRotation(FRotator(0, FMath::FixedTurn(GetActorRotation().Yaw, Yaw, 100 * Delta), 0));
			Desired = FMath::Clamp(FRotator::NormalizeAxis(Yaw - GetActorRotation().Yaw), -65.f, 65.f);
		}
		else
			Listener.Reset();
	}
	Head->SetRelativeRotation(FRotator(1.5 * FMath::Sin(Phase),
	                                   FMath::FInterpTo(Head->GetRelativeRotation().Yaw, Desired, Delta, 5), 0));
}
bool AROFFieldSubject::CanInteract_Implementation(APlayerController *Player) const
{
	return Player && Player->GetPawn() && GetDistanceTo(Player->GetPawn()) < 240;
}
FText AROFFieldSubject::GetInteractionPrompt_Implementation() const
{
	return FText::FromString(TEXT("E  ") + Data.Name + (Data.IsWitness() ? TEXT(" · 대화") : TEXT(" · 조사")));
}
void AROFFieldSubject::Interact_Implementation(APlayerController *Player)
{
	if (auto *PC = Cast<AROFPlayerController>(Player); PC && CanInteract_Implementation(PC))
	{
		Listener = PC;
		PC->OpenField(this);
	}
}
static const FLinearColor FieldCream(0.9f, 0.86f, 0.73f), FieldGold(0.85f, 0.65f, 0.32f);
TSharedRef<SWidget> UROFFieldPanel::RebuildWidget()
{
	const bool Dialogue = Subject && Subject->Data.IsWitness();
    const ECaseSurface Surface = Dialogue ? ECaseSurface::Subtitle : bAnalysis ? ECaseSurface::Cork :
        Subject ? ECaseSurface::Sheet : ECaseSurface::Notebook;
    const bool Receipt = Subject && (Subject->Data.Id == TEXT("o_order") || Subject->Data.Id == TEXT("o_receipt"));
    OpenTime = FPlatformTime::Seconds();
    Cue(TEXT("Page"));
    return SNew(SBox).HAlign(HAlign_Center).VAlign(Dialogue ? VAlign_Bottom : VAlign_Center)
        .Padding(FMargin(20,12,20,Dialogue ? 24 : 12))
        [SNew(SBox).WidthOverride(Dialogue ? 880 : bAnalysis ? 960 : Receipt ? 460 : 740).MaxDesiredHeight(Dialogue ? 510 : 670)
         [SNew(SCaseSurface).Surface(Surface)
          [SNew(SBox).Padding(FMargin(36,18))
           [SAssignNew(Scroll,SScrollBox) + SScrollBox::Slot()[SAssignNew(Lines,SVerticalBox)]]]]];
}
void UROFFieldPanel::ReleaseSlateResources(bool ReleaseChildren)
{
	Super::ReleaseSlateResources(ReleaseChildren);
	Lines.Reset();
    Scroll.Reset();
}
void UROFFieldPanel::Line(const FString &Text, float Size, FLinearColor Color)
{
	const bool Dialogue = Subject && Subject->Data.IsWitness();
    const bool Paper = !bAnalysis && !Dialogue;
    auto Face = Size <= 14 ? CaseType::Record : Dialogue ? CaseType::Dialogue : CaseType::Print;
    if (!Subject && !bAnalysis && Size >= 24) Face = CaseType::Pen;
    if (Subject && !Dialogue && (Subject->Data.Id == TEXT("o_note") || Subject->Data.Id == TEXT("o_beautymemo") || Subject->Data.Id == TEXT("o_entry")) && Size >= 17)
        Face = CaseType::Pen;
    if (Paper) Color = Size <= 14 ? FLinearColor(.15f,.19f,.17f) : FLinearColor(.045f,.039f,.03f);
    auto Font = CaseType::Font(Face,(bZoom ? 1.35f : 1.f)*Size);
    Font.LetterSpacing = Size <= 14 ? 32 : 0;
    Lines->AddSlot().AutoHeight().Padding(5, Size >= 23 ? 7 : 3)
        [SNew(STextBlock).Text(FText::FromString(Text)).Font(Font).ColorAndOpacity(Color)
         .LineHeightPercentage(1.16f).AutoWrapText(true)];
}
void UROFFieldPanel::Button(const FString &Text, TFunction<void()> Action)
{
	static const FButtonStyle ActionStyle = [] {
        FButtonStyle Result;
        Result.SetNormal(FSlateNoResource());
        Result.SetHovered(FSlateColorBrush(FLinearColor(.48f,.5f,.42f,.24f)));
        Result.SetPressed(FSlateColorBrush(FLinearColor(.45f,.51f,.44f,.38f)));
        return Result;
    }();
    Lines->AddSlot().AutoHeight().Padding(3, 3)[SNew(SButton).ButtonStyle(&ActionStyle)
	                                                .HAlign(HAlign_Fill).ContentPadding(FMargin(8, 3))
	                                                .ButtonColorAndOpacity(FLinearColor::White)
	                                                .OnClicked_Lambda([this,Action]() {
                                                    Cue(TEXT("Select"));
		                                                Action();
		                                                return FReply::Handled();
	                                                })[SNew(STextBlock)
	                                                       .Text(FText::FromString(Text))
	                                                       .ColorAndOpacity(bAnalysis || (Subject && Subject->Data.IsWitness()) ? FieldCream : FLinearColor(.08f,.16f,.16f))
	                                                       .Font(CaseType::Font(CaseType::Dialogue,15))
	                                                       .AutoWrapText(true)]];
}
void UROFFieldPanel::SelectQuestion(int32 Index)
{
	if (!Subject || !Subject->Data.Questions.IsValidIndex(Index))
		return;
	auto *J = GetGameInstance()->GetSubsystem<UROFFieldJournal>();
	const auto &Q = Subject->Data.Questions[Index];
	if (!Q.Requires.IsEmpty() && !J->Has(Q.Requires))
		return;
	J->Acquire(Subject->Data.Id + TEXT("/") + Q.Id);
	Reply = Q.Answer;
	Notice = J->Collect(Q.Grants, Subject->Data, Q.Answer) ? TEXT("＋ 증언을 수첩에 기록했습니다.") : TEXT("");
	Draw();
}
void UROFFieldPanel::Draw()
{
	if (!Lines)
		return;
	Lines->ClearChildren();
	auto *J = GetGameInstance()->GetSubsystem<UROFFieldJournal>();
	auto *C = J->Current();
	if (!C)
		return;
	if (!Subject || !Subject->Data.IsWitness()) Line(C->Title + TEXT("   /   ") + C->Date, 14, FieldGold);
	auto Meta = [this, C](const FFieldSubject &S) {
		Line(S.Place + TEXT("   ·   ") + S.Person + TEXT("   ·   ") + C->Date + TEXT(" ") + S.Time, 13, FieldGold);
	};
	if (bAnalysis) DrawBoard(*J);
 else if (Subject)
	{
		const auto &S = Subject->Data;
		if (S.IsWitness())
        {
            Line(S.Name, 15, FieldGold);
            Line(Reply.IsEmpty() ? S.Detail : Reply, 21, FieldCream);
        }
        else
        {
            const bool Receipt = S.Id == TEXT("o_order") || S.Id == TEXT("o_receipt");
            const bool News = S.Id == TEXT("o_news");
            const bool Ledger = S.Id == TEXT("o_entry") || S.Id == TEXT("o_roster") || S.Id == TEXT("o_shoe");
            Line(News ? TEXT("상 가 일 보") : S.Place, News ? 34 : 21, FieldCream);
            Line(News ? C->Date : S.Name, News ? 14 : 27, FieldCream);
            Line(TEXT("━━━━━━━━━━━━━━━━━━━━━━━━━━"), 12, FieldGold);
            if (Receipt) Line(TEXT("거래 일자     ") + C->Date + TEXT("     ") + S.Time,14,FieldGold);
            else if (Ledger) Line(TEXT("기록 일시     ") + C->Date + TEXT("     ") + S.Time,14,FieldGold);
            else if (S.Id == TEXT("o_repair")) Line(TEXT("접수 일시     ") + C->Date + TEXT("     ") + S.Time,14,FieldGold);
            if (Receipt || Ledger || S.Id == TEXT("o_repair")) Line(S.Place + TEXT("   ·   ") + S.Person,13,FieldGold);
            else Meta(S);
            if (News) Line(S.Name,24,FieldCream);
            Lines->AddSlot().AutoHeight().Padding(4,8)[MakeExhibitBody(S.Id,S.Detail,bZoom ? 1.35f : 1.f)];
            Button(bZoom ? TEXT("−  원래 크기") : TEXT("＋  확대해서 보기"), [this] { bZoom = !bZoom; Draw(); });
        }
        if (S.IsWitness())
		{
			for (int32 i = 0; i < S.Questions.Num(); ++i)
			{
				const auto &Q = S.Questions[i];
				if (!Q.Requires.IsEmpty() && !J->Has(Q.Requires))
				{
					Line(TEXT("미개방  ·  추가 조사가 필요합니다"), 14, FLinearColor(0.6f, 0.59f, 0.54f));
					continue;
				}
				Button((J->Has(S.Id + TEXT("/") + Q.Id) ? TEXT("확인한 질문   ") : TEXT("질문   ")) + Q.Text,
				       [this, i]() { SelectQuestion(i); });
			}
		}
		else if (J->Collect(S.Grants, S, S.Detail))
			Notice = TEXT("＋ 물적 증거를 수첩에 기록했습니다.");
		if (!Notice.IsEmpty())
			Line(Notice, 15, FieldGold);
	}
	else
	{
		Line(TEXT("탐정의 단서 수첩"), 26, FieldCream);
        Tabs();
        if (Page == 2) DrawResults(*J);
		for (bool Witness : {false, true})
		{
			if (Page != (Witness ? 1 : 0)) continue;
            Line(Witness ? TEXT("인물 증언") : TEXT("물적 증거"), 19, FieldGold);
			int32 Count = 0;
			for (const auto &Note : J->Notes())
			{
				if (Note.CaseId != C->Id || Note.Witness != Witness)
					continue;
				++Count;
				Line(Note.Name, 17, FieldCream);
				Line(Note.Place + TEXT("   ·   ") + Note.Person + TEXT("   ·   ") + Note.Date + TEXT(" ") +
				         Note.Time,
				     13, FieldGold);
				Line(Note.Detail, 15, FieldCream);
			}
			if (!Count)
				Line(TEXT("기록 없음"), 15, FieldCream);
		}
	}
	if (bAnalysis)
        DrawResults(*J);
	Button(TEXT("기록 덮기   ·   Esc"),
	       [this]() { RequestClose(); });
}
FReply UROFFieldPanel::NativeOnPreviewKeyDown(const FGeometry &G, const FKeyEvent &E)
{
	if (E.GetKey() == EKeys::Escape || (!Subject && !bAnalysis && E.GetKey() == EKeys::Tab))
	{
		RequestClose();
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(G, E);
}

void UROFFieldPanel::Tabs()
{
    auto Row = SNew(SHorizontalBox);
    Lines->AddSlot().AutoHeight().Padding(3,8)[Row];
    static const FButtonStyle TabStyle = [] {
        FButtonStyle S;
        S.SetNormal(FSlateColorBrush(FLinearColor::White));
        S.SetHovered(FSlateColorBrush(FLinearColor(.92f,.89f,.79f)));
        S.SetPressed(FSlateColorBrush(FLinearColor(.85f,.8f,.7f)));
        return S;
    }();
    const TCHAR* Titles[] = {TEXT("물적 증거"),TEXT("인물 진술"),TEXT("추론 기록")};
    for (int32 Index = 0; Index < 3; ++Index)
        Row->AddSlot().AutoWidth().Padding(2)[SNew(SButton).ButtonStyle(&TabStyle)
            .ButtonColorAndOpacity(Index == Page ? FLinearColor(.26f,.35f,.31f) : FLinearColor(.63f,.59f,.48f))
            .ContentPadding(FMargin(15,5)).OnClicked_Lambda([this, Index] {
                Page = Index; Cue(TEXT("Page")); Draw(); return FReply::Handled();
            })[SNew(STextBlock).Font(CaseType::Font(CaseType::Pen,21)).ColorAndOpacity(Index == Page ? FLinearColor::White : FLinearColor(.06f,.05f,.04f)).Text(FText::FromString(Titles[Index]))]];
}

void UROFFieldPanel::Cue(const TCHAR* Name)
{
    const FString Path = FString(TEXT("/Game/RealOrFake/CaseAudio/")) + Name + TEXT(".") + Name;
    if (auto* Sound = LoadObject<USoundWave>(nullptr,*Path))
        UGameplayStatics::PlaySound2D(this, Sound, .48f);
}

void UROFFieldPanel::RequestClose()
{
    if (bClosing) return;
    bClosing = true;
    CloseTime = FPlatformTime::Seconds();
    Cue(TEXT("Page"));
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this,[this] {
        if (auto* PC = Cast<AROFPlayerController>(GetOwningPlayer())) PC->CloseField();
    }), .12f, false);
}

void UROFFieldPanel::NativeTick(const FGeometry& G,float Dt)
{
    Super::NativeTick(G,Dt);
    const double Now = FPlatformTime::Seconds();
    const float Alpha = FMath::Clamp(bClosing ? 1.-(Now-CloseTime)/.12 : (Now-OpenTime)/.18,0.,1.);
    if (!FMath::IsNearlyEqual(GetRenderOpacity(),Alpha)) SetRenderOpacity(Alpha);
}
