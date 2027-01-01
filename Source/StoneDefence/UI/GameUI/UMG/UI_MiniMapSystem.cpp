

// Fill out your copyright notice in the Description page of Project Settings.

#include "UI_MiniMapSystem.h"
#include "Engine/TriggerBox.h"
#include "EngineUtils.h"
#include "UI/WatchUI.h"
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
    if (!URuleOfTheGameUserSettings::GetRuleOfTheGameUserSettings()->GetRealisticMap())
    {
        WatchUI::Image(MiniMap,nullptr,{0,0},{0,0},{0,0},-2,FLinearColor(.009f,.027f,.032f));
        MiniMap->SetClipping(EWidgetClipping::ClipToBounds);
        for (TActorIterator<ATriggerBox> Box(GetWorld()); Box; ++Box)
        {
            if (Box->GetRootComponent()->GetCollisionResponseToChannel(ECC_GameTraceChannel4) != ECR_Block) continue;
            auto& Wall = Walls.AddDefaulted_GetRef();
            Box->GetActorBounds(true,Wall.Center,Wall.Extent);
            auto* Bar = WatchUI::Image(MiniMap,nullptr,{.5,.5},{0,0},{1,1},-1,FLinearColor(.08f,.145f,.147f));
            Wall.Layout = Cast<UCanvasPanelSlot>(Bar->Slot);
        }
        MiniMapImage->SetVisibility(ESlateVisibility::Collapsed);
        if (auto* Mask = GetWidgetFromName(TEXT("Image"))) Mask->SetVisibility(ESlateVisibility::Collapsed);
    }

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
		if (MapSize.BigMapRealSize.X <= 0 || MapSize.BigMapRealSize.Y <= 0 || !GetOwningPlayerPawn()) return;
        const float MaxMiniMapSize		= UTowersDefenceGameInstance::Configuration(GetWorld()).MaxMiniMapSize;
		const float MaxTargetArmLength	= UTowersDefenceGameInstance::Configuration(GetWorld()).MaxTargetArmLength;
		
		FVector2D LocalSize2D = MyGeometry.GetLocalSize() * .5;

		//地图缩放
		FVector2D ZoomSize;
		{
			auto* Camera = Cast<ATowerDefenceGameCamera>(GetOwningPlayerPawn());
            if (!Camera || MaxTargetArmLength <= 0) return;
            float TargetArmLength = Camera->GetTargetArmLength();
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

        const FVector2D Scale(ZoomSize.Y / MapSize.BigMapRealSize.Y, ZoomSize.X / MapSize.BigMapRealSize.X);
        const FVector Eye = GetOwningPlayerPawn()->GetActorLocation();
        for (const auto& Wall : Walls)
        {
            if (auto* Layout = Wall.Layout.Get())
            {
                Layout->SetPosition(FVector2D(Wall.Center.Y-Eye.Y, Eye.X-Wall.Center.X) * Scale);
                Layout->SetSize(FVector2D(Wall.Extent.Y,Wall.Extent.X) * Scale * 2.);
            }
        }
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

	const FVector2D Bounds = (LocalSize2D - IconSize - FVector2D(16.)).ComponentMax(FVector2D::ZeroVector);
    PanelSlot->SetPosition(FVector2D(FMath::Clamp(MinMapPos.X,-Bounds.X,Bounds.X),
                                    FMath::Clamp(MinMapPos.Y,-Bounds.Y,Bounds.Y)));
}
