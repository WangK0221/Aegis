// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_SkillSlot.h"
#include "UI/WatchUI.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Global/UI_Datas.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/PlayerInput.h"
#include "Data/PlayerSkillData.h"

void UUI_SkillSlot::NativeConstruct()
{
	Super::NativeConstruct();
    WatchUI::Style(Number,14,WatchUI::Gold);
    CastChecked<UBorder>(GetRootWidget())->SetBrushColor(FLinearColor::Transparent);

	if (PlayerSkillNumber == 9)
	{
		PlayerSkillNumber = 0;
		Number->SetText(FText::FromString(FString::FromInt(PlayerSkillNumber)));
	}
	else
	{
		Number->SetText(FText::FromString(FString::FromInt(++PlayerSkillNumber)));
	}

	KeyNumber = PlayerSkillNumber;
	//映射按键
	FString PlayerSkillName = FString::Printf(TEXT("PlayerSkill_%i"), PlayerSkillNumber);
	GetPlayerController()->InputComponent->BindAction(*PlayerSkillName, IE_Pressed, this, &UUI_SkillSlot::OnClickedWidget);
}

void UUI_SkillSlot::OnClickedWidget()
{
	if (GetPlayerState()->IsVerificationSkill(GUID))
	{
		GetPlayerState()->UsePlayerSkill(GUID);
	}
}

FPlayerSkillData * UUI_SkillSlot::GetPlayerSkillData()
{
	return GetPlayerState()->GetPlayerSkillData(GUID);
}

void UUI_SkillSlot::UpdateUI()
{
	const auto* Skill = GetPlayerSkillData();
    if (!Skill || !Skill->IsValid()) { ClearSlot(); return; }
    UpdateSlotUI(Skill->ID == 0 ? AegisArt::Load(TEXT("Skills/Player/T_Skill_Aegis.png")) : Skill->Icon.LoadSynchronous(), Skill->SkillNumber);
    UpdateSloInfo(Skill->SkillNumber,Skill->CDTime);
}
