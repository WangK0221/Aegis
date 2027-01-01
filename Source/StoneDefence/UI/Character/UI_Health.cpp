// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_Health.h"
#include "UI/WatchUI.h"
#include "UI/AegisArt.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/WrapBox.h"
#include "UI/GameUI/UMG/Skill/UI_CharacterSkillSlot.h"

void UUI_Health::NativeConstruct()
{
	Super::NativeConstruct();
    SetRenderScale({.72f,.82f});
    SetRenderTranslation({0,51});
    WatchUI::Style(Title,18,WatchUI::Gold);
    FProgressBarStyle Bar = Health->GetWidgetStyle();
    Bar.FillImage.SetResourceObject(AegisArt::Load(TEXT("UI/Game/T_HealthFill.png")));
    Bar.FillImage.DrawAs = ESlateBrushDrawType::Image;
    Health->SetWidgetStyle(Bar);
    Health->SetFillColorAndOpacity(FLinearColor::White);
}

void UUI_Health::SetTitle(const FString &Msg)
{
	FString Display = Msg;
    Display.ReplaceInline(TEXT("Alice"),TEXT("守誓晶碑"));
    Display.ReplaceInline(TEXT("Cannon"),TEXT("城防火炮"));
    Display.ReplaceInline(TEXT("Canno"),TEXT("城防火炮"));
    Display.ReplaceInline(TEXT("Ball"),TEXT("双生法球"));
    if (Msg.Contains(TEXT("Monster")))
    {
        Display = TEXT("腐化幽影");
        FProgressBarStyle Bar = Health->GetWidgetStyle();
        Bar.FillImage.SetResourceObject(AegisArt::Load(TEXT("UI/Game/T_HealthFill_Enemy.png")));
        Health->SetWidgetStyle(Bar);
    }
    Title->SetText(FText::FromString(Display));
}

void UUI_Health::SetHealth(float HealthValue)
{
	Health->SetPercent(HealthValue);
}

void UUI_Health::AddSkillSlot(FGuid SkillID)
{
	if (CharacterSkillSlotClass)
	{
		if (UUI_CharacterSkillSlot *SkillSlot = CreateWidget<UUI_CharacterSkillSlot>(GetWorld(), CharacterSkillSlotClass))
		{
			SkillSlot->GUID = SkillID;
			const FSkillData* Skill = SkillSlot->GetSkillData();
			if (Skill && Skill->IsValid())
			{
				UTexture2D *ICONTexture = AegisArt::SkillIcon(*Skill);
				SkillSlot->SetTexture(ICONTexture);
				SkillList->AddChild(SkillSlot);
			}
		}
	}
}

bool UUI_Health::RemoveSkillSlot(FGuid SkillID)
{
	UUI_CharacterSkillSlot *RemoveSkillSlot = nullptr;
	for (UPanelSlot *PanelSlot : SkillList->GetSlots())
	{
		if (UUI_CharacterSkillSlot *SkillSlot = Cast<UUI_CharacterSkillSlot>(PanelSlot->Content))
		{
			if (SkillSlot->GUID == SkillID)
			{
				RemoveSkillSlot = SkillSlot;
				break;
			}
		}
	}

	return SkillList->RemoveChild(RemoveSkillSlot);
}
