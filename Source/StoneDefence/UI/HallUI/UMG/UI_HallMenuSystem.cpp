// Fill out your copyright notice in the Description page of Project Settings.
#include "UI_HallMenuSystem.h"
#include "UI/WatchUI.h"
#include "Components/Border.h"
#include "UI/AegisArt.h"

void UUI_HallMenuSystem::NativeConstruct()
{
	Super::NativeConstruct();
    if (auto* Background = Cast<UBorder>(GetRootWidget()))
        Background->SetBrushColor(FLinearColor::Transparent);
    WatchUI::Button(GameStartButton,TEXT("开始守夜"));
    WatchUI::Button(HistoryButton,TEXT("读取存档"));
    WatchUI::Button(GameSettingsButton,TEXT("游戏设置"));
    WatchUI::Button(QuitGameButton,TEXT("退出游戏"));
    for (auto* Unused : {SecretTerritoryButton, TutorialWebsiteButton, BrowserButton, SpecialContentButton})
        Unused->SetVisibility(ESlateVisibility::Collapsed);
}

void UUI_HallMenuSystem::BindGameStart(FOnButtonClickedEvent ClickedEvent)
{
	GameStartButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindSecretTerritory(FOnButtonClickedEvent ClickedEvent)
{
	SecretTerritoryButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindHistory(FOnButtonClickedEvent ClickedEvent)
{
	HistoryButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindGameSettings(FOnButtonClickedEvent ClickedEvent)
{
	GameSettingsButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindTutorialWebsite(FOnButtonClickedEvent ClickedEvent)
{
	TutorialWebsiteButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindBrowser(FOnButtonClickedEvent ClickedEvent)
{
	BrowserButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindSpecialContent(FOnButtonClickedEvent ClickedEvent)
{
	SpecialContentButton->OnClicked = ClickedEvent;
}

void UUI_HallMenuSystem::BindQuitGame(FOnButtonClickedEvent ClickedEvent)
{
	QuitGameButton->OnClicked = ClickedEvent;
}
