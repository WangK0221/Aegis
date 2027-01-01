# Aegis · 石堡守夜

**个人作品 · 俯视角塔防**　·　Unreal Engine 5.9.0　·　C++ / 蓝图　·　Windows x64

北境石堡的钟声响了。你有一座主塔、三种工事，要在圣徽的力量耗尽前击退四波腐化幽影。

**先备塔，再选址。** 开局的 340 金正好能买一座守誓晶碑，也够买三门火炮和一组双生法球。你可以提前备好工事，等看清敌人的来路，再决定把火力集中在主塔旁，还是分守几段城墙。

![北境石堡实机战斗，左侧墙顶的守誓晶碑与中央主塔共同迎击右侧的腐化幽影](Docs/UE5/Battle59.png)

| [![石堡守夜大厅](Docs/UE5/Hall59.png)](Docs/UE5/Hall59.png) | [![北境石堡选关界面](Docs/UE5/Select59.png)](Docs/UE5/Select59.png) | [![击退 20 个敌人后的胜利结算](Docs/UE5/Victory59.png)](Docs/UE5/Victory59.png) |
| :---: | :---: | :---: |
| 大厅 | 选关 | 守夜成功 |

## 北境石堡 · 第一夜

从大厅点击 **开始守夜 → 进入战场**。金币随时间增长，击退敌人也能获得金币。

| <img src="Content/Aegis/Towers/Alice/T_Icon.png" width="80" alt="守誓晶碑"> | <img src="Content/Aegis/Towers/Cannon/T_Icon.png" width="80" alt="城防火炮"> | <img src="Content/Aegis/Towers/Ball/T_Icon.png" width="80" alt="双生法球"> |
| :---: | :---: | :---: |
| **守誓晶碑** · 340 金 | **城防火炮** · 80 金 | **双生法球** · 100 金 |

1. **备塔**　点击左下角的工事图标，等待 3–8 秒。同类工事按购买顺序排队。
2. **选址**　工事就绪后，将鼠标悬停在图标上，按住 <kbd>Q</kbd> 移向城墙。预览会吸附到墙顶空位。小地图上的灰青色长条就是城墙。
3. **落塔**　看到预览后松开 <kbd>Q</kbd>，防御塔开始自动索敌。移到空地，等预览消失后再松手即可取消，工事保留在建造栏。

滚轮缩放视角，右上角齿轮暂停游戏。四波共 **20 个敌人**。右上角的「待出击」归零后，还要消灭场上的残敌才能获胜。所有防御塔被摧毁或倒计时归零时，防线失守。

## 设计取舍

**备塔时机。** 我把[开局预算](Source/StoneDefence/Data/Save/PlayerSaveData.cpp)设为最贵工事的价格，让玩家开局就能任选一种塔。同类工事依次建造，不同工事可以同时准备。选三门火炮就要等三次倒计时，先备一门火炮和一组法球则能同时推进两条队列。

**墙顶选址。** 从俯视角瞄准城垛时，射线有时会先命中侧墙。我把落点约束到墙顶中线，让预览沿墙逐格吸附。松开按键前，玩家就能看清塔最终会立在哪里。

## 技术实现

| 机制 | 实现入口 |
| --- | --- |
| 购买与排队 | [PlayerState](Source/StoneDefence/Core/GameCore/TowersDefencePlayerState.cpp) 校验金币并扣款，[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 的 `UpdateInventory` 逐项推进建造倒计时。 |
| 墙顶吸附 | [PlayerController](Source/StoneDefence/Core/GameCore/TowersDefencePlayerController.cpp) 的 `UpdateBuildPreview` 将鼠标射线命中点投到墙顶中线，按固定间距取点并检查占用。[建造栏](Source/StoneDefence/UI/GameUI/UMG/Inventory/UI_Inventory.cpp) 只在生成防御塔成功后扣除库存。 |
| 自动索敌 | [防御塔 AI](Source/StoneDefence/Character/AIController/TowersAIController.cpp) 每半秒刷新附近的敌人列表。当前目标失效后，优先选择最近的敌人。 |
| 波次与难度 | [GameData](Source/StoneDefence/Data/GameData.cpp) 分配四波敌人。[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 的 `GetMonsterLevel` 以存活防御塔的平均等级为基础，根据双方平均攻击和护甲调整新敌人的等级。 |
| 界面美术 | [AegisArt](Source/StoneDefence/UI/AegisArt.cpp) 按需加载并缓存纹理，[构建清单](Source/StoneDefence/StoneDefence.Build.cs) 将 30 张 PNG 随游戏打包。城墙和地砖使用[石堡材质](Content/Aegis/World)。 |

[战斗系统设计](Docs/Combat.md) · [游戏数据表](Content/GameData) · [世界设定](Docs/Setting.md) · [视觉设计](Docs/AegisArtStyle.md) · [美术资产清单](Docs/AegisArtChecklist.md)

## 从源码运行

安装 **Unreal Engine 5.9.0** 和 **Visual Studio**。在 Visual Studio Installer 中勾选「使用 C++ 的游戏开发」，并确认已安装 MSVC x64 编译工具和 Windows SDK。

1. 右键 [`Aegis.uproject`](Aegis.uproject)，选择 **Generate Visual Studio project files**。
2. 打开生成的 `Aegis.sln`，选择 **Development Editor / Win64**，生成 **Aegis** 项目。
3. 打开 `Aegis.uproject`。编辑器默认载入 `TestMap`，点击 **Play** 直接进入战斗。

在编辑器中体验完整流程，可打开 [`Content/Map`](Content/Map) 下的 `HallMap` 后点击 **Play**。Windows 打包版默认进入大厅。

**演示范围**　当前开放「北境石堡」一关，包含三种工事、四波共 20 个敌人和两种结算。Win64 Development 打包和两局自动化对战测试已通过。完整键鼠操作与存档回读仍待验证。详见[构建与实测记录](Docs/UE5/Build.md)。
