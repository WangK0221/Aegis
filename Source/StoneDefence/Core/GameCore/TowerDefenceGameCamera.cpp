// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/GameCore/TowerDefenceGameCamera.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Core/GameCore/TowersDefenceGameInstance.h"
#include "Global/Blueprint/GlobalConfiguration.h"

// Sets default values
ATowerDefenceGameCamera::ATowerDefenceGameCamera()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Boom"));
	MainCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Main_Camera"));
	MarkBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Sign"));

	SetRootComponent(MarkBox);
    CameraBoom->SetupAttachment(MarkBox);
    MainCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

    CameraBoom->TargetArmLength = 1150.f;
    MainCamera->PostProcessSettings.bOverride_AutoExposureBias = true;
    MainCamera->PostProcessSettings.AutoExposureBias = -1.55f;
    MainCamera->PostProcessSettings.bOverride_VignetteIntensity = true;
    MainCamera->PostProcessSettings.VignetteIntensity = .52f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));

	MarkBox->SetCollisionProfileName(TEXT("ControllerPawnProfile"));
}

// Called when the game starts or when spawned
void ATowerDefenceGameCamera::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called to bind functionality to input
void ATowerDefenceGameCamera::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ATowerDefenceGameCamera::Zoom(bool bDirection, float ZoomSpeed)
{
	float MiniTargetArmLength = UTowersDefenceGameInstance::Configuration(GetWorld()).MiniTargetArmLength;
	float MaxTargetArmLength = UTowersDefenceGameInstance::Configuration(GetWorld()).MaxTargetArmLength;
	
    const float Delta = FMath::Abs(ZoomSpeed) * (bDirection ? -4.f : 4.f);
    CameraBoom->TargetArmLength = FMath::Clamp(CameraBoom->TargetArmLength + Delta, MiniTargetArmLength, MaxTargetArmLength);
}

float ATowerDefenceGameCamera::GetTargetArmLength() const
{
	return CameraBoom->TargetArmLength;
}
