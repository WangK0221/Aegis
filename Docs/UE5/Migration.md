# Aegis 引擎迁移记录

正式工作目录为 D:\Project\Aegis。请在此目录使用 Diversion。旧工作副本无需保留。

| 版本 | Diversion 记录 | 用途 |
|---|---|---|
| 4.24 | dv.commit.7 | 查阅原始工程 |
| 5.8.4 | dv.commit.8 | 可回溯的迁移基线 |
| 5.9.0 | main | 当前开发版本 |

UE 5.9 将旧粒子接口拆到 Cascade 插件。工程显式启用 Cascade，游戏模块依赖 CascadeRuntime。继续保留 StoneDefence 模块名，以兼容现有蓝图。下方截图和初次迁移验收记录来自 5.8.4，构建命令已更新至 5.9。

## UE 5.9.0 验证

AegisEditor 和 Win64 Development 构建通过。蓝图编译及 Cook 均为 0 错误、0 警告。使用独立运行包分别加载 HallMap、SelectMap、TestMap，三个进程均正常退出。未验证跨关卡交互和存档回读。

构建时引擎 Fab 插件报告 ToolsetRegistry 依赖声明警告，运行时 CsvProfilerToolset 注册失败。旧破碎组件仍依赖已弃用的 ApexDestruction。验证日志在本机 Saved/MigrationLogs/UE59。

## UE 5.8.4 初次迁移

## 打开和运行

- 编辑器打开根目录的 Aegis.uproject，默认载入 TestMap。Windows 独立运行入口是 Saved/StagedBuilds/Windows/Aegis.exe，默认进入 HallMap。复制运行版时保留整个 Windows 目录。
- Visual Studio 打开 Aegis.sln，选择 Development Editor 和 Win64。引擎位于 D:\Development\UE_5.9。
- 正式工程位于 D:\Project\Aegis。UE 4.24 版本保留在 Diversion 的 dv.commit.7，UE5 使用独立 ProjectID。
- 保留 /Script/StoneDefence 和 /Game 下的路径，以兼容蓝图继承、数据表结构和资源引用。

## 迁移内容

| 范围 | 处理 |
|---|---|
| C++ 与 7 个 Simple 插件 | 更新构建目标、头文件、软引用、动画通知、音频、存档缩略图及 UMG 接口。设置插件使用真实类路径，命令行模式跳过 Slate 声音初始化。 |
| 战斗 | 角色和技能构造时填充默认值。索敌比较距离平方。旧 BULLET_EFFECTS 重定向到 BULLET_NONE，需复核特效技能表现。 |
| 建造 | 预览使用静态网格或骨骼参考姿势，移除 RawMesh 运行时构建和旧缓存。 |
| 配置 | GameInstance 持有配置蓝图类引用，摄像机和小地图读取类默认对象，打包时可发现依赖。 |
| 关卡 | 重存两份 AI 控制器蓝图，重建 TestMap 导航，调整出生镜头，主光和天光改为可移动。 |
| 美术 | 保留 80 张 PNG，14 张通过 UFS 随包发布，仍由 AegisArt 运行时加载。 |
| 清理 | Legacy 保存不参与构建的旧缓存、全局管理器和未找到外部引用的 SkillSlot_BP。保留 PlayerSkillSlot_BP。 |
| 打包 | 明确列出三张地图。当前使用文件系统保存 Cook 输出，以避免本机 Zen 在 Stage 时连接失败。 |

## 验证

编译 AegisEditor 和 Aegis Win64 Development 成功。CompileAllBlueprints 报告 0 错误、0 警告、0 加载失败。最终 Cook 报告 0 错误、0 警告。BuildCookRun 成功。

打包版分别加载 HallMap、SelectMap、TestMap 并在固定步长测试后正常退出。另用图形模式检查了[大厅](Hall.png)和[战斗开场](Battle.png)。日志在 Saved/MigrationLogs，最终结果见 finalbp.log、package.log 和各地图同名日志。早期排错日志也保留在该目录。

## 后续验收

1. 从大厅连续进入战斗，验证三类塔的拖放、消耗、冷却、技能命中、结算与存档重载。分地图启动测试未覆盖这条交互流程。
2. 排查退出战斗地图时的 CrowdFollowing 警告。完整编辑器运行期间还记录过引擎自测 Condition failed，命令行蓝图检查和 Cook 没有复现。
3. 清理测试场景中的碰撞框、Print:Error 和 Text Block 占位，重做大厅布局、小地图底图和正式关卡。
4. 保留 ApexDestruction 兼容旧蓝图，后续评估替换。输入已指定 Enhanced Input 类，操作仍沿用旧映射。GAS、Niagara、数据资产和性能基准尚待实施。

## 复现构建

在项目根目录运行 PowerShell 命令。

~~~powershell
$engine = 'D:\Development\UE_5.9\Engine'
$project = (Resolve-Path .\Aegis.uproject).Path
& "$engine\Build\BatchFiles\Build.bat" AegisEditor Win64 Development "-Project=$project" -WaitMutex
& "$engine\Binaries\Win64\UnrealEditor-Cmd.exe" $project -run=CompileAllBlueprints -ProjectOnly -unattended -nullrhi -nosound -nop4
& "$engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$project" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -unattended
~~~
