// Fill out your copyright notice in the Description page of Project Settings.
#include "UI_SelectLevelMain.h"
#include "UI/WatchUI.h"
#include "UI/AegisArt.h"
#include "Components/CanvasPanel.h"
#include "UI/SelectLevelUI/UMG/Button/UI_LevelButton.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UUI_SelectLevelMain::NativeConstruct()
{
	Super::NativeConstruct();
    using namespace WatchUI;
    AllLevelButton.Reset();
    InitSelectLevelButton();
    const FVector2D Center(.5,.5);
    Image(SelectMap,TEXT("UI/Select/T_SelectBg.png"),{0,0},{0,0},{0,0},-5);
    Image(SelectMap,nullptr,{0,0},{0,0},{0,0},-4,FLinearColor(.005f,.01f,.015f,.54f));
    Image(SelectMap,nullptr,Center,{0,0},{1060,560},-3,Gold);
    Image(SelectMap,nullptr,Center,{0,0},{1056,556},-2,Ink);
    Image(SelectMap,TEXT("UI/Select/T_Level_TestMap.png"),Center,{-250,0},{500,500},1);
    Label(SelectMap,TEXT("FIRST WATCH    /    01"),Center,{245,-188},{480,38},17,Jade,170);
    Label(SelectMap,TEXT("北境石堡"),Center,{245,-104},{480,98},44,Gold,100);
    Label(SelectMap,TEXT("守住防线，击退四波腐化幽影。"),Center,{245,-5},{500,45},19,FLinearColor::White);
    Label(SelectMap,TEXT("点击图标备塔，按住 Q 选址，松开放置。"),Center,{245,48},{510,45},16,Jade);
    // The four tutorial entries all load TestMap. Show the one playable route.
    for (int32 Index=0; Index<AllLevelButton.Num(); ++Index)
    {
        auto* Entry = AllLevelButton[Index];
        if (Index==0) Place(Entry,Center,{245,172},{352,86},4);
        else Entry->SetVisibility(ESlateVisibility::Collapsed);
    }
    Button(ReturnMenuButton,TEXT("返回大厅"));
    Place(ReturnMenuButton,{0,0},{52,48},{236,68},4);
    ReturnMenuButton->OnClicked.AddUniqueDynamic(this, &UUI_SelectLevelMain::ReturnMenu);
}

void UUI_SelectLevelMain::InitSelectLevelButton()
{
	if (SelectMap)
	{
		TArray<UPanelSlot*> PanelSlotArray = SelectMap->GetSlots();
		for (UPanelSlot *PanelSlotElement : PanelSlotArray)
		{
			if (UUI_LevelButton *LevelButtonArp = Cast<UUI_LevelButton>(PanelSlotElement->Content))
			{
				AllLevelButton.Add(LevelButtonArp);
			}
		}
	}
}

void UUI_SelectLevelMain::ReturnMenu()
{
	UGameplayStatics::OpenLevel(GetWorld(), "HallMap");
}
