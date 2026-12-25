// Fill out your copyright notice in the Description page of Project Settings.

#include "UI_MainHall.h"
#include "UI/AegisArt.h"
#include "Components/Border.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "UI_HallMenuSystem.h"
#include "UI_ArchivesSystem.h"
#include "UI_TutoriaSystem.h"
#include "UI_GameSettingsSystem.h"
#include "Components/SizeBox.h"
#include "StoneDefenceUtils.h"
#include "SimplePopupUtils.h"

#define  LOCTEXT_NAMESPACE "UUI_MainHall"

void UUI_MainHall::NativeConstruct()
{
	Super::NativeConstruct();

    if (MainBord)
    {
        if (UTexture2D* Background = AegisArt::HallBackground())
        {
            FSlateBrush Brush = MainBord->Background;
            Brush.SetResourceObject(Background);
            Brush.DrawAs = ESlateBrushDrawType::Image;
            Brush.TintColor = FSlateColor(FLinearColor::White);
            MainBord->SetBrush(Brush);
            MainBord->SetBrushColor(FLinearColor::White);
        }
    }

	if (HallMenuSystem)
	{
		//GameStart
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::GameStart);
			HallMenuSystem->BindGameStart(Delegate);
		}

		//SecretTerritory
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::SecretTerritory);
			HallMenuSystem->BindSecretTerritory(Delegate);
		}

		//History
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::History);
			HallMenuSystem->BindHistory(Delegate);
		}

		//GameSettings
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::GameSettings);
			HallMenuSystem->BindGameSettings(Delegate);
		}

		//TutorialWebsite
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::TutorialWebsite);
			HallMenuSystem->BindTutorialWebsite(Delegate);
		}

		//Browser
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::Browser);
			HallMenuSystem->BindBrowser(Delegate);
		}

		//SpecialContent
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::SpecialContent);
			HallMenuSystem->BindSpecialContent(Delegate);
		}

		//QuitGame
		{
			FOnButtonClickedEvent Delegate;
			Delegate.AddDynamic(this, &UUI_MainHall::QuitGame);
			HallMenuSystem->BindQuitGame(Delegate);
		}
	}
}

void UUI_MainHall::SecretTerritory()
{

}

void UUI_MainHall::History()
{
	//°ó¶¨´°¿Ú
	if (UUI_ArchivesSystem *ArchivesSystem = StoneDefenceUtils::CreateAssistWidget<UUI_MainHall, UUI_ArchivesSystem>(this, ArchivesSystemClass, BoxList))
	{
		ArchivesSystem->BindWindows(
		[&](FSimpleDelegate Delegate)
		{
			SimplePopupUtils::CreatePopup(
				GetWorld(),
				PopupClass,
				LOCTEXT("DeleteSaveSlot","Are you sure you want to delete this archive ?"),
				ESimplePopupType::TWO,
				10.f,
				Delegate);
		});

		ArchivesSystem->InitArchivesSystem(EArchivesState::LOAD);
	}
}

void UUI_MainHall::GameSettings()
{
	StoneDefenceUtils::CreateAssistWidget<UUI_MainHall, UUI_GameSettingsSystem>(this, GameSettingsClass, BoxList);
}

void UUI_MainHall::TutorialWebsite()
{
	StoneDefenceUtils::CreateAssistWidget<UUI_MainHall, UUI_TutoriaSystem>(this, TutoriaSystemClass, BoxList);
}

void UUI_MainHall::Browser()
{

}

void UUI_MainHall::SpecialContent()
{

}

void UUI_MainHall::QuitGame()
{

}

void UUI_MainHall::GameStart()
{
	UGameplayStatics::OpenLevel(GetWorld(), "SelectMap");
}
#undef LOCTEXT_NAMESPACE