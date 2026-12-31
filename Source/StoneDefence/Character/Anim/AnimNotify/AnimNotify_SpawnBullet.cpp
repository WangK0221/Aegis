// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify_SpawnBullet.h"
#include "Character/Core/RuleOfTheCharacter.h"
#include "Bullet/RuleOfTheBullet.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/ArrowComponent.h"
#include "StoneDefenceUtils.h"

UAnimNotify_SpawnBullet::UAnimNotify_SpawnBullet()
	:Super()
{

InSocketName = TEXT("OpenFire");
#if WITH_EDITORONLY_DATA
	NotifyColor = FColor(196, 142, 255, 255);
#endif // WITH_EDITORONLY_DATA
}

FString UAnimNotify_SpawnBullet::GetNotifyName_Implementation() const
{
	if (BulletClass)
	{
		return BulletClass->GetName();
	}
	else
	{
		return Super::GetNotifyName_Implementation();
	}
}

void UAnimNotify_SpawnBullet::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
    auto* Character = MeshComp ? Cast<ARuleOfTheCharacter>(MeshComp->GetOwner()) : nullptr;
    if (!Character || !BulletClass || !Character->GetWorld()->IsGameWorld()) return;

    FTransform Muzzle = MeshComp->GetSocketTransform(InSocketName);
    if (!MeshComp->DoesSocketExist(InSocketName) && Character->GetFirePoint())
    {
        Muzzle = Character->GetFirePoint()->GetComponentTransform();
    }
    if (auto* Bullet = StoneDefenceUtils::SpawnBullet(Character->GetWorld(), Character, BulletClass,
        Muzzle.GetLocation(), Muzzle.Rotator()))
    {
        Bullet->SubmissionSkillRequestType = ESubmissionSkillRequestType::MANUAL;
        Bullet->InitSkill();
    }
}
