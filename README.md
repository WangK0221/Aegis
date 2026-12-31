# Aegis · 石堡守夜

**Unreal Engine 5.9.0 · C++ / 蓝图 · Windows 64 位 · 开发中的塔防原型**

最后一座石堡立在花岗岩断崖上。城心的圣徽 Aegis 护不住整个世界，只能让脚下这一小块石头暂时不裂。

腐化沿岩缝涌上来时，你要决定先把金币花在哪座工事上。下单后要等工事备好，才能把它放到战场。手里留一座随时能落地的塔，还是趁早把它摆到前线，是每一波来袭前要做的选择。

| <img src="Content/Aegis/Towers/Alice/T_Icon.png" width="96" alt="守誓晶碑"> | <img src="Content/Aegis/Towers/Cannon/T_Icon.png" width="96" alt="城防火炮"> | <img src="Content/Aegis/Towers/Ball/T_Icon.png" width="96" alt="双生法球"> |
| :---: | :---: | :---: |
| 守誓晶碑 | 城防火炮 | 双生法球 |

## 先放下第一座塔

在编辑器中打开 `TestMap`，点击 **Play**。左侧是建造栏，底部是技能栏，右下角的金色盾徽标出主塔位置。

1. **备塔**。金币会随时间增加。攒够后点击左侧的工事图标，扣除金币并开始建造。再次购买同类工事会排队。
2. **选址**。等图标显示有可用数量，把鼠标移到该图标上，按住 **Q**，再把鼠标移到战场上查看预览。
3. **落塔**。在目标位置松开 **Q**。放置成功后可用数量减一，防御塔会自动索敌。用滚轮缩放视角，数字键 **1–9、0** 对应底部技能栏。

当前规则下，所有防御塔被摧毁或倒计时归零都会判负。“守到黎明”的胜利结算仍在开发中。

![战斗原型实机画面，左侧为三种工事，中央为主塔，右下为小地图](Docs/UE5/Battle.png)

*UE 5.8.4 迁移时的实机截图。场景仍在用灰盒验证玩法，部分界面保留了教学工程的占位文字。* [查看同期大厅截图](Docs/UE5/Hall.png)

## 从源码运行

准备好 **Unreal Engine 5.9.0**、Visual Studio 的 **使用 C++ 的游戏开发** 工作负载和 Windows SDK。仓库包含项目源码、插件和资产，首次运行需要编译。

1. 在仓库根目录右键 `Aegis.uproject`，选择 **Generate Visual Studio project files**。
2. 打开生成的 `Aegis.sln`，选择 **Development Editor** 和 **Win64**，生成 **Aegis** 项目。
3. 打开 `Aegis.uproject`。编辑器默认载入战斗地图。想从大厅开始，可以在内容浏览器中打开 `Content/Map/HallMap` 再点击 **Play**。

| 地图 | 用途 |
| --- | --- |
| `HallMap` | 打包版的默认入口，包含开始游戏、存档和设置 |
| `SelectMap` | 关卡选择 |
| `TestMap` | 直接测试建造、刷怪、战斗和小地图 |

**已验证**　UE 5.9.0 编辑器编译、蓝图编译、资源烘焙和 Windows Development 打包均通过。三张地图已分别在打包版中启动并正常退出。跨地图连续游玩、完整建造流程和存档回读仍待验收。构建命令和已知警告见[迁移记录](Docs/UE5/Migration.md)。

## 从哪里读代码

工程从 UE 4.24 的塔防学习项目演进而来。现有蓝图仍引用 `/Script/StoneDefence`，所以游戏模块保留了原名。想了解一次操作怎样影响战局，可以从下面三处入手。

- **一座塔从购买到落地**　[PlayerState](Source/StoneDefence/Core/GameCore/TowersDefencePlayerState.cpp) 检查金币并记录排队数量，[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 推进冷却，把排队数量转为可用数量。[建造栏](Source/StoneDefence/UI/GameUI/UMG/Inventory/UI_Inventory.cpp) 负责预览和放置，[PlayerController](Source/StoneDefence/Core/GameCore/TowersDefencePlayerController.cpp) 用鼠标射线更新预览位置。
- **下一波敌人有多强**　[对局数据](Source/StoneDefence/Data/GameData.cpp) 把敌人总数分配到各波。[GameMode](Source/StoneDefence/StoneDefenceGameMode.cpp) 中的 `GetMonsterLevel` 以场上防御塔的平均等级为基础，再比较双方的平均攻击和护甲，计算新敌人的等级。
- **防御塔何时换目标**　[防御塔 AI](Source/StoneDefence/Character/AIController/TowersAIController.cpp) 每半秒刷新一次附近的敌人列表，当前目标失效后再选择目标。调整塔和怪物的基础配置，可从[游戏数据表](Content/GameData)里的 `TowersData` 和 `MonsterData` 入手。

## 石堡的视觉方向

墨青石构成城墙和地面，青玉标记己方，暗血色标记腐化，旧金留给圣徽和交互边缘。第一批接入的 14 张 PNG 由 [AegisArt](Source/StoneDefence/UI/AegisArt.cpp) 在运行时加载，打包清单在 [StoneDefence.Build.cs](Source/StoneDefence/StoneDefence.Build.cs)。

[世界设定](Docs/Setting.md) · [美术规范](Docs/AegisArtStyle.md) · [换皮进度与验收清单](Docs/AegisArtChecklist.md)

美术文档保留了早期 UE 4.24 阶段的记录。当前引擎版本以 [Aegis.uproject](Aegis.uproject) 为准。
