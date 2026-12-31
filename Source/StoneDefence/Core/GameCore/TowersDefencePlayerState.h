// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/PlayerData.h"
#include "GameFramework/PlayerState.h"
#include "Data/Save/PlayerSaveData.h"
#include "Data/BuildingTowerData.h"
#include "Core/RuleOfThePlayerState.h"
#include "TowersDefencePlayerState.generated.h"


struct FCharacterData;

/**
 * 
 */
UCLASS()
class STONEDEFENCE_API ATowersDefencePlayerState : public ARuleOfThePlayerState
{
	GENERATED_BODY()
	
	//玩家的技能
	UPROPERTY()
	UDataTable* PlayerSkillDataTable;

public:
	ATowersDefencePlayerState();
	virtual void BeginPlay() override;

	virtual bool SaveGameData(int32 SaveNumber);

	virtual bool ReadGameData(int32 SaveNumber);

	const TArray<FPlayerSkillData*> &GetPlayerSkillDataFormTable();
	const FPlayerSkillData *GetPlayerSkillDataFormTable(const int32 &PlayerSkillID);

	FPlayerSkillData *GetPlayerSkillData(const FGuid &PlayerSkillGUID);

	bool IsVerificationSkill(const FGuid &SlotID);
	void UsePlayerSkill(const FGuid &SlotID);
	void AddPlayerSkill(const FGuid *Guid, int32 SkillID);

	FBuildingTower &GetBuildingTower(const FGuid &ID);
	FPlayerData &GetPlayerData();
	const FBuildingTower &AddBuildingTower(const FGuid &ID, const FBuildingTower &Data);
	const TArray<const FGuid*> GetBuildingTowersID();
	void RequestInventorySlotSwap(const FGuid &A, const FGuid &B);
	FBuildingTower &GetBuildingTowerNULL();
	UPlayerSaveData *GetSaveData();
	FPlayerSkillData *GetSkillDatas(const FGuid &SkillGuid);
	const TArray<const FGuid*> GetSkillDatasID();
	UFUNCTION(/*Server*/)
	void TowersPerpareBuildingNumber(const FGuid &InventoryGUID);

	UFUNCTION(/*Server*/)
	void SetTowersDragICOState(const FGuid &InventoryGUID,bool bDragICO);

	UFUNCTION(/*Server*/)
	void TowersConstructionNumber(const FGuid &InventoryGUID, int32 InValue = INDEX_NONE);
protected:
	UPROPERTY()
	UPlayerSaveData *SaveData;

private:
	UPROPERTY()
	FBuildingTower BuildingTowerNULL;

	TArray<FPlayerSkillData*> CachePlayerSkilDatas;
};
