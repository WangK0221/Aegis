// Fill out your copyright notice in the Description page of Project Settings.


#include "TowersDefencePlayerController.h"
#include "EngineUtils.h"
#include "Character/CharacterCore/Towers.h"
#include "TowerDefenceGameCamera.h"
#include "Global/UI_Datas.h"
#include "StoneDefenceMacro.h"
#include "StoneDefenceGameMode.h"
#include "StoneDefenceUtils.h"
#include "Character/Core/RuleOfTheCharacter.h"
#include "UI/GameUI/Core/RuleofTheHUD.h"

ATowersDefencePlayerController::ATowersDefencePlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

bool ATowersDefencePlayerController::UpdateBuildPreview(FVector2D ScreenPosition)
{
    if (!IsValid(TowerDoll)) return false;
    TowerDoll->SetActorHiddenInGame(true);
    FHitResult Hit;
    if (!GetHitResultAtScreenPosition(ScreenPosition, ECC_GameTraceChannel4, true, Hit) || !Hit.GetActor())
        return false;

    // Each construction volume spans one wall. Snap to its walkable centre line.
    FVector Center, Extent;
    Hit.GetActor()->GetActorBounds(true, Center, Extent);
    const int Axis = Extent.X > Extent.Y ? 0 : 1;
    constexpr double Spacing = 250.;
    const int Limit = FMath::Max(0, FMath::FloorToInt((Extent[Axis] - 90.) / Spacing));
    const int Index = FMath::RoundToInt((Hit.Location[Axis] - Center[Axis]) / Spacing);
    FVector Site = Center;
    Site[Axis] += FMath::Clamp(Index, -Limit, Limit) * Spacing;
    Site.Z += Extent.Z;
    for (TActorIterator<ATowers> Tower(GetWorld()); Tower; ++Tower)
    {
        if (FVector::DistSquared2D(Site, Tower->GetActorLocation()) < FMath::Square(Spacing * .8))
            return false;
    }
    TowerDoll->SetActorLocation(Site);
    TowerDoll->SetActorHiddenInGame(false);
    return true;
}

void ATowersDefencePlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	float ScreenSpeed = 20.f;
	ScreenMoveUnits.ListenScreenMove(this, ScreenSpeed);

	if (TowerDoll)
	{
		if (MouseTaceHit.Location != FVector::ZeroVector)
		{
			MouseTaceHit = FHitResult();
		}

        float X, Y;
        if (GetMousePosition(X, Y)) UpdateBuildPreview({X,Y});
        else TowerDoll->SetActorHiddenInGame(true);
	}
	else
	{
		GetHitResultUnderCursor(ECollisionChannel::ECC_GameTraceChannel5, true, MouseTaceHit);
	}



}

void ATowersDefencePlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetInputModeGameAndUI();

	UpdateGlobalVar();
}

void ATowersDefencePlayerController::UpdateGlobalVar()
{
	TowerDoll = nullptr;
    TowerICOGUID.Invalidate();
    bLockGUID = false;
    ClickedTargetMonster = nullptr;
    ClickedTargetTower = nullptr;
}

void ATowersDefencePlayerController::SetInputModeGameAndUI()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockInFullscreen);
	InputMode.SetHideCursorDuringCapture(false);

	SetInputMode(InputMode);
}

void ATowersDefencePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseWheelUp", IE_Pressed, this, &ATowersDefencePlayerController::MouseWheelUP);
	InputComponent->BindAction("MouseWheelDown", IE_Pressed, this, &ATowersDefencePlayerController::MouseWheelDown);
	
	InputComponent->BindAction("MouseMiddleButton", IE_Pressed, this, &ATowersDefencePlayerController::MouseMiddleButtonPressed);
	InputComponent->BindAction("MouseMiddleButton", IE_Released, this, &ATowersDefencePlayerController::MouseMiddleButtonReleased);
}

