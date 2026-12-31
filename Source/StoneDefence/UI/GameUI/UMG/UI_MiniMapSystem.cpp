

// Fill out your copyright notice in the Description page of Project Settings.

#include "UI_MiniMapSystem.h"
#include "Global/Blueprint/GlobalConfiguration.h"
#include "StoneDefenceUtils.h"
#include "UI/AegisArt.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Engine/SceneCapture2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Core/GameCore/TowersDefenceGameInstance.h"
#include "Core/GameCore/TowerDefenceGameCamera.h"
#include "Core/RuleOfTheGameUserSettings.h"

void UUI_MiniMapSystem::NativeConstruct()
{
	Super::NativeConstruct();

	float Life = 0.0f;
	if (!URuleOfTheGameUserSettings::GetRuleOfTheGameUserSettings()->GetRealisticMap())
	{
		Life = 0.03f;
	}

	if (ASceneCapture2D *SceneCapture2D = RenderingUtils::SpawnSceneCapture2D(GetWorld(), CaptureClass, MapSize, Life))
	{
		MiniMapImage->SetBrushFromMaterial(Cast<UMaterialInterface>(MiniMapMat.GetObject()));
	}

	if (MiniMapImage)
	{
		if (UCanvasPanelSlot *ImagePanelSlot = Cast<UCanvasPanelSlot>(MiniMapImage->Slot))
		{
			ImagePanelSlot->SetSize(FVector2D(UTowersDefenceGameInstance::Configuration(GetWorld()).MaxMiniMapSize));
		}
	}
}

//Tick
void UUI_MiniMapSystem::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const TMap<FGuid, FCharacterData> &CharacterDatas = GetGameState()->GetCharacterDatas();
	
	if (UCanvasPanelSlot *ImagePanelSlot = Cast<UCanvasPanelSlot>(MiniMapImage->Slot))
	{
		const float MaxMiniMapSize		= UTowersDefenceGameInstance::Configuration(GetWorld()).MaxMiniMapSize;
		const float MaxTargetArmLength	= UTowersDefenceGameInstance::Configuration(GetWorld()).MaxTargetArmLength;
		
		FVector2D LocalSize2D = MyGeometry.GetDrawSize();

		//地图缩放
		FVector2D ZoomSize;
		{
			float TargetArmLength = Cast<ATowerDefenceGameCamera>(GetWorld()->GetFirstPlayerController()->GetPawn())->GetTargetArmLength();
			ZoomSize = FVector2D((MaxMiniMapSize / MaxTargetArmLength) * TargetArmLength);
		
			ImagePanelSlot->SetSize(ZoomSize);
		}

		//地图位置
		FVector2D MinImageMapOffset;
		{
			FVector Location = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
			MinImageMapOffset.Y = -(ZoomSize.X - (ZoomSize.X / MapSize.BigMapRealSize.X) * Location.X);
			MinImageMapOffset.X = -(ZoomSize.Y / MapSize.BigMapRealSize.Y) * Location.Y;
		
			ImagePanelSlot->SetPosition(MinImageMapOffset);
		}

		const bool bUseMarkers = !URuleOfTheGameUserSettings::GetRuleOfTheGameUserSettings()->GetRealisticMap();
		for (auto It = CharacterIcons.CreateIterator(); It; ++It)
		{
			const FCharacterData* Data = CharacterDatas.Find(It.Key());
			UCanvasPanelSlot* ExistingSlot = It.Value().Get();
			if (!bUseMarkers || !Data || Data->Health <= 0.f || !ExistingSlot)
			{
				if (ExistingSlot) MiniMap->RemoveChild(ExistingSlot->Content);
				It.RemoveCurrent();
			}
		}
		if (!bUseMarkers) return;

		for (const auto& Entry : CharacterDatas)
		{
			const FCharacterData& Data = Entry.Value;
			if (Data.Health <= 0.f) continue;

			UCanvasPanelSlot* MarkerSlot = CharacterIcons.FindRef(Entry.Key).Get();
			if (!MarkerSlot)
			{
				UImage* Point = NewObject<UImage>(this);
				MarkerSlot = MiniMap->AddChildToCanvas(Point);
				if (!MarkerSlot) continue;
				Point->SetVisibility(ESlateVisibility::HitTestInvisible);
				Point->SetBrushFromTexture(AegisArt::MapMarker(Data));
				MarkerSlot->SetZOrder(Data.bIsMainTower ? 2 : 1);
				MarkerSlot->SetAnchors(0.5f);
				MarkerSlot->SetSize(FVector2D(32.f));
				MarkerSlot->SetAlignment(FVector2D(.5f));
				CharacterIcons.Add(Entry.Key, MarkerSlot);
			}

			FVector2D Pos;
			Pos.Y = ZoomSize.X - (ZoomSize.X / MapSize.BigMapRealSize.X) * Data.Location.X + MinImageMapOffset.Y;
			Pos.X = (ZoomSize.Y / MapSize.BigMapRealSize.Y) * Data.Location.Y + MinImageMapOffset.X;
			ResetLocation(MarkerSlot, Pos, LocalSize2D);
		}
	}
}

