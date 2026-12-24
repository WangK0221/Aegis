// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerDefenceHallGameMode.h"
#include "TowerDefenceHallPawn.h"
#include "Core/HallCore/TowerDefenceHallGameState.h"
#include "UI/HallUI/Core/TowersDefenceHallHUD.h"
#include "Core/RuleOfThePlayerState.h"


ATowerDefenceHallGameMode::ATowerDefenceHallGameMode()
{
	DefaultPawnClass = ATowerDefenceHallPawn::StaticClass();
	HUDClass = ATowersDefenceHallHUD::StaticClass();
	GameStateClass = ATowerDefenceHallGameState::StaticClass();
	PlayerStateClass = ARuleOfThePlayerState::StaticClass();
}
