// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/Core/SaveGameCore.h"
#include "Data/CharacterData.h"
#include "Data/PlayerData.h"
#include "Data/GameData.h"
#include "GameSaveData.generated.h"

/**
 * 
 */
UCLASS()
class STONEDEFENCE_API UGameSaveData : public USaveGameCore
{
	GENERATED_BODY()
	
public:
	//游戏场景中的角色
	UPROPERTY(SaveGame)
	TMap<FGuid,FCharacterData> CharacterDatas;

	//当前关卡内游戏数据
	UPROPERTY(SaveGame)
	FGameInstanceDatas GameDatas;

	virtual void InitSaveGame(UWorld *InWorld);
};
