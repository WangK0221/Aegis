// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_Inventory.h"
#include "Character/CharacterCore/Towers.h"
#include "Components/UniformGridSlot.h"
#include "UI/GameUI/UMG/Inventory/UI_InventorySlot.h"
#include "Components/UniformGridPanel.h"
#include "Data/Save/GameSaveData.h"
#include "Global/UI_Datas.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "StoneDefenceUtils.h"

void UUI_Inventory::UpdateInventorySlot(const FGuid &InventorySlotGUID, bool bInCD)
{
	for (auto &Tmp : InventorySlotArray)
	{
		if (Tmp->GUID == InventorySlotGUID)
		{
			if (bInCD)
			{
				Tmp->DrawSlotCD(Tmp->GetBuildingTower().GetTowerConstructionTimePercentage());
			}
			else
			{
				Tmp->DrawSlotCD(0.f);
			}

			Tmp->UpdateTowersBuildingInfo();
			break;
		}
	}
}

void UUI_Inventory::NativeConstruct()
{
	Super::NativeConstruct();

    SlotArrayInventory->ClearChildren();
    InventorySlotArray.Reset();
    LayoutInventroySlot(3, 1);

	GetPlayerController()->EventMouseMiddlePressed.BindUObject(this, &UUI_Inventory::SpawnTowersDollPressed);
	GetPlayerController()->EventFMouseMiddleReleased.BindUObject(this, &UUI_Inventory::SpawnTowersDollReleased);
}

FBuildingTower &UUI_Inventory::GetBuildingTower()
{
	return GetPlayerState()->GetBuildingTower(TowerICOGUID);
}

void UUI_Inventory::LayoutInventroySlot(int32 ColumNumber, int32 RowNumber)
{
	if (InventorySlotClass &&  GetPlayerState())
	{
		TArray<const FGuid*> ID = GetPlayerState()->GetBuildingTowersID();
        ID.RemoveAll([this](const FGuid* Key) { return !Key || !GetPlayerState()->GetBuildingTower(*Key).IsValid(); });
		for (int32 MyRow = 0;MyRow < RowNumber;MyRow ++)
		{
			for (int32 MyColum = 0; MyColum < ColumNumber; MyColum++)
			{
				if (!ID.IsValidIndex(MyRow * ColumNumber + MyColum)) return;
                if (UUI_InventorySlot *SlotWidget = CreateWidget<UUI_InventorySlot>(GetWorld(), InventorySlotClass))
				{
					if (UUniformGridSlot *GridSlot = SlotArrayInventory->AddChildToUniformGrid(SlotWidget))
					{
						GridSlot->SetColumn(MyColum);
						GridSlot->SetRow(MyRow);
						GridSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Fill);
						GridSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Fill);
					}
					InventorySlotArray.Add(SlotWidget);

					SlotWidget->GUID = *ID[MyRow * ColumNumber + MyColum];
					SlotWidget->UpdateUI();
				}
			}
		}
	}
}

void UUI_Inventory::SpawnTowersDollPressed()
{
	if (TowerICOGUID.IsValid() && !TowerDoll && GetBuildingTower().IsValid())
    {
        bLockGUID = true;
		if (GetBuildingTower().TowersConstructionNumber >= 1)
		{
			int32 TowersID = GetBuildingTower().TowerID;
			if (AStaticMeshActor * MeshActor = StoneDefenceUtils::SpawnTowersDoll(GetWorld(),TowersID))
			{
				for (auto* Mesh : TInlineComponentArray<UMeshComponent*>(MeshActor))
                {
                    for (int32 MaterialIndex = 0; MaterialIndex < Mesh->GetNumMaterials(); ++MaterialIndex)
                    {
                        Mesh->SetMaterial(MaterialIndex, DollMaterial);
                    }
                }
                MeshActor->SetActorHiddenInGame(true);
                TowerDoll = MeshActor;
			}		
		}
	}
}

void UUI_Inventory::SpawnTowersDollReleased()
{
	if (TowerICOGUID.IsValid() && GetBuildingTower().IsValid())
	{
		if (TowerDoll)
		{
			if (!TowerDoll->IsHidden() && GetBuildingTower().TowersConstructionNumber >= 1)
			{
				if (AActor *CharacterActor = GetPlayerController()->SpawnTowers(GetBuildingTower().TowerID,1, TowerDoll->GetActorLocation(), TowerDoll->GetActorRotation()))
				{
					//通知服务器 更新构建塔的数量
					GetPlayerState()->TowersConstructionNumber(TowerICOGUID);

					//通知客户端更新
					CallInventorySlotBreak([&](UUI_InventorySlot* InInventorySlot)
					{
						if (InInventorySlot->GUID == TowerICOGUID)
						{
							InInventorySlot->UpdateTowersBuildingInfo();
							return true;
						}

						return false;
					});
				}
			}
			
			TowerDoll->Destroy();
			TowerDoll = nullptr;
		}
	}

	bLockGUID = false;
	TowerICOGUID = FGuid();
}

void UUI_Inventory::CallInventorySlotBreak(TFunction<bool(UUI_InventorySlot*)> InventorySlotLamada)
{
	for (auto &TmpSlot : InventorySlotArray)
	{
		if (InventorySlotLamada(TmpSlot))
		{
			break;
		}
	}
}
