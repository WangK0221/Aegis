
// Fill out your copyright notice in the Description page of Project Settings.
#include "RuleOfTheCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "WidgetComponent.h"
#include "Components/SceneComponent.h"
#include "UI/Character/UI_Health.h"
#include "StoneDefenceUtils.h"
#include "Actor/DrawText.h"
#include "Components/StaticMeshComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "StoneDefenceMacro.h"
#include "Bullet/RuleOfTheBullet.h"
#include "Character/Damage/RuleOfTheDamage.h"
#include "Global/RuleOfTheGlobal.h"

#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif
// Sets default values
ARuleOfTheCharacter::ARuleOfTheCharacter()
	:DelayDeath(10.f)
	,bAttack(false)
{
	GUID = FGuid::NewGuid();
	CharacterType = EGameCharacterType::MINI;

 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HomePoint = CreateDefaultSubobject<USceneComponent>(TEXT("HomePoint"));
	Widget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	OpenFriePoint = CreateDefaultSubobject<UArrowComponent>(TEXT("OpenFilePoint"));
	TraceShowCharacterInformation = CreateDefaultSubobject<UBoxComponent>(TEXT("TraceShowCharacterInformation"));

	HomePoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Widget->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	OpenFriePoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	TraceShowCharacterInformation->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	//设置预设Scanning
	TraceShowCharacterInformation->SetCollisionProfileName("Scanning");
	TraceShowCharacterInformation->SetBoxExtent(FVector(38.f, 38.f, 100.f));
}

// Called when the game starts or when spawned
void ARuleOfTheCharacter::BeginPlay()
{
	Super::BeginPlay();

	TraceShowCharacterInformation->OnClicked.AddDynamic(this, &ARuleOfTheCharacter::OnClicked);

	//生成角色需要生成一个默认的控制
	if (!GetController())
	{
		SpawnDefaultController();
	}
}

void ARuleOfTheCharacter::OnClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
//	SD_print_s("Hello");
}

void ARuleOfTheCharacter::ResetGUID()
{
	GUID = FGuid::NewGuid();
}

void ARuleOfTheCharacter::RemoveSkillSlot_Client( const FGuid &SlotID)
{
	if (UUI_Health *HealthUI = Cast<UUI_Health>(Widget->GetUserWidgetObject()))
	{
		HealthUI->RemoveSkillSlot(SlotID);
	}
}

void ARuleOfTheCharacter::AddSkillSlot_Client(const FGuid &SlotID)
{
	if (UUI_Health *HealthUI = Cast<UUI_Health>(Widget->GetUserWidgetObject()))
	{
		HealthUI->AddSkillSlot(SlotID);
	}
}

// Called every frame
void ARuleOfTheCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateUI();
}

void ARuleOfTheCharacter::UpdateUI()
{
	if (Widget)
	{
		if (const FCharacterData *InCharacterData = GetCharacterData())
		{
			if (InCharacterData->IsValid())
			{
				if (UUI_Health *HealthUI = Cast<UUI_Health>(Widget->GetUserWidgetObject()))
				{
					HealthUI->SetTitle(InCharacterData->Name.ToString());
					HealthUI->SetHealth(GetHealth() / GetMaxHealth());
				}
			}
		}
	}
}

void ARuleOfTheCharacter::InitSkill()
{
	for (auto &Tmp : SkillIDs)
	{
		if (ARuleOfTheBullet *Bullet = StoneDefenceUtils::SpawnBullet(GetWorld(), this, Tmp, OpenFriePoint->GetComponentLocation(), OpenFriePoint->GetComponentRotation()))
		{
			Bullet->InitSkill();
		}
	}
}

void ARuleOfTheCharacter::UpdateSkill(int32 SkillID)
{
	for (auto &Tmp : SkillIDs)
	{
		if (Tmp == SkillID)
		{
			if (ARuleOfTheBullet *Bullet = StoneDefenceUtils::SpawnBullet(GetWorld(), this, Tmp, OpenFriePoint->GetComponentLocation(), OpenFriePoint->GetComponentRotation()))
			{
				Bullet->InitSkill();
			}
			break;
		}
	}
}

void ARuleOfTheCharacter::SubmissionSkillRequest(int32 SkillID)
{
	if (!GetGameState()->IsVerificationSkill(GUID, SkillID))
	{
		GetGameState()->AddSkill(GUID, SkillID);
	}
}

