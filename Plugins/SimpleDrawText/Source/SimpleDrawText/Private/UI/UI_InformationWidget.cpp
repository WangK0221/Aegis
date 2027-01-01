// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UI_InformationWidget.h"
#include "Components/TextBlock.h"

void UUI_InformationWidget::SetTextBlockStyle(const FString &InText, const FLinearColor &Color, float Percentage)
{
    FSlateFontInfo Font = TextWidget->GetFont();
    Font.Size = FMath::RoundToInt(FMath::Lerp(17.f, 27.f, FMath::Clamp(Percentage, 0.f, 1.f)));
    Font.OutlineSettings.OutlineSize = 2;
    TextWidget->SetFont(Font);
	TextWidget->SetText(FText::FromString(InText));
	TextWidget->SetColorAndOpacity(FSlateColor(Color));
}
