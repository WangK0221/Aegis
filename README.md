# Aegis · 石堡守夜

**俯视角塔防原型**　·　Unreal Engine 5.9.0　·　C++ / 蓝图　·　Windows x64

北境石堡入夜，四波腐化幽影正在逼近。开局只有 **340 金**。是把钱全部花在一座守誓晶碑上，还是买三门火炮和一组双生法球，分守几段城墙？

![北境石堡实机战斗，左侧墙顶的守誓晶碑与中央主塔共同迎击右侧的腐化幽影](Docs/UE5/Battle59.png)

| [![石堡守夜大厅](Docs/UE5/Hall59.png)](Docs/UE5/Hall59.png) | [![北境石堡选关界面](Docs/UE5/Select59.png)](Docs/UE5/Select59.png) | [![击退 20 个敌人后的胜利结算](Docs/UE5/Victory59.png)](Docs/UE5/Victory59.png) |
| :---: | :---: | :---: |
| 大厅 | 选关 | 守夜成功 |

## 第一夜怎么守

**先备塔，再选址。** 你可以在敌人出现前就开始建造，等看清来路再把备好的塔放上城墙。金币会随时间增长，击退敌人也有奖励。

| <img src="Content/Aegis/Towers/Alice/T_Icon.png" width="80" alt="守誓晶碑"> | <img src="Content/Aegis/Towers/Cannon/T_Icon.png" width="80" alt="城防火炮"> | <img src="Content/Aegis/Towers/Ball/T_Icon.png" width="80" alt="双生法球"> |
| :---: | :---: | :---: |
| **守誓晶碑** · 340 金 | **城防火炮** · 80 金 | **双生法球** · 100 金 |

1. **备塔**　点击左下角的工事图标，等待 3–8 秒。同类工事按购买顺序排队。
2. **选址**　工事就绪后，将鼠标悬停在图标上，按住 <kbd>Q</kbd> 移向城墙。预览会吸附到墙顶空位。小地图上的灰青色长条就是城墙。
3. **落塔**　看到预览后松开 <kbd>Q</kbd>，防御塔开始自动索敌。想保留工事，就把鼠标移到空地，等预览消失再松手。

滚轮缩放视角，右上角齿轮暂停游戏。四波共 **20 个敌人**。右上角的「待出击」归零后，还要消灭场上的残敌才能获胜。所有防御塔被摧毁或倒计时归零时，防线失守。

## 从源码运行

安装 **Unreal Engine 5.9.0** 和 **Visual Studio**。在 Visual Studio Installer 中勾选「使用 C++ 的游戏开发」，并确认已安装 MSVC x64 编译工具和 Windows SDK。

1. 右键 [`Aegis.uproject`](Aegis.uproject)，选择 **Generate Visual Studio project files**。
2. 打开生成的 `Aegis.sln`，选择 **Development Editor / Win64**，生成 **Aegis** 项目。
3. 打开 `Aegis.uproject`。编辑器默认载入 `TestMap`，点击 **Play** 直接进入战斗。

想体验完整流程，在内容浏览器中打开 [`Content/Map`](Content/Map) 下的 `HallMap`，点击 **Play → 开始守夜 → 进入战场**。Windows 打包版默认从大厅开始。

## 一座塔怎样改变战局

Aegis 是我从 UE 4.24 塔防学习工程发展起来的个人项目。迁移到 UE 5.9 后，我重新设计了建造节奏和墙顶选址逻辑，补齐了胜负结算。为了兼容已有蓝图，C++ 模块沿用 `StoneDefence` 这个名字。

### 第一座塔要等多久

旧配置下，守誓晶碑要等 100 秒才能备好。一次实测中，主塔只守了约 86 秒。我在[新局初始化代码](Source/StoneDefence/Data/Save/PlayerSaveData.cpp)里把起始金币设为最贵工事的价格，并将备塔时间限制在 3–8 秒。

下面两局都在 Windows Development 打包版中运行，开局都买了一座晶碑。测试脚本触发界面操作，战斗由游戏 AI 执行。

| 晶碑就绪后的操作 | 击退 | 损毁 | 结算 |
| --- | ---: | ---: | --- |
| 留在建造栏 | 17 / 20 | 1 座 | 防线失守 |
| 放上左侧城墙 | 20 / 20 | 0 座 | [守夜成功](Docs/UE5/Victory59.png) |

这两局用于检查建造与结算流程。每波数量会随机分配，单次结果不能代表某种布局的胜率。

### 从哪里读代码

| 机制 | 实现入口 |
| --- | --- |
| 购买与排队 | [PlayerState](Source/StoneDefence/Core/GameCore/TowersDefencePlayerState.cpp) 校验金币并扣款，[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 的 `UpdateInventory` 逐项推进建造倒计时。 |
| 墙顶吸附 | [PlayerController](Source/StoneDefence/Core/GameCore/TowersDefencePlayerController.cpp) 的 `UpdateBuildPreview` 将鼠标射线命中点投到墙顶中线，按固定间距取点并检查占用。[建造栏](Source/StoneDefence/UI/GameUI/UMG/Inventory/UI_Inventory.cpp) 只在生成防御塔成功后扣除库存。 |
| 自动索敌 | [防御塔 AI](Source/StoneDefence/Character/AIController/TowersAIController.cpp) 每半秒刷新附近的敌人列表。当前目标失效后，优先选择最近的敌人。 |
| 波次与难度 | [GameData](Source/StoneDefence/Data/GameData.cpp) 分配四波敌人。[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 的 `GetMonsterLevel` 以存活防御塔的平均等级为基础，根据双方平均攻击和护甲调整新敌人的等级。 |
| 界面美术 | [AegisArt](Source/StoneDefence/UI/AegisArt.cpp) 按需加载并缓存纹理，[构建清单](Source/StoneDefence/StoneDefence.Build.cs) 将 30 张 PNG 随游戏打包。城墙和地砖使用[石堡材质](Content/Aegis/World)。 |

## 当前进度

可玩关卡为「北境石堡」。编辑器与蓝图编译、资源烘焙和 Win64 Development 打包已通过。自动化实测覆盖大厅、选关、暂停与继续、建造、胜负结算和返回大厅。完整键鼠操作与存档回读仍待验证，防御塔和敌人暂用原工程模型。

[引擎迁移与构建记录](Docs/UE5/Migration.md) · [游戏数据表](Content/GameData) · [世界设定](Docs/Setting.md) · [美术规范](Docs/AegisArtStyle.md) · [美术进度](Docs/AegisArtChecklist.md)
