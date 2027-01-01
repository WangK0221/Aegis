// Fill out your copyright notice in the Description page of Project Settings.

#include "UI_MainHall.h"
#include "UI/WatchUI.h"
#include "Kismet/KismetSystemLibrary.h"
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

    using namespace WatchUI;
    if (auto* Canvas = Cast<UCanvasPanel>(GetRootWidget()))
    {
        const FVector2D Right(1,.5);
        Image(Canvas,TEXT("UI/Hall/T_HallBg.png"),{0,0},{0,0},{0,0},-5);
        Image(Canvas,nullptr,Right,{-80,0},{510,784},-3,Ink);
        Image(Canvas,nullptr,Right,{-80,-391},{510,2},-2,Gold);
        Image(Canvas,nullptr,Right,{-80,391},{510,2},-2,Gold);
        Image(Canvas,TEXT("UI/Hall/T_Mark.png"),Right,{-279,-284},{112,112},1);
        Label(Canvas,TEXT("AEGIS"),Right,{-80,-159},{510,108},62,Gold,240);
        Label(Canvas,TEXT("石 堡 守 夜"),Right,{-80,-80},{510,48},22,Jade,180);
        Place(HallMenuSystem,Right,{-145,133},{380,340},3);
        Place(MainBord,{.5,.5},{-245,0},{1120,700},5);
        MainBord->SetBrushColor(Ink);
        MainBord->SetVisibility(ESlateVisibility::Collapsed);
        if (auto* Close = Cast<UButton>(GetWidgetFromName(TEXT("Button_106"))))
        {
            Button(Close,TEXT("×"));
            Close->OnClicked.AddUniqueDynamic(this,&UUI_MainHall::ClosePanel);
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
    MainBord->SetVisibility(ESlateVisibility::Visible);
	//绑定窗口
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
    MainBord->SetVisibility(ESlateVisibility::Visible);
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

void UUI_MainHall::ClosePanel()
{
    BoxList->ClearChildren();
    MainBord->SetVisibility(ESlateVisibility::Collapsed);
}

void UUI_MainHall::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this,GetOwningPlayer(),EQuitPreference::Quit,false);

}

void UUI_MainHall::GameStart()
{
	UGameplayStatics::OpenLevel(GetWorld(), "SelectMap");
}
#undef LOCTEXT_NAMESPACE