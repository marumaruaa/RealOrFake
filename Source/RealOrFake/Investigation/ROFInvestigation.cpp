#include "ROFInvestigation.h"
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
	             Subject.IsWitness()});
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
	return SNew(SBox)
	    .HAlign(HAlign_Center)
	    .VAlign(VAlign_Center)[SNew(SBox).WidthOverride(680).MaxDesiredHeight(
	        540)[SNew(SBorder)
	                 .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
	                 .BorderBackgroundColor(FLinearColor(0.025f, 0.035f, 0.039f, 0.98f))
	                 .Padding(24)[SNew(SScrollBox) + SScrollBox::Slot()[SAssignNew(Lines, SVerticalBox)]]]];
}
void UROFFieldPanel::ReleaseSlateResources(bool ReleaseChildren)
{
	Super::ReleaseSlateResources(ReleaseChildren);
	Lines.Reset();
}
void UROFFieldPanel::Line(const FString &Text, float Size, FLinearColor Color)
{
	Lines->AddSlot().AutoHeight().Padding(4, 4)[SNew(STextBlock)
	                                                .Text(FText::FromString(Text))
	                                                .Font(FCoreStyle::GetDefaultFontStyle("Regular", Size))
	                                                .ColorAndOpacity(Color)
	                                                .AutoWrapText(true)];
}
void UROFFieldPanel::Button(const FString &Text, TFunction<void()> Action)
{
	Lines->AddSlot().AutoHeight().Padding(3, 3)[SNew(SButton)
	                                                .ContentPadding(FMargin(9, 5))
	                                                .ButtonColorAndOpacity(FLinearColor(0.14f, 0.19f, 0.19f))
	                                                .OnClicked_Lambda([Action]() {
		                                                Action();
		                                                return FReply::Handled();
	                                                })[SNew(STextBlock)
	                                                       .Text(FText::FromString(Text))
	                                                       .ColorAndOpacity(FieldCream)
	                                                       .Font(FCoreStyle::GetDefaultFontStyle("Regular", 15))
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
	Line(C->Title + TEXT("   /   ") + C->Date, 14, FieldGold);
	auto Meta = [this, C](const FFieldSubject &S) {
		Line(S.Place + TEXT("   ·   ") + S.Person + TEXT("   ·   ") + C->Date + TEXT(" ") + S.Time, 13, FieldGold);
	};
	if (Subject)
	{
		const auto &S = Subject->Data;
		Line(S.IsWitness()        ? TEXT("면담 기록")
		     : S.Grants.IsEmpty() ? TEXT("일반 조사물")
		                          : TEXT("물적 증거"),
		     14, FieldGold);
		Line(S.Name, 26, FieldCream);
		Meta(S);
		Line(Reply.IsEmpty() ? S.Detail : Reply, 18, FieldCream);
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
		for (bool Witness : {false, true})
		{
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
	Button(TEXT("기록 덮기   ·   Esc"),
	       [this]() { CastChecked<AROFPlayerController>(GetOwningPlayer())->CloseField(); });
}
FReply UROFFieldPanel::NativeOnPreviewKeyDown(const FGeometry &G, const FKeyEvent &E)
{
	if (E.GetKey() == EKeys::Escape || (!Subject && E.GetKey() == EKeys::Tab))
	{
		CastChecked<AROFPlayerController>(GetOwningPlayer())->CloseField();
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(G, E);
}
