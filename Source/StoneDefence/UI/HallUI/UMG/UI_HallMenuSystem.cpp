// Fill out your copyright notice in the Description page of Project Settings.
#include "UI_HallMenuSystem.h"
#include "UI/AegisArt.h"

void UUI_HallMenuSystem::NativeConstruct()
{
	Super::NativeConstruct();
	AegisArt::StyleButton(GameStartButton);
	AegisArt::StyleButton(SecretTerritoryButton);
	AegisArt::StyleButton(HistoryButton);
	AegisArt::StyleButton(GameSettingsButton);
	AegisArt::StyleButton(TutorialWebsiteButton);
	AegisArt::StyleButton(BrowserButton);
	AegisArt::StyleButton(SpecialContentButton);
	AegisArt::StyleButton(QuitGameButton);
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
