// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "StoneDefenceGameMode.generated.h"

class ATowers;
class AMonsters;
class ARuleOfTheCharacter;
class UDataTable;
class ATowersDefencePlayerController;

/**
 * 
 */
UCLASS()
class STONEDEFENCE_API AStoneDefenceGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:

	AStoneDefenceGameMode();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;
public:
	UFUNCTION(BlueprintCallable, Category = Sapwn)
		ATowers *SpawnTowers(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator);

	UFUNCTION(BlueprintCallable, Category = Sapwn)
		AMonsters *SpawnMonster(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator);
protected:
	ARuleOfTheCharacter *SpawnCharacter(int32 CharacterID, int32 CharacterLevel, UDataTable* InCharacterData, const FVector &Loction, const FRotator &Rotator, const FGuid &InCharacterGuid = FGuid());

	template<class T>
	T *SpawnCharacter(int32 CharacterID, int32 CharacterLevel, UDataTable* InCharacterData, const FVector &Loction, const FRotator &Rotator, const FGuid &InCharacterGuid = FGuid())
	{
		return Cast<T>(SpawnCharacter(CharacterID, CharacterLevel, InCharacterData, Loction, Rotator, InCharacterGuid));
	}

	ATowers *SpawnTowers(int32 CharacterID, const FVector &Loction, const FRotator &Rotator, const FGuid &InCharacterGuid);
	AMonsters *SpawnMonster(int32 CharacterID, const FVector &Loction, const FRotator &Rotator, const FGuid &InCharacterGuid);
protected:
	void SpawnMainTowersRule();
protected:
	void InitDataFormArchives();
	void InitData();
protected:
	void UpdateMonstersRule(float DeltaSeconds);

	void UpdatePlayerData(float DeltaSeconds);

	void UpdateGameData(float DeltaSeconds);

	void UpdatePlayerSkill(float DeltaSeconds);

	void UpdateSkill(float DeltaSeconds);

	void UpdateInventory(float DeltaSeconds);
};
