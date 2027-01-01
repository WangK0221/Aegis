// Fill out your copyright notice in the Description page of Project Settings.

#include "UI_MainScreen.h"
#include "UI/WatchUI.h"
#include "UI_ToolBarSystem.h"
#include "UI_MiniMapSystem.h"
#include "UI_MissionSystem.h"
#include "UI_GameInfoPrintSystem.h"
#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "UI/GameUI/UMG/Inventory/DragDrop/UI_ICODragDrog.h"
#include "Character/Core/RuleOfTheCharacter.h"
#include "UI/GameUI/UMG/Tip/UI_TowerTip.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Global/UI_Datas.h"
#include "Components/Image.h"
#include "UI_RucksackSystem.h"
#include "UI_PlayerSkillSystem.h"
#include "UI_GameMenuSystem.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "StoneDefenceUtils.h"
#include "SimplePopupUtils.h"
#include "UI_ArchivesSystem.h"

void UUI_MainScreen::NativeConstruct()
{
	Super::NativeConstruct();
    using namespace WatchUI;
    MissionSystem->SetVisibility(ESlateVisibility::Collapsed);
    GameInfoPrintSystem->SetVisibility(ESlateVisibility::Collapsed);
    SettingsButton->SetToolTipText(FText::FromString(TEXT("暂停与设置")));
    IconButton(SettingsButton,TEXT("UI/Game/T_SettingsBtn.png"));
    Place(SettingsButton,{1,0},{-32,23},{68,68},9);
    Place(RucksackSystem,{0,1},{42,-95},{372,138},3);
    const double SkillWidth = 90. * PlayerSkillSystem->NumSkills;
    Place(PlayerSkillSystem,{.5,1},{0,-35},{SkillWidth,110},3);
    Place(MiniMapSystem,{1,1},{-40,-44},{286,286},3);
    Place(GameMenuSystem,{.5,.5},{0,0},{380,380},15);
    GameMenuSystem->SetVisibility(ESlateVisibility::Hidden);
    NewWindows->SetVisibility(ESlateVisibility::Hidden);
    auto* Canvas = CastChecked<UCanvasPanel>(GetRootWidget());
    Image(Canvas,nullptr,{0,1},{30,-24},{396,252},-2,Ink);
    Image(Canvas,nullptr,{0,1},{30,-274},{396,2},-1,Gold);
    Label(Canvas,TEXT("城 防 工 事"),{0,1},{30,-222},{396,42},19,Gold,100);
    BuildHint = Label(Canvas,TEXT("点击备塔 · 按住 Q 选址 · 松开建造"),{0,1},{30,-31},{396,40},16,Jade);
    if (SkillWidth > 0) Image(Canvas,nullptr,{.5,1},{0,-28},{SkillWidth+24,122},-2,Ink);
    Image(Canvas,TEXT("UI/Game/T_MiniMapFrame.png"),{1,1},{-25,-29},{316,316},4);
    Place(NewWindows,{.5,.5},{0,0},{1160,710},19);
    if (auto* Close = Cast<UButton>(GetWidgetFromName(TEXT("Button_106"))))
    {
        Button(Close,TEXT("×"));
        Close->OnClicked.AddUniqueDynamic(this,&UUI_MainScreen::CloseWindow);
    }


	SettingsButton->OnClicked.AddUniqueDynamic(this, &UUI_MainScreen::Settings);

	{
		FOnButtonClickedEvent Delegate;
		Delegate.AddDynamic(this, &UUI_MainScreen::SaveGame);
		GameMenuSystem->BindSaveGame(Delegate);
	}
	{
		FOnButtonClickedEvent Delegate;
		Delegate.AddDynamic(this, &UUI_MainScreen::SaveSettings);
		GameMenuSystem->BindSaveSettings(Delegate);
	}
	{
		FOnButtonClickedEvent Delegate;
		Delegate.AddDynamic(this, &UUI_MainScreen::ReturnGame);
		GameMenuSystem->BindReturnGame(Delegate);
	}
}