EGameCharacterType::Type ARuleOfTheCharacter::GetCharacterType()
{
	return CharacterType;
}

float ARuleOfTheCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);

	float DamgageValue = 0.f;
	if (FCharacterData *InCharacterData = GetCharacterData())
	{
		if (URuleOfTheDamage *DamageClass = DamageEvent.DamageTypeClass->GetDefaultObject<URuleOfTheDamage>())
		{
			if (const FSkillData *SkillData = DamageClass->SkillData)
			{
				auto DrawGameText = [&](ARuleOfTheCharacter *InOwner, const TCHAR *InText, float InDamgageValue, FLinearColor InColor)
				{
					if (DrawTextClass)
					{
						if (ADrawText* MyValueText = GetWorld()->SpawnActor<ADrawText>(DrawTextClass, InOwner->GetActorLocation(), FRotator::ZeroRotator))
						{
							FString DamageText = FString::Printf(InText, InDamgageValue);
							MyValueText->SetTextBlock(DamageText, InColor, InDamgageValue / InOwner->GetCharacterData()->GetMaxHealth());
						}
					}
				};

				if (SkillData->SkillType.SkillEffectType == ESkillEffectType::SUBTRACT)
				{
					DamgageValue = Expression::GetDamage(Cast<ARuleOfTheCharacter>(DamageCauser), this);
					if (DamgageValue)
					{
						InCharacterData->Health -= DamgageValue;
						//绘制受伤字体
						DrawGameText(this, TEXT("-%0.f"), DamgageValue, FLinearColor::Red);
					}

					if (SkillData->AttackSpeed)
					{
						InCharacterData->AttackSpeed -= SkillData->AttackSpeed;
						//绘制受伤字体
						DrawGameText(this, TEXT("-%0.f"), SkillData->AttackSpeed, FLinearColor::Black);
					}
					if (SkillData->PhysicalAttack)
					{
						InCharacterData->PhysicalAttack -= SkillData->PhysicalAttack;
						//绘制受伤字体
						DrawGameText(this, TEXT("-%0.f"), SkillData->PhysicalAttack, FLinearColor::Black);
					}
					if (SkillData->Armor)
					{
						InCharacterData->Armor -= SkillData->Armor;
						//绘制受伤字体
						DrawGameText(this, TEXT("-%0.f"), SkillData->Armor, FLinearColor::Black);
					}
				}
				else if (SkillData->SkillType.SkillEffectType == ESkillEffectType::ADD)
				{
					if (SkillData->PhysicalAttack)
					{
						InCharacterData->PhysicalAttack += SkillData->PhysicalAttack;
						//绘制受伤字体
						DrawGameText(this, TEXT("+%0.f"), SkillData->PhysicalAttack, FLinearColor::Blue);
					}

					if (SkillData->Armor)
					{
						InCharacterData->Armor += SkillData->Armor;
						//绘制受伤字体
						DrawGameText(this, TEXT("+%0.f"), SkillData->Armor, FLinearColor::White);
					}

					if (SkillData->AttackSpeed)
					{
						InCharacterData->AttackSpeed += SkillData->AttackSpeed;
						//绘制受伤字体
						DrawGameText(this, TEXT("+%0.f"), SkillData->AttackSpeed, FLinearColor::White);
					}

					if (SkillData->Health)
					{
						InCharacterData->Health += SkillData->Health;
						if (InCharacterData->Health > InCharacterData->MaxHealth)
						{
							InCharacterData->Health = InCharacterData->MaxHealth;
						}

						//绘制受伤字体
						DrawGameText(this, TEXT("+%0.f"), SkillData->Health, FLinearColor::Green);
					}
				}

				//死亡判定
				if (!IsActive())
				{
					//死亡 通知蓝图
					CharacterDeath();

					//奖赏机制
					if (GetPlayerState()->GetPlayerData().Team != GetTeamType())
					{
						GetPlayerState()->GetPlayerData().GameGold += InCharacterData->Glod;
					}

					GetCharacterData()->Health = 0.0f;
					SetLifeSpan(DelayDeath);

					Widget->SetVisibility(false);

					//谁杀死我 谁就得到我提供的最多经验
					if (ARuleOfTheCharacter *CauserCharacter = Cast<ARuleOfTheCharacter>(DamageCauser))
					{
						if (CauserCharacter->IsActive())
						{
							if (CauserCharacter->GetCharacterData()->UpdateEP(InCharacterData->AddEmpiricalValue))
							{

							}

							DrawGameText(CauserCharacter, TEXT("+EP %0.f"), InCharacterData->AddEmpiricalValue, FLinearColor::Yellow);
						}

						//寻找范围内最近的敌人 升级
						TArray<ARuleOfTheCharacter*> EnemyCharacters;
						StoneDefenceUtils::FindRangeTargetRecently(this, 1000.f, EnemyCharacters);
						for (ARuleOfTheCharacter* InEnemy : EnemyCharacters)
						{
							if (InEnemy != CauserCharacter)
							{
								if (InEnemy->IsActive())
								{
									if (InEnemy->GetCharacterData()->UpdateEP(InCharacterData->AddEmpiricalValue * 0.3f))
									{

									}

									DrawGameText(InEnemy, TEXT("+EP %0.f"), InCharacterData->AddEmpiricalValue, FLinearColor::Yellow);
								}
							}
						}
					}

					GetGameState()->RemoveCharacterData(GUID);
				}
				else
				{
					SubmissionSkillRequest(SkillData->ID);
				}
			}
		}
	}

	return DamgageValue;
}

