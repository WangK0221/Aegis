// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_ToolBarSystem.h"
#include "UI/WatchUI.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

#define LOCTEXT_NAMESPACE "UUI_ToolBarSystem"

void UUI_ToolBarSystem::NativeConstruct()
{
	Super::NativeConstruct();
    using namespace WatchUI;
    auto* Canvas = CastChecked<UCanvasPanel>(GetRootWidget());
    Image(Canvas,nullptr,{0,0},{0,0},{0,0},-4,Ink);

    Image(Canvas,TEXT("UI/Game/T_Gold.png"),{0,0},{35,20},{58,58},1);
    Image(Canvas,TEXT("UI/Game/T_Ico_Death.png"),{0,0},{248,24},{48,48},1);
    Image(Canvas,TEXT("UI/Game/T_Ico_Kill.png"),{0,0},{456,24},{48,48},1);
    Image(Canvas,TEXT("UI/Game/T_Ico_Time.png"),{.5,0},{-126,23},{54,54},1);
    auto PlaceStat = [Canvas](UTextBlock* Stat, double X)
    {
        Stat->RemoveFromParent();
        Canvas->AddChildToCanvas(Stat);
        Stat->SetJustification(ETextJustify::Left);
        WatchUI::Place(Stat,{0,0},{X,22},{144,54},2);
    };
    PlaceStat(GameGlob,105);
    PlaceStat(TowersDeathNumber,306);
    PlaceStat(KillSoldier,515);
    Style(GameGlob,22,Gold);
    Style(TowersDeathNumber,19,FLinearColor::White);
    Style(KillSoldier,19,FLinearColor::White);
    Style(GameCount,32,Gold,60);
    GameCount->SetJustification(ETextJustify::Center);
    Place(GameCount,{.5,0},{0,17},{200,68});
    Style(GameLevelSurplusQuantity,18,Jade,40);
    Place(GameLevelSurplusQuantity,{1,0},{-145,17},{326,38});
    Place(GSQProgressBar,{1,0},{-145,64},{326,9});
    GSQProgressBar->SetFillColorAndOpacity(Jade);
}

void UUI_ToolBarSystem::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!GetGameState() || !GetPlayerState()) return;
    auto& Data = GetGameState()->GetGameData();
    const int32 Gold = GetPlayerState()->GetPlayerData().GameGold;
    const int32 Seconds = FMath::CeilToInt(Data.GameCount);
    const int32 Remaining = Data.GetSurplusMonsters();
    const int32 Wave = FMath::Clamp(Data.MaxStagesAreMonsters - Data.PerNumberOfMonsters.Num() + 1, 1, Data.MaxStagesAreMonsters);
    if (Seconds != LastSecond)
    {
        LastSecond = Seconds;
        GameCount->SetText(FText::FromString(GetCurrentCount(Seconds)));
    }
    if (Gold != LastGold)
    {
        LastGold = Gold;
        GameGlob->SetText(FText::AsNumber(Gold));
    }
    if (LastLost != Data.TowersDeathNumber || LastKills != Data.KillMonstersNumber)
    {
        LastLost = Data.TowersDeathNumber;
        LastKills = Data.KillMonstersNumber;
        TowersDeathNumber->SetText(FText::FromString(FString::Printf(TEXT("损毁  %d"), LastLost)));
        KillSoldier->SetText(FText::FromString(FString::Printf(TEXT("击退  %d"), LastKills)));
    }
    if (Remaining != LastRemaining || LastWave != Wave)
    {
        LastRemaining = Remaining;
        LastWave = Wave;
        GSQProgressBar->SetPercent(1.f - Data.GetPerOfRemMonsters());
        GameLevelSurplusQuantity->SetText(FText::FromString(FString::Printf(
            TEXT("第 %d / %d 波     待出击  %d"), Wave, Data.MaxStagesAreMonsters, Remaining)));
    }
}

FString UUI_ToolBarSystem::GetCurrentCount(float NewTimeCount)
{
	const int32 NewOurTime = FMath::Max(0, FMath::TruncToInt(NewTimeCount));
	const int32 NewMinrutes = NewOurTime / 60;
	const int32 NewSeconds = NewOurTime % 60;
	return FString::Printf(TEXT("%02d:%02d"), NewMinrutes, NewSeconds); //00 : 00
}

#undef LOCTEXT_NAMESPACE