static float WheelValue = 15.f;
void ATowersDefencePlayerController::MouseWheelUP()
{
	ATowerDefenceGameCamera *ZoomCamera = Cast<ATowerDefenceGameCamera>(GetPawn());
	if (ZoomCamera)
	{
		ZoomCamera->Zoom(false, WheelValue);
	}
}

void ATowersDefencePlayerController::MouseWheelDown()
{
	ATowerDefenceGameCamera *ZoomCamera = Cast<ATowerDefenceGameCamera>(GetPawn());
	if (ZoomCamera)
	{
		ZoomCamera->Zoom(true, WheelValue);
	}
}

void ATowersDefencePlayerController::MouseMiddleButtonPressed()
{
	EventMouseMiddlePressed.ExecuteIfBound();
}

void ATowersDefencePlayerController::MouseMiddleButtonReleased()
{
	EventFMouseMiddleReleased.ExecuteIfBound();
}

const FHitResult & ATowersDefencePlayerController::GetHitResult()
{
	return MouseTaceHit;
}

AStoneDefenceGameMode * ATowersDefencePlayerController::GetGameMode()
{
	return GetWorld()->GetAuthGameMode<AStoneDefenceGameMode>();
}

class ATowersDefenceGameState * ATowersDefencePlayerController::GetGameState()
{
	return GetWorld()->GetGameState<ATowersDefenceGameState>();
}

void ATowersDefencePlayerController::RemoveSkillSlot_Server(const FGuid &CharacterID, const FGuid &SlotID)
{
	StoneDefenceUtils::Execution(GetWorld(),CharacterID, [&](ARuleOfTheCharacter *InCharacter)
	{
		InCharacter->RemoveSkillSlot_Client(SlotID);
	});
}

void ATowersDefencePlayerController::AddSkillSlot_Server(const FGuid &CharacterID, const FGuid &SlotID)
{
	StoneDefenceUtils::Execution(GetWorld(),CharacterID,[&](ARuleOfTheCharacter *InCharacter)
	{
		InCharacter->AddSkillSlot_Client(SlotID);
	});
}

void ATowersDefencePlayerController::SpawnBullet_Client(const FGuid &CharacterID, const int32 &SkillID)
{
	if (const FSkillData *InData = GetGameState()->GetSkillData(SkillID))
	{
		StoneDefenceUtils::Execution(GetWorld(), CharacterID, [&](ARuleOfTheCharacter *InCharacter)
		{
			InCharacter->UpdateSkill(SkillID);
		});
	}
}

void ATowersDefencePlayerController::UpdateInventory_Client(const FGuid &InventorySlotGUID, bool bInCD)
{
	if (ARuleofTheHUD *NewHUD = GetHUD<ARuleofTheHUD>())
	{
		NewHUD->UpdateInventorySlot(InventorySlotGUID, bInCD);
	}
}

void ATowersDefencePlayerController::UpdatePlayerSkill_Client(const FGuid &PlayerSlotGUID, bool bInCD)
{
	if (ARuleofTheHUD *NewHUD = GetHUD<ARuleofTheHUD>())
	{
		NewHUD->UpdatePlayerSkillSlot(PlayerSlotGUID, bInCD);
	}
}

void ATowersDefencePlayerController::SpawnPlayerSkill_Client(const int32 &PlayerSKillID)
{
	StoneDefenceUtils::SpawnPlayerBullet(GetWorld(), PlayerSKillID);
}

ATowers * ATowersDefencePlayerController::SpawnTowers(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator)
{
	if (GetGameMode())
	{
		return GetGameMode()->SpawnTowers(CharacterID, CharacterLevel, Loction, Rotator);
	}

	return nullptr;
}

AMonsters * ATowersDefencePlayerController::SpawnMonster(int32 CharacterID, int32 CharacterLevel, const FVector &Loction, const FRotator &Rotator)
{
	if (GetGameMode())
	{
		return GetGameMode()->SpawnMonster(CharacterID, CharacterLevel, Loction, Rotator);
	}

	return nullptr;
}

