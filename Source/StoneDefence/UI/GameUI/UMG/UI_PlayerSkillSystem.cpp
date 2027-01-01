// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_PlayerSkillSystem.h"
#include "Global/UI_Datas.h"
#include "Data/PlayerSkillData.h"
#include "Components/HorizontalBox.h"
#include "Skill/UI_SkillSlot.h"
#include "Components/HorizontalBoxSlot.h"

void UUI_PlayerSkillSystem::NativeConstruct()
{
	Super::NativeConstruct();

	//auto KeyMapping = GetDefault<UInputSettings>()->ActionMappings.FindByPredicate(
	//	[&](FInputActionKeyMapping &EntryUI)
	//	{
	//		return EntryUI.ActionName == "FreezeSkill";
	//	}
	//);

	/*auto KeyMapping = GetDefault<UInputSettings>()->GetActionMappings().FindByPredicate(
		[&](FInputActionKeyMapping &EntryUI)
		{
			return EntryUI.ActionName == "FreezeSkill";
		}
	);*/

	PlayerSkillNumber = 0;
    LayoutPlayerSkillSlot();
}

void UUI_PlayerSkillSystem::LayoutPlayerSkillSlot()
{
	if (SkillSlotClass)
	{
		const TArray<const FGuid *> PlayerSkillGUIDs = GetPlayerState()->GetSkillDatasID();
		for (int32 i = 0; i < PlayerSkillGUIDs.Num(); i++)
		{
			const auto* Data = GetPlayerState()->GetPlayerSkillData(*PlayerSkillGUIDs[i]);
            if (!Data || !Data->IsValid()) continue;
            if (UUI_SkillSlot *SkillSlot = CreateWidget<UUI_SkillSlot>(GetWorld(), SkillSlotClass))
			{
				SkillSlot->GUID = *PlayerSkillGUIDs[i];
				if (UHorizontalBoxSlot* PanelSlot = SkillList->AddChildToHorizontalBox(SkillSlot))
				{
					PanelSlot->SetPadding(4.0f);
					PanelSlot->SetSize(ESlateSizeRule::Fill);
					PanelSlot->SetHorizontalAlignment(HAlign_Fill);
					PanelSlot->SetVerticalAlignment(VAlign_Fill);
				}

				++NumSkills;
                SkillSlot->UpdateUI();
			}
		}
	}
}

void UUI_PlayerSkillSystem::UpdatePlayerSkillSlot(const FGuid &PlayerSKillSlotGUID, bool bInCD)
{
	for (UPanelSlot *PanelSlot : SkillList->GetSlots())
	{
		if (UUI_SkillSlot *SkillSlot = Cast<UUI_SkillSlot>(PanelSlot->Content))
		{
			if (SkillSlot->GUID == PlayerSKillSlotGUID)
			{
				if (bInCD)
				{
					SkillSlot->DrawSlotCD(SkillSlot->GetPlayerSkillData()->GetCDPercent());
				}
				else
				{
					SkillSlot->DrawSlotCD(0.f);
				}

				SkillSlot->UpdateSloInfo(SkillSlot->GetPlayerSkillData()->SkillNumber, SkillSlot->GetPlayerSkillData()->CDTime);

				break;
			}
		}
	}
}
