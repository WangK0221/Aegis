// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Tool/ScreenMoveUnits.h"
#include "TowersDefencePlayerController.generated.h"

class ATowers;
class AMonsters;

DECLARE_DELEGATE_TwoParams(FSpawnBulletDelegate, FGuid, UClass*);

UCLASS()
class STONEDEFENCE_API ATowersDefencePlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	//按下鼠标的代理
	FSimpleDelegate EventMouseMiddlePressed;
	//松开鼠标的代理
	FSimpleDelegate EventFMouseMiddleReleased;
	//生成子弹的代理
	FSpawnBulletDelegate SpawnBulletDelegate;
public:
	ATowersDefencePlayerController();
    bool UpdateBuildPreview(FVector2D ScreenPosition);

	virtual void Tick(float DeltaSeconds) override;

	virtual void BeginPlay() override;

	void UpdateGlobalVar();

	void SetInputModeGameAndUI();

	virtual void SetupInputComponent() override;

	void MouseWheelUP();
	void MouseWheelDown();

	//鼠标中键控制
	void MouseMiddleButtonPressed();
	void MouseMiddleButtonReleased();

	const FHitResult &GetHitResult();

	class AStoneDefenceGameMode *GetGameMode();
	class ATowersDefenceGameState *GetGameState();

	UFUNCTION(/*Server*/)
	void RemoveSkillSlot_Server(const FGuid &CharacterID, const FGuid &SlotID);

	UFUNCTION(/*Server*/)
	void AddSkillSlot_Server(const FGuid &CharacterID,const FGuid &SlotID);

	UFUNCTION(/*Client*/)
	void SpawnBullet_Client(const FGuid &CharacterID, const int32 &SkillID);

	UFUNCTION(/*Client*/)
	void UpdateInventory_Client(const FGuid &InventorySlotGUID,bool bInCD);

	UFUNCTION(/*Client*/)
	void UpdatePlayerSkill_Client(const FGuid &PlayerSlotGUID, bool bInCD);

	UFUNCTION(/*Client*/)
	void SpawnPlayerSkill_Client(const int32 &PlayerSKillID);
public:
	UFUNCTION()
	ATowers *SpawnTowers(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator);

	UFUNCTION()
	AMonsters *SpawnMonster(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator);

protected:
	FScreenMoveUnits ScreenMoveUnits;

	FHitResult MouseTaceHit;
};
