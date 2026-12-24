// Fill out your copyright notice in the Description page of Project Settings.

#include "MonsterAIController.h"
#include "Character/CharacterCore/Towers.h"
#include "EngineUtils.h"
#include "StoneDefenceUtils.h"

AActor * AMonsterAIController::FindTarget()
{
	if (!Target.IsValid() || !Target->IsActive())
	{
		TArray<ARuleOfTheCharacter*>TargetMainTowrsArray;
		TArray<ARuleOfTheCharacter*>TargetTowrsArray;
		for (TActorIterator<ATowers>it(GetWorld(), ATowers::StaticClass()); it; ++it)
		{
			ATowers* TheCharacter = *it;
			if (TheCharacter && TheCharacter->IsActive())
			{
				if (TheCharacter->GetCharacterType() == EGameCharacterType::Type::MINI)
				{
					TargetTowrsArray.Add(TheCharacter);
				}
				else if (TheCharacter->GetCharacterType() == EGameCharacterType::Type::BOSS)
				{
					TargetMainTowrsArray.Add(TheCharacter);
				}
			}
		}

		ATowers* MainTowers = Cast<ATowers>(StoneDefenceUtils::FindTargetRecently(TargetMainTowrsArray, GetPawn()->GetActorLocation()));
		ATowers* NorTowers = Cast<ATowers>(StoneDefenceUtils::FindTargetRecently(TargetTowrsArray, GetPawn()->GetActorLocation()));

		if (MainTowers)
		{
			return MainTowers;
		}

		return NorTowers;
	}

	return Target.Get();
}

void AMonsterAIController::AttackTarget(ARuleOfTheCharacter *InTarget)
{

}
