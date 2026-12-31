#pragma once

#include "CoreMinimal.h"
#include "Data/Core/DataCore.h"
#include "Data/SkillData.h"
#include "CharacterData.generated.h"


USTRUCT(BlueprintType)
struct FCharacterData : public FDataCore
{
	GENERATED_USTRUCT_BODY()

	typedef FDataCore Super;
public:
	FCharacterData();

	virtual void Init() override;

	//资源
	//////////////////////////////////////////////////////////////////////////
	//角色蓝图实例
	UPROPERTY(EditDefaultsOnly, Category = "Table")
		TSoftClassPtr<class ARuleOfTheCharacter> CharacterBlueprintKey;

	//角色图片
	UPROPERTY(EditDefaultsOnly, Category = "Table")
		TSoftObjectPtr<class UTexture2D> Icon;

	//属性
	////////////////////////////////////////////////////////
	//等级
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Attribute")
	int32 Lv;

	//最大生命值
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float MaxHealth;

	//生命值
	UPROPERTY()
	float Health;

	//基础攻击
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float PhysicalAttack;

	//护甲
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float Armor;

	//移动速度
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float WalkSpeed;

	//最大经验值
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float MaxEmpircalValue;

	UPROPERTY()
	float EmpircalValue;

	//CD
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float CD;

	//攻击速度
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float AttackSpeed;

	//如果是塔 则代表花费多少金币可以建造
	//如果是怪物 代表消灭它可以获取多少金币
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	float Glod;

	//角色简介
	UPROPERTY(EditDefaultsOnly, Category = "Character Attribute")
	FText Introduction;

	//增益
	//////////////////////////////////////////////////////////////////////////
	//添加金币
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddGlod;

	//添加生命值
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddHealth;

	//添加攻击力
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddPhysicalAttack;

	//添加护甲
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddArmor;

	//添加经验值
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddEmpiricalValue;

	//添加攻击速度
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float AddAttackSpeed;

	//自动恢复生命值
	UPROPERTY(EditDefaultsOnly, Category = "Character Profit")
	float RestoreHealth;

	UPROPERTY()
	TEnumAsByte<ETeam> Team;

	// A built tower can reuse the same template as the keep.
	UPROPERTY(SaveGame)
	bool bIsMainTower = false;

	UPROPERTY()
	FVector Location;

	UPROPERTY()
	FRotator Rotator;

	//技能
	//////////////////////////////////////////////////////////////////////////
	//角色拥有的实体技能数据
	UPROPERTY()
	TArray<FSkillData> CharacterSkill;

	//动态技能 这个是别人添加到我们这边技能
	UPROPERTY()
	TMap<FGuid,FSkillData> AdditionalSkillData;
public:
	float GetEPPercent() const;

	void UpdateHealth();

	bool UpdateEP(float InExp);

	void UpdateLevel();

public:
	float GetMaxHealth() const;
	float GetAttack() const;
	float GetArmor() const;
	float GetCD() const;
	float GetAttackSpeed()const;
	float GetWalkSpeed()const;
};