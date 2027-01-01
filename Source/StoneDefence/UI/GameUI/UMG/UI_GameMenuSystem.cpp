// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_GameMenuSystem.h"
#include "UI/WatchUI.h"
#include "Kismet/GameplayStatics.h"
#include "Core/GameCore/TowersDefenceGameInstance.h"
#include "Components/Border.h"
#include "UI/AegisArt.h"

void UUI_GameMenuSystem::NativeConstruct()
{
	Super::NativeConstruct();
    CastChecked<UBorder>(GetRootWidget())->SetBrushColor(WatchUI::Ink);
    WatchUI::Button(ReturnGameButton,TEXT("继续守夜"));
    WatchUI::Button(SaveGameButton,TEXT("保存进度"));
    WatchUI::Button(SaveSettingsButton,TEXT("游戏设置"));
    WatchUI::Button(GameQuitButton,TEXT("返回大厅"));
    GameQuitButton->OnClicked.AddUniqueDynamic(this,&UUI_GameMenuSystem::GameQuit);
}

void UUI_GameMenuSystem::GameQuit()
{
    UGameplayStatics::SetGamePaused(this,false);
    if (auto* Instance = GetWorld()->GetGameInstance<UTowersDefenceGameInstance>())
        Instance->ClearSaveMark();
    UGameplayStatics::OpenLevel(this,TEXT("HallMap"));

}

void UUI_GameMenuSystem::BindSaveGame(FOnButtonClickedEvent ClickedEvent)
{
	SaveGameButton->OnClicked = ClickedEvent;
}

void UUI_GameMenuSystem::BindSaveSettings(FOnButtonClickedEvent ClickedEvent)
{
	SaveSettingsButton->OnClicked = ClickedEvent;
}

void UUI_GameMenuSystem::BindReturnGame(FOnButtonClickedEvent ClickedEvent)
{
	ReturnGameButton->OnClicked = ClickedEvent;
}
