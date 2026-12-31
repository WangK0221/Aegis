// Fill out your copyright notice in the Description page of Project Settings.


#include "TowersDefencePlayerState.h"
#include "StoneDefenceMacro.h"
#include "Kismet/GameplayStatics.h"
#include "Data/PlayerData.h"
#include "UObject/ConstructorHelpers.h"
#include "StoneDefenceUtils.h"
#include "TowersDefencePlayerController.h"
#include "TowersDefenceGameInstance.h"
#include "Data/CharacterData.h"

ATowersDefencePlayerState::ATowersDefencePlayerState()
{
	static ConstructorHelpers::FObjectFinder<UDataTable> MyTable_PlayerSkill(TEXT("/Game/GameData/PlayerSkillData"));
	PlayerSkillDataTable = MyTable_PlayerSkill.Object;


}

void ATowersDefencePlayerState::BeginPlay()
{
	Super::BeginPlay();
}

bool ATowersDefencePlayerState::SaveGameData(int32 SaveNumber)
{
	if (SaveData)
	{
		return UGameplayStatics::SaveGameToSlot(SaveData, FString::Printf(TEXT("PlayerData_%i"), SaveNumber), 0);
	}

	return false;
}

bool ATowersDefencePlayerState::ReadGameData(int32 SaveNumber)
{
	SaveData = Cast<UPlayerSaveData>(UGameplayStatics::LoadGameFromSlot(FString::Printf(TEXT("PlayerData_%i"), SaveNumber), 0));

	return SaveData != nullptr;
}

const TArray<FPlayerSkillData*> & ATowersDefencePlayerState::GetPlayerSkillDataFormTable()
{
	if (!CachePlayerSkilDatas.Num())
	{
		PlayerSkillDataTable->GetAllRows(TEXT("Player Skill Data"), CachePlayerSkilDatas);
	}

	return CachePlayerSkilDatas;
}

const FPlayerSkillData * ATowersDefencePlayerState::GetPlayerSkillDataFormTable(const int32 &PlayerSkillID)
{
	const TArray<FPlayerSkillData*> &InSkillDatas = GetPlayerSkillDataFormTable();
	for (auto &Tmp : InSkillDatas)
	{
		if (Tmp->ID == PlayerSkillID)
		{
			return Tmp;
		}
	}

	return NULL;
}

FPlayerSkillData * ATowersDefencePlayerState::GetPlayerSkillData(const FGuid &PlayerSkillGUID)
{
	if (GetSaveData()->PlayerSkillDatas.Contains(PlayerSkillGUID))
	{
		return &GetSaveData()->PlayerSkillDatas[PlayerSkillGUID];
	}

	return nullptr;
}

bool ATowersDefencePlayerState::IsVerificationSkill(const FGuid &SlotID)
{
	if (FPlayerSkillData *InData = GetPlayerSkillData(SlotID))
	{
		if (InData->IsValid() && InData->SkillNumber > 0 && InData->GetCDPercent() <= 0.f)
		{
			return true;
		}
	}

	return false;
}

void ATowersDefencePlayerState::UsePlayerSkill(const FGuid &SlotID)
{
	if (FPlayerSkillData *InData = GetPlayerSkillData(SlotID))
	{
		if (InData->IsValid())
		{
			InData->SkillNumber--;
			InData->ResetCD();
			//通知客户端更新添加的UI
			StoneDefenceUtils::CallUpdateAllClient(GetWorld(), [&](ATowersDefencePlayerController *MyPlayerController)
			{
				MyPlayerController->SpawnPlayerSkill_Client(InData->ID);
			});
		}
	}
}

void ATowersDefencePlayerState::AddPlayerSkill(const FGuid *Guid, int32 SkillID)
{
	GetSaveData()->AddPlayerSkill(GetWorld(), Guid, SkillID);
}

