// Fill out your copyright notice in the Description page of Project Settings.

#include "Tutoria/UI_TutoriaList.h"
#include "Components/ScrollBox.h"

void UUI_TutoriaList::Add(UWidget *InWidget)
{
	if (ScrollMediaList)
	{
		ScrollMediaList->AddChild(InWidget);
	}
}

void UUI_TutoriaList::NativeConstruct()
{
	Super::NativeConstruct();

	OpenPlayListAnimation = GetNameWidgetAnimation("OpenPlayList");
	ClosePlayListAnimation = GetNameWidgetAnimation("ClosePlayList");
}

void UUI_TutoriaList::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (OpenPlayListAnimation)
	{
		PlayAnimation(OpenPlayListAnimation);
	}
}

void UUI_TutoriaList::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	if (ClosePlayListAnimation)
	{
		PlayAnimation(ClosePlayListAnimation);
	}
}
