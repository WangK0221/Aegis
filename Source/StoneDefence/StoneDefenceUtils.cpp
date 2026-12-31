#include "StoneDefenceUtils.h"
#include "EngineUtils.h"
#include "Character/Core/RuleOfTheCharacter.h"
#include "Engine/StaticMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Particles/TypeData/ParticleModuleTypeDataMesh.h"
#include "Particles/ParticleEmitter.h"
#include "Particles/ParticleLODLevel.h"
#include "Particles/ParticleSystemComponent.h"
#include "Core/GameCore/TowersDefenceGameState.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Bullet/RuleOfTheBullet.h"
#include "Components/ArrowComponent.h"
#include "Bullet/PlayerSkillSlotActor.h"
#include "ImageUtils.h"
#include "IImageWrapper.h"
#include "Misc/FileHelper.h"
#include "Modules/ModuleManager.h"
#include "IImageWrapperModule.h"
#include "Landscape.h"
#include "Engine/SceneCapture2D.h"

#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif

APlayerSkillSlotActor *StoneDefenceUtils::SpawnPlayerBullet(UWorld *World, int32 SkillID)
{
	if (ATowersDefencePlayerState *InPlayerState = World->GetFirstPlayerController()->GetPlayerState<ATowersDefencePlayerState>())
	{
		if (const FPlayerSkillData * SkillDataState = InPlayerState->GetPlayerSkillDataFormTable(SkillID))
		{
			if (APlayerSkillSlotActor *PlayerSKillSlot = World->SpawnActor<APlayerSkillSlotActor>(SkillDataState->BulletClass, FVector::ZeroVector, FRotator::ZeroRotator))
			{
				return PlayerSKillSlot;
			}
		}
	}

	return nullptr;
}

void StoneDefenceUtils::CallUpdateAllClient(UWorld *World, TFunction<void(ATowersDefencePlayerController *MyPlayerController)> InImplement)
{
	if (World)
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (ATowersDefencePlayerController *MyPlayerController = Cast<ATowersDefencePlayerController>(It->Get()))
			{
				InImplement(MyPlayerController);
			}
		}
	}
}

void StoneDefenceUtils::CallUpdateAllBaseClient(UWorld *World, TFunction<void(APlayerController *MyPlayerController)> InImplement)
{
	if (World)
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			InImplement(It->Get());
		}
	}
}

ARuleOfTheBullet *StoneDefenceUtils::SpawnBullet(UWorld *World, ARuleOfTheCharacter *Onwer, const int32 SkillID, const FVector &Loc, const FRotator &Rot)
{
	ARuleOfTheBullet *NewBullet = nullptr;
	if (World)
	{
		if (ATowersDefenceGameState *InGameState = World->GetGameState<ATowersDefenceGameState>())
		{
			if(const FSkillData *InData = InGameState->GetSkillData(SkillID))
			{
				if (ARuleOfTheBullet *Bullet = StoneDefenceUtils::SpawnBullet(World, Onwer, InData->BulletClass, Loc, Rot))
				{
					NewBullet = Bullet;
				}
			}
		}
	}

	return NewBullet;
}

ARuleOfTheBullet * StoneDefenceUtils::SpawnBullet(UWorld *World,FGuid CharacterID, UClass *InClass)
{
	TArray<ARuleOfTheCharacter *> Characters;
	StoneDefenceUtils::GetAllActor(World, Characters);

	for (auto &Tmp : Characters)
	{
		if (Tmp->GUID == CharacterID)
		{
			return SpawnBullet(World,Tmp,InClass, Tmp->GetFirePoint()->GetComponentLocation(), Tmp->GetFirePoint()->GetComponentRotation());
		}
	}

	return nullptr;
}

ARuleOfTheBullet *StoneDefenceUtils::SpawnBullet(UWorld *World, APawn *NewPawn, UClass *InClass, const FVector &Loc, const FRotator &Rot)
{
	if (World && NewPawn && InClass)
	{
		FTransform Transform;
		Transform.SetLocation(Loc);
		Transform.SetRotation(Rot.Quaternion());

		FActorSpawnParameters ActorSpawnParameters;
		ActorSpawnParameters.Instigator = NewPawn;

		if (ARuleOfTheBullet *Bullet = World->SpawnActor<ARuleOfTheBullet>(InClass, Transform, ActorSpawnParameters))
		{
			return Bullet;
		}
	}

	return nullptr;
}