bool ARuleOfTheCharacter::IsDeath()
{
	return GetHealth() <= 0.f;
}

float ARuleOfTheCharacter::GetHealth()
{
	if (FCharacterData *InCharacterData = GetCharacterData())
	{
		return InCharacterData->Health;
	}
	return 0.f;
}

float ARuleOfTheCharacter::GetMaxHealth()
{
	if (FCharacterData *InCharacterData = GetCharacterData())
	{
		return InCharacterData->GetMaxHealth();
	}

	return 100.f;
}

ETeam ARuleOfTheCharacter::GetTeamType()
{
	if (FCharacterData *InCharacterData = GetCharacterData())
	{
		return InCharacterData->Team;
	}

	return ETeam::MAX;
}

FCharacterData *ARuleOfTheCharacter::GetCharacterData()
{
	if (GetGameState())
	{
		return GetGameState()->GetCharacterData(GUID);
	}

	return nullptr;
}

UStaticMesh * ARuleOfTheCharacter::GetDollMesh(FTransform &Transform, int32 MeshID)
{
	TArray<USceneComponent*> SceneComponent;
	RootComponent->GetChildrenComponents(true, SceneComponent);
	for (auto &Tmp : SceneComponent)
	{
		if (UStaticMeshComponent *NewMeshComponent = Cast<UStaticMeshComponent>(Tmp))
		{
			if (NewMeshComponent->GetStaticMesh())
			{
				Transform = NewMeshComponent->GetComponentTransform();
				return NewMeshComponent->GetStaticMesh();
			}	
		}
		else if (UParticleSystemComponent *NewParticleSystemComponent = Cast<UParticleSystemComponent>(Tmp))
		{
			if (UStaticMesh *NewMesh = MeshUtils::ParticleSystemCompnentToStaticMesh(NewParticleSystemComponent))
			{
				Transform = NewParticleSystemComponent->GetComponentTransform();
				return NewMesh;
			}		
		}
		else if (USkeletalMeshComponent *NewSkeletalMeshComponent = Cast<USkeletalMeshComponent>(Tmp))
		{
			Transform = NewSkeletalMeshComponent->GetComponentTransform();
			NewSkeletalMeshComponent->SetRelativeTransform(FTransform::Identity);
			NewSkeletalMeshComponent->SetWorldTransform(FTransform::Identity);
			NewSkeletalMeshComponent->SetRelativeRotation(Transform.GetRotation());

			if (UStaticMesh *NewMesh = DOLL_MESH_POOL_MANAGE_MACRO()->GetStaticMesh(MeshID))
			{
				return NewMesh;
			}
			else
			{
				if (UStaticMesh *NewMesh = MeshUtils::SkeletalMeshComponentToStaticMesh(NewSkeletalMeshComponent))
				{
					DOLL_MESH_POOL_MANAGE_MACRO()->Add(MeshID, NewMesh);
					return NewMesh;
				}
			}
		}
	}

	return NULL;
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif