# Aegis 战斗系统设计

一座工事有三个关键时刻。购买时支付金币，备好时增加库存，部署成功后才参与战斗。金钱、时间和位置分别影响玩家的决策，这三种状态也由不同的代码处理。

## 从购买到部署

| 玩家操作 | 状态变化 | 实现 |
| --- | --- | --- |
| 点击工事 | 金币足够时扣款，并将该类型的待建数量加一。重复购买同类工事进入队列。 | [PlayerState](../Source/StoneDefence/Core/GameCore/TowersDefencePlayerState.cpp) |
| 等待建造 | 每个槽位独立计时。完成一座后，待建数量减一，可用数量加一。队列中还有工事时继续计时。 | [GameMode](../Source/StoneDefence/StoneDefenceGameMode.cpp) 的 `UpdateInventory` |
| 按住 Q | 根据所选工事生成预览，支持静态网格和骨骼网格参考姿势。 | [SpawnTowersDoll](../Source/StoneDefence/StoneDefenceUtils.cpp) |
| 移动鼠标 | 射线命中建造区域后，根据区域长轴选取墙顶中线上的最近格点，排除已占用位置。 | [UpdateBuildPreview](../Source/StoneDefence/Core/GameCore/TowersDefencePlayerController.cpp) |
| 松开 Q | 预览有效且成功生成塔时扣除一座库存。取消和生成失败均保留库存。 | [建造栏](../Source/StoneDefence/UI/GameUI/UMG/Inventory/UI_Inventory.cpp) |

### 墙顶吸附

每段墙用一个长方体标出可建造区域。假设长轴为 X，鼠标命中点与区域中心沿 X 轴正方向相距 270 个引擎单位。格距是 250，最近的候选位置就在中心沿 X 轴正方向一格。Y 坐标取墙体中线，高度取区域顶面，命中侧墙也能得到相同的落点。

沿长轴取点时，两端各预留 90 个单位。候选位置与已有塔的水平距离小于 200 个单位时，预览隐藏。松开 Q 会取消部署，玩家可以重新选择位置。

[小地图](../Source/StoneDefence/UI/GameUI/UMG/UI_MiniMapSystem.cpp)用相同的建造区域绘制城墙轮廓，按角色 GUID 复用标记。主塔显示为盾，其他工事显示为菱形，敌人为倒三角。这样即使玩家也建造了守誓晶碑，仍能认出开局主塔。

## 从索敌到命中

攻击动画控制出手时机，弹道蓝图决定攻击如何抵达目标，角色接收伤害并处理死亡和奖励。当前四组动画与弹道的对应关系如下。

| 角色 | 攻击动画 | 弹道蓝图 |
| --- | --- | --- |
| 守誓晶碑 | `Towers_Alice_Attack` | `AliceBullet` |
| 双生法球 | `Ball_Attack` | `Ball_Line` |
| 城防火炮 | `CannonOpenFire` | `Cannon_Bullet` |
| 腐化幽影 | `MonsterHellType_Attack` | `LittleMonster1_Bullet` |

### 一次火炮攻击

1. [防御塔控制器](../Source/StoneDefence/Character/AIController/TowersAIController.cpp)每半秒刷新附近的候选敌人。当前目标失效时，优先选择最近的存活敌人。
2. `CannonOpenFire` 播放到发射帧时，[动画通知](../Source/StoneDefence/Character/Anim/AnimNotify/AnimNotify_SpawnBullet.cpp)读取 `BulletClass` 和发射插槽。默认插槽为 `OpenFire`，找不到时尝试角色的开火点。
3. [炮弹蓝图](../Content/Character/Towers/Cannon/BP/Cannon_Bullet.uasset)引用的 [CannonBulletMat](../Content/Character/Towers/Cannon/Mesh/CannonBulletMat.uasset) 是炮弹的静态网格。[弹道基类](../Source/StoneDefence/Bullet/RuleOfTheBullet.cpp)负责轨迹、碰撞与技能请求。
4. [角色的 TakeDamage](../Source/StoneDefence/Character/Core/RuleOfTheCharacter.cpp)处理属性变化。敌人死亡时更新击退数与金币，我方工事被毁时更新损毁数。

调整骨架或动画后，先看塔能否转向，再逐帧检查发射通知、插槽位置和弹道。最后观察目标血量与击退计数，确认一次击杀只结算一次。

## 技能计时

同一个字段 `CDTime` 在两类技能中的含义不同。界面显示进度时，需要先明确它代表剩余时间还是已经过的时间。

| 类型 | 计时方式 | 关键位置 |
| --- | --- | --- |
| 玩家主动技能 | 校验剩余次数和冷却，释放时扣次数并重新开始倒计时。 | [技能栏](../Source/StoneDefence/UI/GameUI/UMG/Skill/UI_SkillSlot.cpp)、`UsePlayerSkill`、`UpdatePlayerSkill` |
| 角色主技能 | 逐帧累加经过时间，达到配置的 CD 后处理技能状态。 | `UpdateSkill` 中的 `CharacterSkill` |
| 附加效果 | 独立维护持续时间。周期效果按秒触发更新，过期后移除。 | `AdditionalSkillData`、[技能数据](../Source/StoneDefence/Data/SkillData.cpp) |

## 四波敌人与胜负判定

[对局数据](../Source/StoneDefence/Data/GameData.cpp)把 20 个敌人随机分到四波，每波至少一个。每次成功生成敌人后，当前波的待出击数减一。新敌人的等级以存活防御塔平均等级的整数部分为起点，我方平均攻击或护甲高于敌方时，每满足一项增加一级。

「待出击」只统计尚未入场的敌人。最后一名敌人出现后，战斗继续，直到场上没有活敌人。倒计时耗尽或所有防御塔被摧毁时判负，失败条件优先。

[查看两局实测与存档检查](UE5/Build.md) · [美术资产清单](AegisArtChecklist.md) · [返回项目首页](../README.md)
