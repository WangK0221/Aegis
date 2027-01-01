# Aegis 构建与实测记录

**Unreal Engine 5.9.0 · Win64 Development**

## 启动演示

- **完整流程**　打包后运行 `Saved/StagedBuilds/Windows/Aegis.exe`。在大厅点击「开始守夜」，选择「北境石堡」并进入战场。复制运行包时保留整个 `Windows` 目录。
- **直接进入战斗**　编辑器打开 [Aegis.uproject](../../Aegis.uproject) 后默认加载 `TestMap`。点击 Play 即可测试。需要查看大厅时打开 `HallMap`。
- **地图与模块**　[地图配置](../../Config/DefaultEngine.ini)指定入口，打包包含 `HallMap`、`SelectMap`、`TestMap`。游戏模块为 `StoneDefence`，蓝图引用路径为 `/Script/StoneDefence`。

## 从命令行构建

在项目根目录运行 PowerShell。将第一行改为本机 UE 5.9 的 Engine 目录，分别执行编辑器编译、蓝图检查、烘焙与打包。

~~~powershell
$engine = 'C:\Program Files\Epic Games\UE_5.9\Engine'
$project = (Resolve-Path .\Aegis.uproject).Path
& "$engine\Build\BatchFiles\Build.bat" AegisEditor Win64 Development "-Project=$project" -WaitMutex
& "$engine\Binaries\Win64\UnrealEditor-Cmd.exe" $project -run=CompileAllBlueprints -ProjectOnly -unattended -nullrhi -nosound -nop4
& "$engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$project" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -unattended
~~~

## 验证范围

| 项目 | 结果 |
| --- | --- |
| 编译与打包 | AegisEditor、Win64 Development、Cook 和 Stage 通过。蓝图检查为 0 个错误、0 个警告、0 个加载失败。 |
| 独立启动 | 三张地图分别加载并正常退出。 |
| 连续游玩 | 临时自动化脚本在打包版中触发按钮和屏幕射线，覆盖大厅、选关、暂停与继续、购买、备塔、落塔、胜负结算及返回大厅。 |
| 待验证 | 完整键鼠操作、三种工事的组合布局、不同分辨率下的界面和存档回读。 |

### 同样的预算，两种部署结果

两局开场都购买一座守誓晶碑，战斗由游戏 AI 执行。测试用于验证库存消耗、自动攻击和胜负判定。每波的敌人数量存在随机性，两局数据不足以比较布局胜率。

| 晶碑就绪后的操作 | 击退 | 损毁 | 结算 |
| --- | ---: | ---: | --- |
| 留在建造栏 | 17 / 20 | 1 座 | 防线失守 |
| [放上左侧城墙](Battle59.png) | 20 / 20 | 0 座 | [守夜成功](Victory59.png) |

### 存档一致性

- [存档界面](../../Plugins/SimpleArchives/Source/SimpleArchives/Private/UI_ArchivesSystem.cpp)读取时走 `OpenLevel`。[GameInstance](../../Source/StoneDefence/Core/GameCore/TowersDefenceGameInstance.cpp)记录槽号与读档标志，进入关卡后由 `GetSave` 加载数据，`GameMode` 根据存档重建角色。
- [GameState](../../Source/StoneDefence/Core/GameCore/TowersDefenceGameState.cpp)写入槽位索引 `SlotList` 和对局数据 `SaveSlot_N`，玩家数据另存入 `PlayerData_N`。当前 `SaveGameData` 会用后一次写入结果覆盖前一次结果，界面提示成功仍可能漏报部分写入失败。
- **建议用空槽测试**　放置一座塔，再购买一座尚未备好的塔。记录金币、队列、塔的位置与血量、剩余敌人数和技能冷却。保存后退出游戏，从大厅重新读档，核对缩略图与各项状态，再继续打完本局。此项尚未验收。

## 已知限制

- 项目使用 Cascade 粒子和 ApexDestruction 破碎组件。构建时 `UDestructibleComponent` 会触发弃用警告。枚举重定向 `BULLET_EFFECTS` 到 `BULLET_NONE` 的特效表现仍需复核。
- 本次环境记录到 Fab 的 ToolsetRegistry 依赖声明警告和 CsvProfilerToolset 注册失败。上述测试未因这些警告中断。
- [CallUpdateAllClient](../../Source/StoneDefence/StoneDefenceUtils.cpp) 遍历当前世界的控制器并调用回调。演示按单机流程验证，未覆盖多人网络同步。

[战斗系统设计](../Combat.md) · [返回项目首页](../../README.md)
