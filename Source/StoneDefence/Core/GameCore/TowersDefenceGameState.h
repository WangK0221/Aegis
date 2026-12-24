// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/RuleOfTheGameState.h"
#include "Data/CharacterData.h"
#include "Data/SkillData.h"
#include "Data/Save/GameSaveData.h"
#include "Data/GameData.h"
#include "TowersDefenceGameState.generated.h"




class ARuleOfTheCharacter;
class AMonsters;
class ATowers;
class UDataTable;
class UGameSaveData;
class UGameSaveSlotList;
struct FSkillData;

UCLASS()
class STONEDEFENCE_API ATowersDefenceGameState : public ARuleOfTheGameState
{
	GENERATED_BODY()

	friend class AStoneDefenceGameMode;

	//塔数据
	UPROPERTY()
	UDataTable* AITowerCharacterData;

	//怪物数据
	UPROPERTY()
	UDataTable* AIMonsterCharacterData;

	//角色的技能
	UPROPERTY()
	UDataTable* SkillCharacterData;
public:
	ATowersDefenceGameState();

	virtual	bool SaveGameData(int32 SaveNumber);

	virtual	bool ReadGameData(int32 SaveNumber);
public:
	const TArray<FCharacterData*> &GetTowerDataFormTable();
	const TArray<FCharacterData*> &GetMonsterDataFormTable();
	FCharacterData *AddCharacterData(const FGuid &ID,const FCharacterData &Data);
	bool RemoveCharacterData(const FGuid &ID);
	FCharacterData *GetCharacterData(const FGuid &ID);
	const FCharacterData *GetCharacterDataByID(int32 ID,ECharacterType Type = ECharacterType::TOWER);
	FGameInstanceDatas &GetGameData();
	//模板技能
	const TArray<FSkillData*> &GetSkillDataFormTable();

	//动态技能的操作
	FSkillData *AddSkillData(const FGuid &CharacterID, const FGuid &SkillID,const FSkillData &Data);
	FSkillData *GetSkillData(const FGuid &SkillID);
	const FSkillData *GetSkillData(const int32 &SkillID);
	FSkillData *GetSkillData(const FGuid &CharacterID, const FGuid &SkillID);
	int32 RemoveSkillData(const FGuid &SkillID);

	UFUNCTION(/*Server*/)
	void AddSkillDataTemplateToCharacterData(const FGuid &CharacterID, int32 SkillID);

	bool IsVerificationSkillTemplate(const FGuid &CharacterID, int32 SkillID);
	bool IsVerificationSkillTemplate(const FCharacterData &CharacterData, int32 SkillID);
	bool IsVerificationSkill(const FCharacterData &CharacterSkill, int32 SkillID);
	bool IsVerificationSkill(const FGuid &CharacterID, int32 SkillID);

	const TMap<FGuid, FCharacterData> &GetCharacterDatas();

	UFUNCTION(/*Server*/)
	bool SetSubmissionDataType(FGuid CharacterID,int32 Skill,ESubmissionSkillRequestType Type);

	void AddSkill(const FGuid &CharacterGUID, int32 InSkillID);
	void AddSkill(TPair<FGuid, FCharacterData> &Owner, const FSkillData &InSkill);
protected:

	UGameSaveData *GetSaveData();

private:
	UPROPERTY()
	UGameSaveData *SaveData;

	//缓存池
	TArray<FCharacterData*> CacheTowerDatas;
	TArray<FCharacterData*> CacheMonsterDatas;
	TArray<FSkillData*> CacheSkillDatas;
};
