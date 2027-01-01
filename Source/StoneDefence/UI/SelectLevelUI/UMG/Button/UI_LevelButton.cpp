// Fill out your copyright notice in the Description page of Project Settings.


#include "UI_LevelButton.h"
#include "UI/WatchUI.h"
#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"

void UUI_LevelButton::NativeConstruct()
{
	Super::NativeConstruct();
    LevelBorder->SetBrushColor(FLinearColor::Transparent);
    LevelProBar->SetVisibility(ESlateVisibility::Collapsed);
    WatchUI::Button(SelectLevelButton,TEXT("进入战场"));

	SelectLevelButton->OnClicked.AddUniqueDynamic(this, &UUI_LevelButton::SelectLevel);
}

void UUI_LevelButton::SelectLevel()
{
	UGameplayStatics::OpenLevel(GetWorld(), "TestMap");
}
