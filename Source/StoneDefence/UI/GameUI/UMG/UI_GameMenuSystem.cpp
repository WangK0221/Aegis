// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_GameMenuSystem.h"
#include "UI/AegisArt.h"

void UUI_GameMenuSystem::NativeConstruct()
{
	Super::NativeConstruct();
	AegisArt::StyleButton(ReturnGameButton);
	AegisArt::StyleButton(SaveGameButton);
	AegisArt::StyleButton(SaveSettingsButton);
	AegisArt::StyleButton(GameQuitButton);

	GameQuitButton		->OnClicked.AddDynamic(this, &UUI_GameMenuSystem::GameQuit);
}

void UUI_GameMenuSystem::GameQuit()
{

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