AStaticMeshActor* StoneDefenceUtils::SpawnTowersDoll(UWorld* World, int32 ID)
{
    auto* State = World ? World->GetGameState<ATowersDefenceGameState>() : nullptr;
    if (!State) return nullptr;

    for (const auto* Data : State->GetTowerDataFormTable())
    {
        if (!Data || Data->ID != ID) continue;
        UClass* TowerClass = Data->CharacterBlueprintKey.LoadSynchronous();
        if (!TowerClass) return nullptr;

        // Resolve assets assigned by the tower construction script.
        auto* Source = World->SpawnActorDeferred<ARuleOfTheCharacter>(
            TowerClass, FTransform::Identity, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
        if (!Source) return nullptr;
        Source->FinishSpawning(FTransform::Identity);
        auto* Preview = World->SpawnActor<AStaticMeshActor>();
        if (Preview)
        {
            Preview->SetMobility(EComponentMobility::Movable);
            Preview->SetActorEnableCollision(false);
            FTransform Transform;
            if (auto* Mesh = Source->GetDollMesh(Transform))
            {
                Preview->SetActorTransform(Transform);
                Preview->GetStaticMeshComponent()->SetStaticMesh(Mesh);
            }
            else
            {
                // Keep the reference pose and avoid editor-only RawMesh conversion.
                for (auto* Component : TInlineComponentArray<USkeletalMeshComponent*>(Source))
                {
                    if (!Component->GetSkeletalMeshAsset()) continue;
                    auto* Pose = NewObject<USkeletalMeshComponent>(Preview);
                    Pose->SetupAttachment(Preview->GetRootComponent());
                    Pose->SetSkeletalMeshAsset(Component->GetSkeletalMeshAsset());
                    Pose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                    Preview->SetActorTransform(Component->GetComponentTransform());
                    Pose->RegisterComponent();
                    break;
                }
                if (!Preview->FindComponentByClass<USkeletalMeshComponent>())
                {
                    Preview->Destroy();
                    Preview = nullptr;
                }
            }
        }
        Source->Destroy();
        return Preview;
    }
    return nullptr;
}

void StoneDefenceUtils::FindRangeTargetRecently(ARuleOfTheCharacter *InOwner, float Range, TArray<ARuleOfTheCharacter *> &Targets)
{
	if (InOwner && Range > 0.0f)
	{
		TArray<ARuleOfTheCharacter *> NewTargets;
		StoneDefenceUtils::GetAllActor(InOwner->GetWorld(), NewTargets);
		for (ARuleOfTheCharacter * Tmp :NewTargets)
		{
			if (InOwner->GetTeamType() != Tmp->GetTeamType())
			{	
				if (FVector::DistSquared(InOwner->GetActorLocation(), Tmp->GetActorLocation()) <= FMath::Square(double(Range)))
				{
					Targets.Add(Tmp);
				}
			}
		}
	}
}

ARuleOfTheCharacter * StoneDefenceUtils::FindTargetRecently(const TArray<ARuleOfTheCharacter*> &InCharacters, const FVector &Loc)
{
	if (InCharacters.Num())
	{
		double TargetDistance = TNumericLimits<double>::Max();
		int32 Index = INDEX_NONE;

		for (int32 i = 0; i < InCharacters.Num(); i++)
		{
			if (ARuleOfTheCharacter* TowerCharacter = InCharacters[i])
			{
				FVector Location = TowerCharacter->GetActorLocation();
				FVector TmpVector = Location - Loc;
				const double Distance = TmpVector.SizeSquared();

				if (Distance < TargetDistance && TowerCharacter->IsActive())
				{
					Index = i;
					TargetDistance = Distance;
				}
			}
		}

		if (Index != INDEX_NONE)
		{
			return InCharacters[Index];
		}
	}

	return NULL;
}

void StoneDefenceUtils::Execution(UWorld *World,const FGuid &CharacterID,TFunction<void(ARuleOfTheCharacter *InCharacter)> Code)
{
	if (World)
	{
		TArray<ARuleOfTheCharacter *> Characters;
		StoneDefenceUtils::GetAllActor(World, Characters);
		for (ARuleOfTheCharacter *Tmp : Characters)
		{
			if (Tmp->GUID == CharacterID)
			{
				Code(Tmp);
				break;
			}
		}
	}
}

float Expression::GetDamage(IRuleCharacter *Enemy, IRuleCharacter *Owner)
{
	if (Enemy && Owner)
	{
		if (FCharacterData *CharacterData = Owner->GetCharacterData())
		{
			if (FCharacterData *EnemyCharacterData = Enemy->GetCharacterData())
			{
				return EnemyCharacterData->GetAttack() / ((CharacterData->GetArmor() / 100.f) + 1.f);
			}
		}
	}

	return 0.0f;
}

UStaticMesh * MeshUtils::ParticleSystemCompnentToStaticMesh(UParticleSystemComponent *NewParticleSystemComponent)
{
	UStaticMesh *NewStaticMesh = nullptr;
	if (NewParticleSystemComponent->Template && NewParticleSystemComponent->Template->Emitters.Num() > 0)
	{
		for (const UParticleEmitter *Tmp : NewParticleSystemComponent->Template->Emitters)
		{
			if (Tmp->LODLevels[0]->bEnabled)
			{
				if (UParticleModuleTypeDataMesh* MyParticleDataMesh = Cast<UParticleModuleTypeDataMesh>(Tmp->LODLevels[0]->TypeDataModule))
				{
					if (MyParticleDataMesh->Mesh)
					{
						NewStaticMesh = MyParticleDataMesh->Mesh;
						break;
					}
				}
			}
		}
	}

	return NewStaticMesh;
}

RenderingUtils::FScreenShot::FScreenShot(
	int32 InWidth, 
	int32 InHeight,
	UTexture2D *&InTexture, 
	UObject *InOuter, 
	int32 InImageQuality /*= 80*/,
	bool bInShowUI /*= false*/,
	bool bAddFilenameSuffix /*= true*/)
	:Texture(InTexture)
	, ScaledWidth(InWidth)
	, ScaledHeight(InHeight)
	, ImageQuality(InImageQuality)
	, Outer(InOuter)
{
	if (!UGameViewportClient::OnScreenshotCaptured().IsBound())
	{
		Filename = FPaths::ProjectSavedDir() / TEXT("SaveGames") / FGuid::NewGuid().ToString();
		ScreenShotDelegateHandle = UGameViewportClient::OnScreenshotCaptured().AddRaw(
			this,
			&RenderingUtils::FScreenShot::OnScreenshotCapturedInternal);

		FScreenshotRequest::RequestScreenshot(Filename, bInShowUI, bAddFilenameSuffix);
		Filename += TEXT(".jpg");
	}
}

void RenderingUtils::FScreenShot::OnScreenshotCapturedInternal(
	int32 SrcWidth,
	int32 SrcHeight,
	const TArray<FColor>& OrigBitmap)
{
	IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
	check(OrigBitmap.Num() == SrcWidth * SrcHeight);

	// 调整图像大小以强制最大大小。 
	TArray<FColor> ScaledBitmap;
	FImageUtils::ImageResize(SrcWidth, SrcHeight, OrigBitmap, ScaledWidth, ScaledHeight, ScaledBitmap, true);

	TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::JPEG);
	ImageWrapper->SetRaw(ScaledBitmap.GetData(), ScaledBitmap.GetAllocatedSize(), ScaledWidth, ScaledHeight, ERGBFormat::BGRA, 8);

	//jpg资源包头
	const auto& JPEGData = ImageWrapper->GetCompressed(ImageQuality);
	FFileHelper::SaveArrayToFile(JPEGData, *Filename);

	//压缩
	FCreateTexture2DParameters Params;
	Params.bDeferCompression = true;
	Texture = FImageUtils::CreateTexture2D(ScaledWidth, ScaledHeight, ScaledBitmap, Outer, FGuid::NewGuid().ToString(), RF_NoFlags, Params);

	UGameViewportClient::OnScreenshotCaptured().Remove(ScreenShotDelegateHandle);
	ImageWrapper.Reset();

	//结束自己
	delete this;
}

ASceneCapture2D * RenderingUtils::SpawnSceneCapture2D(UWorld *World, UClass *SceneCaptureClass, FMapSize &MapSize, float Life)
{
	if (SceneCaptureClass)
	{
		for (TActorIterator<ALandscape> It(World, ALandscape::StaticClass()); It; ++It)
		{
			if (ALandscape* BigMap = *It)
			{
				//都是正方形
				FVector BigMapSize = BigMap->GetActorScale3D();
				MapSize.BigMapRealSize = FVector2D(BigMapSize.X * 7, BigMapSize.Y * 7);

				FVector CenterPoint = FVector(MapSize.BigMapRealSize.X / 2);
				
				if (ASceneCapture2D *NewCarma = World->SpawnActor<ASceneCapture2D>(SceneCaptureClass, CenterPoint, FRotator(-90.f, 0.f, 0.f)))
				{
					if (Life != 0.f)
					{
						NewCarma->SetLifeSpan(Life);
					}
					
					return NewCarma;
				}

				break;
			}
		}
	}

	return nullptr;
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif

