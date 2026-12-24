// Fill out your copyright notice in the Description page of Project Settings.


#include "TowersDefenceSlelectLevelHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "UI/SelectLevelUI/UMG/UI_SelectLevelMain.h"

ATowersDefenceSlelectLevelHUD::ATowersDefenceSlelectLevelHUD()
{
	static ConstructorHelpers::FClassFinder<UUI_SelectLevelMain> SelectMain_BPClass(TEXT("/Game/UI/Select/SelectMain_BP"));
	SelectMainClass = SelectMain_BPClass.Class;
}

void ATowersDefenceSlelectLevelHUD::BeginPlay()
{
	Super::BeginPlay();

	SelectLevelMain = CreateWidget<UUI_SelectLevelMain>(GetWorld(), SelectMainClass);
	SelectLevelMain->AddToViewport();
}