FBuildingTower & ATowersDefencePlayerState::GetBuildingTower(const FGuid &ID)
{
	if (GetSaveData()->BuildingTowers.Contains(ID))
	{
		return GetSaveData()->BuildingTowers[ID];
	}

	SD_print(Error, "The current [%s] is invalid", *ID.ToString());
	return BuildingTowerNULL;
}

FPlayerData & ATowersDefencePlayerState::GetPlayerData()
{
	return GetSaveData()->PlayerData;
}

const FBuildingTower & ATowersDefencePlayerState::AddBuildingTower(const FGuid &ID, const FBuildingTower &Data)
{
	return GetSaveData()->BuildingTowers.Add(ID, Data);
}

const TArray<const FGuid*> ATowersDefencePlayerState::GetBuildingTowersID()
{
	TArray<const FGuid*> TowersID;
	for (const auto &Tmp : GetSaveData()->BuildingTowers)
	{
		TowersID.Add(&Tmp.Key);
	}

	return TowersID;
}

void ATowersDefencePlayerState::RequestInventorySlotSwap(const FGuid &A, const FGuid &B)
{
	FBuildingTower &ASlot = GetBuildingTower(A);
	FBuildingTower &BSlot = GetBuildingTower(B);

	if (ASlot.IsValid()) //交换
	{
		FBuildingTower TmpSlot = ASlot;
		ASlot = BSlot;
		BSlot = TmpSlot;
	}
	else //移动
	{
		ASlot = BSlot;
		BSlot.Init();
	}
}

FBuildingTower & ATowersDefencePlayerState::GetBuildingTowerNULL()
{
	return BuildingTowerNULL;
}

UPlayerSaveData * ATowersDefencePlayerState::GetSaveData()
{
	if (!SaveData)
	{
		if (UTowersDefenceGameInstance *InGameInstance = GetWorld()->GetGameInstance<UTowersDefenceGameInstance>())
		{
			SaveData = StoneDefenceUtils::GetSave<UPlayerSaveData>(
				GetWorld(),
				TEXT("PlayerData_%i"),
				InGameInstance->GetCurrentSaveSlotNumber(),
				InGameInstance->GetGameType());
		}
	}

	return SaveData;
}

FPlayerSkillData * ATowersDefencePlayerState::GetSkillDatas(const FGuid &SkillGuid)
{
	if (GetSaveData()->PlayerSkillDatas.Contains(SkillGuid))
	{
		return &GetSaveData()->PlayerSkillDatas[SkillGuid];
	}

	SD_print(Error, "The current [%s] is invalid", *SkillGuid.ToString());
	return nullptr;
}

const TArray<const FGuid*> ATowersDefencePlayerState::GetSkillDatasID()
{
	TArray<const FGuid*> SkillIDs;
	for (const auto &Tmp : GetSaveData()->PlayerSkillDatas)
	{
		SkillIDs.Add(&Tmp.Key);
	}

	return SkillIDs;
}

void ATowersDefencePlayerState::TowersPerpareBuildingNumber(const FGuid &InventoryGUID)
{
	FBuildingTower &BT = GetBuildingTower(InventoryGUID);
	if (BT.IsValid()) //服务器验证 防止作弊
	{
		if (BT.NeedGold <= GetPlayerData().GameGold)
		{
			BT.TowersPerpareBuildingNumber++;
			GetPlayerData().GameGold -= BT.NeedGold;

			if (BT.CurrentConstrictionTowersCD <= 0)
			{
				BT.ResetCD();
			}
		}
	}
}

void ATowersDefencePlayerState::SetTowersDragICOState(const FGuid &InventoryGUID,bool bDragICO)
{
	FBuildingTower &BT = GetBuildingTower(InventoryGUID);
	BT.bDragICO = bDragICO;
}

void ATowersDefencePlayerState::TowersConstructionNumber(const FGuid &InventoryGUID, int32 InValue /*= INDEX_NONE*/)
{
	FBuildingTower &BT = GetBuildingTower(InventoryGUID);
	if (BT.IsValid()) //服务器验证 防止作弊
	{
		BT.TowersConstructionNumber += InValue;
	}
}