void UUI_MiniMapSystem::ResetLocation(UCanvasPanelSlot* PanelSlot, const FVector2D &MinMapPos, const FVector2D &LocalSize2D)
{
	FVector2D IconSize = PanelSlot->GetSize() / 2;

	auto IsRange = [&](const float &CompareValue, const float &Value)->bool
	{
		return Value > -CompareValue && Value < CompareValue;
	};

	FVector2D NewPos = MinMapPos;
	if (MinMapPos.X <= LocalSize2D.X &&
		MinMapPos.Y <= LocalSize2D.Y &&
		MinMapPos.X >= -LocalSize2D.X &&
		MinMapPos.Y >= -LocalSize2D.Y)
	{

	}
	else if (MinMapPos.Y < -LocalSize2D.Y && IsRange(LocalSize2D.X, MinMapPos.X))//上
	{
		NewPos = FVector2D(MinMapPos.X, -LocalSize2D.Y + IconSize.Y);
	}
	else if (MinMapPos.X < -LocalSize2D.X && IsRange(LocalSize2D.Y, MinMapPos.Y))//左
	{
		NewPos = FVector2D(-LocalSize2D.X + IconSize.Y, MinMapPos.Y);
	}
	else if (MinMapPos.Y > LocalSize2D.Y && IsRange(LocalSize2D.X, MinMapPos.X))//下
	{
		NewPos = FVector2D(MinMapPos.X, LocalSize2D.Y - IconSize.Y);
	}
	else if (MinMapPos.X > LocalSize2D.X && IsRange(LocalSize2D.Y, MinMapPos.Y))//右
	{
		NewPos = FVector2D(LocalSize2D.X - IconSize.X, MinMapPos.Y);
	}
	else if (MinMapPos.X < -LocalSize2D.X && MinMapPos.Y < -LocalSize2D.Y)//左上
	{
		NewPos = -LocalSize2D + IconSize;
	}
	else if (MinMapPos.X < -LocalSize2D.X && MinMapPos.Y > LocalSize2D.Y)//左下
	{
		NewPos = FVector2D(-LocalSize2D.X + IconSize.X, LocalSize2D.Y - IconSize.Y);
	}
	else if (MinMapPos.X > LocalSize2D.X && MinMapPos.Y > LocalSize2D.Y)//右下
	{
		NewPos = LocalSize2D - IconSize;
	}
	else if (MinMapPos.X > LocalSize2D.X && MinMapPos.Y < -LocalSize2D.Y)//右上
	{
		NewPos = FVector2D(LocalSize2D.X - IconSize.X, -LocalSize2D.Y + IconSize.Y);
	}

	PanelSlot->SetPosition(NewPos);
}