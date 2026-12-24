// Fill out your copyright notice in the Description page of Project Settings.


#include "TowersDefenceSelectLevelGameMode.h"
#include "UI/SelectLevelUI/Core/TowersDefenceSlelectLevelHUD.h"

ATowersDefenceSelectLevelGameMode::ATowersDefenceSelectLevelGameMode()
{
	HUDClass = ATowersDefenceSlelectLevelHUD::StaticClass();
}

void ATowersDefenceSelectLevelGameMode::BeginPlay()
{
	Super::BeginPlay();


}
