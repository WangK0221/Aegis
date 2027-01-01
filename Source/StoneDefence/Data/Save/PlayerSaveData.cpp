// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/Save/PlayerSaveData.h"
#include "Core/GameCore/TowersDefenceGameState.h"
#include "Data/CharacterData.h"
#include "Core/GameCore/TowersDefencePlayerState.h"
#include "Core/GameCore/TowersDefencePlayerController.h"
#include "StoneDefenceUtils.h"

void UPlayerSaveData::InitSaveGame(UWorld *InWorld)
{
	if(ATowersDefenceGameState *InGameState = InWorld->GetGameState<ATowersDefenceGameState>())
	{
		const TArray<FCharacterData*> &Datas = InGameState->GetTowerDataFormTable();

		// 可建造的防御塔
		for (int32 i = 0; i < 21; i++)
		{
			FBuildingTower BuildingTower;
			if (Datas.IsValidIndex(i))
			{
				BuildingTower.TowerID = Datas[i]->ID;
				BuildingTower.NeedGold = Datas[i]->Glod;
                // A new watch can immediately afford any one of the three towers.
                PlayerData.GameGold = FMath::Max(PlayerData.GameGold,BuildingTower.NeedGold);
				// Keep the first deployment within the opening wave (legacy rows use up to 100 s).
                BuildingTower.MaxConstructionTowersCD = FMath::Clamp(Datas[i]->CD * .08f, 3.f, 8.f);
				BuildingTower.ICO = Datas[i]->Icon.LoadSynchronous();
			}

			BuildingTowers.Add(FGuid::NewGuid(), BuildingTower);
		}

		//技能赋值 发生在服务器
		for (int32 i = 0; i < 10; i++)
		{
			FGuid ID = FGuid::NewGuid();
			if (PlayerData.SkillIDs.IsValidIndex(i))
			{
				AddPlayerSkill(InWorld,&ID,PlayerData.SkillIDs[i]);
			}
			else
			{
				PlayerSkillDatas.Add(ID, FPlayerSkillData());
			}
		}
	}	
}

void UPlayerSaveData::AddPlayerSkill(UWorld *InWorld, const FGuid *Guid, int32 SkillID)
{
	if (ATowersDefencePlayerState *InPlayerState = InWorld->GetFirstPlayerController()->GetPlayerState<ATowersDefencePlayerState>())
	{
		if (const FPlayerSkillData *FSkill = InPlayerState->GetPlayerSkillDataFormTable(SkillID))
		{	
			if (PlayerSkillDatas.Contains(*Guid))
			{
				PlayerSkillDatas[*Guid] = *FSkill;
			}
			else
			{
				PlayerSkillDatas.Add(*Guid, *FSkill);
			}

			//通知客户端更新添加的UI
			StoneDefenceUtils::CallUpdateAllClient(InWorld, [&](ATowersDefencePlayerController *MyPlayerController)
			{
				MyPlayerController->UpdatePlayerSkill_Client(*Guid, false);
			});
		}
	}
}