void UUI_MainScreen::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
    int32 Hint = 0;
    if (TowerDoll) Hint = TowerDoll->IsHidden() ? 1 : 2;
    else if (TowerICOGUID.IsValid())
    {
        const auto& Tower = GetPlayerState()->GetBuildingTower(TowerICOGUID);
        if (Tower.TowersConstructionNumber > 0) Hint = 3;
        else if (Tower.TowersPerpareBuildingNumber > 0) Hint = 4;
        else if (Tower.NeedGold > GetPlayerState()->GetPlayerData().GameGold) Hint = 5;
    }
    if (BuildHint && LastHint != Hint)
    {
        static const TCHAR* Tips[] = {TEXT("点击备塔 · 按住 Q 选址 · 松开建造"),
            TEXT("移至城墙空位，松开 Q 取消"), TEXT("松开 Q 在此处建造"),
            TEXT("已就绪 · 按住 Q 移至城墙"), TEXT("备塔中 · 等待倒计时结束"), TEXT("金币不足 · 击退敌人可获金币")};
        BuildHint->SetText(FText::FromString(Tips[Hint]));
        LastHint = Hint;
    }
    const auto& Match = GetGameState()->GetGameData();
    if (Match.bGameOver || Match.bCurrentLevelMissionSuccess)
    {
        if (!bResultShown)
        {
            bResultShown = true;
            const bool bWin = Match.bCurrentLevelMissionSuccess;
            UGameplayStatics::SetGamePaused(this,true);
            auto* Canvas = CastChecked<UCanvasPanel>(GetRootWidget());
            auto* Shade = WatchUI::Image(Canvas,nullptr,{0,0},{0,0},{0,0},30,FLinearColor(0,.007f,.013f,.82f));
            Shade->SetVisibility(ESlateVisibility::Visible);
            WatchUI::Image(Canvas,bWin ? TEXT("UI/Game/T_Victory.png") : TEXT("UI/Game/T_Defeat.png"),
                {.5,.5},{0,-165},{580,230},31);
            auto* Result = WatchUI::Label(Canvas,bWin ? TEXT("守夜成功") : TEXT("防线失守"),
                {.5,.5},{0,18},{660,95},43,WatchUI::Gold,110);
            CastChecked<UCanvasPanelSlot>(Result->Slot)->SetZOrder(32);
            const FString Summary = FString::Printf(TEXT("击退  %d     ·     损毁  %d     ·     剩余金币  %d"),
                Match.KillMonstersNumber, Match.TowersDeathNumber, GetPlayerState()->GetPlayerData().GameGold);
            auto* Stats = WatchUI::Label(Canvas,*Summary,{.5,.5},{0,84},{780,44},18,WatchUI::Jade);
            CastChecked<UCanvasPanelSlot>(Stats->Slot)->SetZOrder(32);
            auto* Back = NewObject<UButton>(Canvas);
            Canvas->AddChildToCanvas(Back);
            WatchUI::Button(Back,TEXT("返回大厅"));
            WatchUI::Place(Back,{.5,.5},{0,182},{345,84},33);
            Back->OnClicked.AddUniqueDynamic(GameMenuSystem,&UUI_GameMenuSystem::GameQuit);
        }
        return;
    }

	//显示角色信息
	if (ARuleOfTheCharacter *InCharacter = Cast<ARuleOfTheCharacter>(GetPlayerController()->GetHitResult().GetActor()))
	{
		if (const FCharacterData *CharacterData = GetGameState()->GetCharacterData(InCharacter->GUID))
		{
			if (CharacterData->IsValid())
			{
				CharacterTip->InitTip(*CharacterData);
				CharacterTip->SetVisibility(ESlateVisibility::HitTestInvisible);
				if (UCanvasPanelSlot* NewPanelSlot = Cast<UCanvasPanelSlot>(CharacterTip->Slot))
				{
					FVector2D ScrrenLocation = FVector2D::ZeroVector;
					UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(GetPlayerController(), GetPlayerController()->GetHitResult().Location, ScrrenLocation, false);
					NewPanelSlot->SetPosition(ScrrenLocation);
				}
				else
				{
					CharacterTip->SetVisibility(ESlateVisibility::Hidden);
				}
			}
			else
			{
				CharacterTip->SetVisibility(ESlateVisibility::Hidden);
			}
		}	
	}
	else
	{
		CharacterTip->SetVisibility(ESlateVisibility::Hidden);
	}

	//显示集火对象
	if (IsValid(ClickedTargetMonster) &&  ClickedTargetMonster->IsActive())
	{
		if (UCanvasPanelSlot* NewPanelSlot = Cast<UCanvasPanelSlot>(FireConcentrationPoint->Slot))
		{
			FVector2D ScrrenLocation = FVector2D::ZeroVector;
			UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(GetPlayerController(), ClickedTargetMonster->GetActorLocation(), ScrrenLocation, false);
			NewPanelSlot->SetPosition(ScrrenLocation);
			FireConcentrationPoint->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
	}
	else
	{
		ClickedTargetMonster = nullptr;
		FireConcentrationPoint->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UUI_MainScreen::UpdateInventorySlot(const FGuid &InventorySlotGUID, bool bInCD)
{
	if (RucksackSystem)
	{
		RucksackSystem->UpdateInventorySlot(InventorySlotGUID, bInCD);
	}
}

void UUI_MainScreen::UpdatePlayerSkillSlot(const FGuid &PlayerSKillSlotGUID, bool bInCD)
{
	if (PlayerSkillSystem)
	{
		PlayerSkillSystem->UpdatePlayerSkillSlot(PlayerSKillSlotGUID, bInCD);
	}
}

void UUI_MainScreen::CloseWindow()
{
    BoxList->ClearChildren();
    NewWindows->SetVisibility(ESlateVisibility::Hidden);
    GameMenuSystem->SetVisibility(ESlateVisibility::Visible);
}

void UUI_MainScreen::Settings()
{
    const bool bOpen = !GameMenuSystem->IsVisible() && !NewWindows->IsVisible();
    UGameplayStatics::SetGamePaused(this,bOpen);
    BoxList->ClearChildren();
    NewWindows->SetVisibility(ESlateVisibility::Hidden);
    GameMenuSystem->SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
    RucksackSystem->SetIsEnabled(!bOpen);
    PlayerSkillSystem->SetIsEnabled(!bOpen);
}

void UUI_MainScreen::SaveGame()
{
    GameMenuSystem->SetVisibility(ESlateVisibility::Hidden);
    NewWindows->SetVisibility(ESlateVisibility::Visible);
	if(UUI_ArchivesSystem *ArchivesSystem = StoneDefenceUtils::CreateAssistWidget<UUI_MainScreen, UUI_ArchivesSystem>(this, ArchivesSystemClass, BoxList))
	{
		ArchivesSystem->BindWindows(
		[&](FSimpleDelegate InDelegate)
		{
			SimplePopupUtils::CreatePopup(
				GetWorld(),
				PopupClass,
				NSLOCTEXT("UUI_MainScreen","DeleteSaveSlot", "Are you sure you want to delete this archive ?"),
				ESimplePopupType::TWO,
				10.f,
				InDelegate);
		});
	}
}

void UUI_MainScreen::SaveSettings()
{
    GameMenuSystem->SetVisibility(ESlateVisibility::Hidden);
    NewWindows->SetVisibility(ESlateVisibility::Visible);
	StoneDefenceUtils::CreateAssistWidget<UUI_MainScreen, UUI_GameSettingsSystem>(this, GameSettingsClass, BoxList);
}

void UUI_MainScreen::ReturnGame()
{
	Settings();
}
