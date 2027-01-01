#include "Data/GameData.h"

FGameInstanceDatas::FGameInstanceDatas()
{
	Init();
}

void FGameInstanceDatas::Init()
{
	MaxStagesAreMonsters = 4;
	MaxMonsters = 20;
	GameDifficulty = 0;
	bAllMainTowerDie = false;
	bGameOver = false;
	bCurrentLevelMissionSuccess = false;
	CurrentLevel = INDEX_NONE;
	TimeInterval = 4.f;
	GameCount = 1000;
	MaxGameCount = 0;
	GoldGrowthTime = 1.f;
	GoldGrowthMaxTime = 1.5f;
	KillMonstersNumber = 0;
	KillMonsterBossNumber = 0;
	TowersDeathNumber = 0;
	MainTowersDeathNumber = 0;
	CurrentSpawnMosnterTime = 0.0f;
}

int32 FGameInstanceDatas::GetSurplusMonsters()
{
	int32 InSurplus = 0;
	for (auto &Tmp : PerNumberOfMonsters)
	{
		InSurplus += Tmp;
	}

	return InSurplus;
}

float FGameInstanceDatas::GetPerOfRemMonsters()
{
	if (MaxMonsters != 0)
	{
		return (float)GetSurplusMonsters() / (float)MaxMonsters;
	}

	return 0.f;
}

void FGameInstanceDatas::ResetSpawnMosnterTime()
{
	CurrentSpawnMosnterTime = 0.0f;
}

void FGameInstanceDatas::StageDecision()
{
    if (PerNumberOfMonsters.IsEmpty()) return;
    if (--PerNumberOfMonsters.Last() <= 0)
    {
        PerNumberOfMonsters.Pop();
        CallClientUpdate.ExecuteIfBound(PerNumberOfMonsters.Num());
    }
}

void FGameInstanceDatas::AssignedMonsterAmount()
{
    // The last element is consumed first. Give every wave at least one enemy.
    PerNumberOfMonsters.Reset();
    MaxStagesAreMonsters = FMath::Clamp(MaxStagesAreMonsters,1,FMath::Max(1,MaxMonsters));
    int32 Remaining = MaxMonsters;
    for (int32 Stages = MaxStagesAreMonsters; Stages > 0 && Remaining > 0; --Stages)
    {
        const int32 Count = Stages == 1 ? Remaining : FMath::RandRange(1,Remaining / Stages);
        PerNumberOfMonsters.Add(Count);
        Remaining -= Count;
    }
    CallClientUpdate.ExecuteIfBound(PerNumberOfMonsters.Num());
}
