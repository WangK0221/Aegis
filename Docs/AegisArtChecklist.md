# 长夜之誓 · 美术资产与验收

[大厅](UE5/Hall59.png) · [选关](UE5/Select59.png) · [战斗](UE5/Battle59.png) · [结算](UE5/Victory59.png)

## 运行时使用哪些素材

[美术目录](../Content/Aegis)共有 80 张 PNG，其中 30 张按 [UFS 打包清单](../Source/StoneDefence/StoneDefence.Build.cs)直接随游戏发布。[AegisArt](../Source/StoneDefence/UI/AegisArt.cpp)首次使用时加载图片并以弱引用缓存纹理，展示中的控件持有纹理引用。

[城墙与地砖](../Content/Aegis/World)使用 Unreal 材质资产 `M_KeepWall`、`M_KeepPaving` 和纹理 `T_Stone`，随场景烘焙。下表只统计 PNG 文件，未列入 UFS 的源图仍可用来制作引擎资产。

| 资源目录 | PNG 数量 | 以 PNG 形式打包 |
| --- | ---: | ---: |
| [大厅、盾徽与菜单](../Content/Aegis/UI/Hall) | 19 | 5 |
| [关卡选择](../Content/Aegis/UI/Select) | 8 | 2 |
| [战斗界面、小地图与结算](../Content/Aegis/UI/Game) | 26 | 15 |
| [通用控件](../Content/Aegis/UI/Common) | 7 | 0 |
| [三种工事](../Content/Aegis/Towers) | 3 | 3 |
| [角色技能](../Content/Aegis/Skills/Character) | 4 | 4 |
| [玩家技能](../Content/Aegis/Skills/Player) | 4 | 1 |
| [敌人图标](../Content/Aegis/Monsters) | 3 | 0 |
| [地面贴图](../Content/Aegis/Tiles) | 2 | 0 |
| [粒子精灵](../Content/Aegis/VFX) | 4 | 0 |
| **合计** | **80** | **30** |

## 画面验收

| 场景 | 设计与实现 | 检查方法 |
| --- | --- | --- |
| 大厅与选关 | 盾徽和城墙背景建立场景，按钮文字由 UMG 绘制。 | 查看四个大厅入口及默认、悬停、按下三态，检查文字对齐。进入选关，确认当前仅显示北境石堡。 |
| 建造栏 | 根据蓝图路径选择工事图标，建造栏与拖拽预览共用图标。 | 依次备好三种塔。检查价格、冷却、库存、拖拽图和墙顶预览。 |
| 战斗信息 | 顶栏显示金币、损毁、击退、余时和待出击数。 | 暂停时核对余时，恢复后观察伤害数字是否遮挡血条。 |
| 技能 | 角色图标按弹道类匹配，玩家技能 ID 0 使用圣盾祭礼图标。 | 核对晶碑、火炮、法球与幽影的图标。冷却遮罩不能盖住剩余时间。 |
| 小地图 | 盾形标记主塔，菱形标记普通工事，倒三角标记敌人。 | 再建一座晶碑，确认只有主塔显示盾形。核对镜头移动、敌人死亡、读档后的标记。 |
| 结算 | 胜负使用不同画面，叠加击退、损毁和金币统计。 | 比较两局统计与顶栏，检验返回大厅按钮。 |

## 三维与特效

下面列出仍需验证或完善的内容。改动角色网格时，按[战斗系统设计](Combat.md)复查动画通知、发射插槽和建造预览。

| 验收 | ID | 资产 | 说明 |
|------|----|------|------|
| 待验收 | 3-01 | Alice 材质 / 贴图 | 检查青玉晶心与石翼金边在俯视角下的辨识度 |
| 待验收 | 3-02 | Cannon 材质 / 贴图 | 检查炮管与石座的对比，核对 `CannonMesh` 发射插槽 |
| 待验收 | 3-03 | Ball 材质 / 粒子色 | 两枚青玉法球，保留双球间隔，攻击时连短弧 |
| 待验收 | 3-04 | LittleMonster1 材质 | 检查兜帽、破袍与暗红裂痕的可读性 |
| 待验收 | 3-05 | 子弹 / 开火粒子 | Alice / Cannon / Ball / 怪的 `*Bullet` `*OpenFile` `Thunder`，核对特效颜色、材质与触发帧 |
| 待验收 | 3-06 | HallMap / TestMap 灯光与地表 | 复查城垛轮廓、远端地表与地砖接缝 |
| 待验收 | 3-07 | 建造范围 Mesh 材质 | `Content/CommonMaterial/blockMat` |
| 待验收 | 3-08 | 塔死亡破碎 | `UDestructibleComponent` 的破碎效果和网格隐藏时机需复查 |

## 图像与工程索引

<details>
<summary>查看 80 张源图的实际尺寸与打包状态</summary>

路径相对于 `Content/Aegis/`。尺寸来自 PNG 文件头。打包列中「源图」表示没有单独以 PNG 发布。

| PNG 路径 | 宽 × 高（像素） | 打包 |
| --- | ---: | --- |
| `Monsters/Brute/T_Icon.png` | 512×512 | 源图 |
| `Monsters/LittleMonster1/T_Icon.png` | 512×512 | 源图 |
| `Monsters/Spitter/T_Icon.png` | 512×512 | 源图 |
| `Skills/Character/T_Skill_Alice.png` | 256×256 | UFS |
| `Skills/Character/T_Skill_Ball.png` | 256×256 | UFS |
| `Skills/Character/T_Skill_Cannon.png` | 256×256 | UFS |
| `Skills/Character/T_Skill_Scout.png` | 256×256 | UFS |
| `Skills/Player/T_Skill_Aegis.png` | 256×256 | UFS |
| `Skills/Player/T_Skill_Burst.png` | 256×256 | 源图 |
| `Skills/Player/T_Skill_Frost.png` | 256×256 | 源图 |
| `Skills/Player/T_Skill_Mend.png` | 256×256 | 源图 |
| `Tiles/T_Corruption.png` | 512×512 | 源图 |
| `Tiles/T_Stone.png` | 512×512 | 源图 |
| `Towers/Alice/T_Icon.png` | 512×512 | UFS |
| `Towers/Ball/T_Icon.png` | 512×512 | UFS |
| `Towers/Cannon/T_Icon.png` | 512×512 | UFS |
| `UI/Common/T_Check_Off.png` | 128×128 | 源图 |
| `UI/Common/T_Check_On.png` | 128×128 | 源图 |
| `UI/Common/T_Ico_Close.png` | 128×128 | 源图 |
| `UI/Common/T_Popup.png` | 1024×1024 | 源图 |
| `UI/Common/T_PopupBtn_Hor.png` | 512×128 | 源图 |
| `UI/Common/T_PopupBtn_Nor.png` | 512×128 | 源图 |
| `UI/Common/T_PopupBtn_Press.png` | 512×128 | 源图 |
| `UI/Game/T_BuildRange.png` | 512×512 | 源图 |
| `UI/Game/T_CDOverlay.png` | 256×256 | 源图 |
| `UI/Game/T_Defeat.png` | 1920×1080 | UFS |
| `UI/Game/T_DragICO.png` | 256×256 | 源图 |
| `UI/Game/T_GameLog.png` | 1024×160 | 源图 |
| `UI/Game/T_GameMenu.png` | 768×1024 | 源图 |
| `UI/Game/T_Gold.png` | 256×256 | UFS |
| `UI/Game/T_HealthFill.png` | 512×32 | UFS |
| `UI/Game/T_HealthFill_Enemy.png` | 512×32 | UFS |
| `UI/Game/T_Ico_Death.png` | 128×128 | UFS |
| `UI/Game/T_Ico_Kill.png` | 128×128 | UFS |
| `UI/Game/T_Ico_Lock.png` | 128×128 | 源图 |
| `UI/Game/T_Ico_Time.png` | 128×128 | UFS |
| `UI/Game/T_InventorySlot.png` | 256×256 | UFS |
| `UI/Game/T_MiniMapFrame.png` | 512×512 | UFS |
| `UI/Game/T_MissionPanel.png` | 1024×256 | 源图 |
| `UI/Game/T_Pip_Keep.png` | 64×64 | UFS |
| `UI/Game/T_Pip_Monster.png` | 64×64 | UFS |
| `UI/Game/T_Pip_Tower.png` | 64×64 | UFS |
| `UI/Game/T_SettingsBtn.png` | 128×128 | UFS |
| `UI/Game/T_SkillSlot.png` | 256×256 | UFS |
| `UI/Game/T_SkillTip.png` | 512×768 | 源图 |
| `UI/Game/T_ToolBar.png` | 1920×160 | 源图 |
| `UI/Game/T_TowerTip.png` | 512×768 | 源图 |
| `UI/Game/T_Victory.png` | 1920×1080 | UFS |
| `UI/Game/T_WaveBar.png` | 1024×48 | 源图 |
| `UI/Hall/T_ArchivesPanel.png` | 1280×720 | 源图 |
| `UI/Hall/T_Btn_Hor.png` | 512×128 | UFS |
| `UI/Hall/T_Btn_Nor.png` | 512×128 | UFS |
| `UI/Hall/T_Btn_Press.png` | 512×128 | UFS |
| `UI/Hall/T_HallBg.png` | 1920×1080 | UFS |
| `UI/Hall/T_Ico_Next.png` | 128×128 | 源图 |
| `UI/Hall/T_Ico_Pause.png` | 128×128 | 源图 |
| `UI/Hall/T_Ico_Play.png` | 128×128 | 源图 |
| `UI/Hall/T_Ico_Prev.png` | 128×128 | 源图 |
| `UI/Hall/T_Mark.png` | 256×256 | UFS |
| `UI/Hall/T_MenuPanel.png` | 1024×1024 | 源图 |
| `UI/Hall/T_Savebar_Hor.png` | 1024×128 | 源图 |
| `UI/Hall/T_Savebar_Nor.png` | 1024×128 | 源图 |
| `UI/Hall/T_Savebar_Press.png` | 1024×128 | 源图 |
| `UI/Hall/T_SettingsPanel.png` | 1280×720 | 源图 |
| `UI/Hall/T_SettingsTab_Off.png` | 256×64 | 源图 |
| `UI/Hall/T_SettingsTab_On.png` | 256×64 | 源图 |
| `UI/Hall/T_TutoriaPanel.png` | 1280×720 | 源图 |
| `UI/Hall/T_TutoriaSlot.png` | 1024×128 | 源图 |
| `UI/Select/T_LevelBtn.png` | 256×256 | 源图 |
| `UI/Select/T_Level_02.png` | 512×512 | 源图 |
| `UI/Select/T_Level_03.png` | 512×512 | 源图 |
| `UI/Select/T_Level_TestMap.png` | 512×512 | UFS |
| `UI/Select/T_Return.png` | 512×128 | 源图 |
| `UI/Select/T_Return_Hor.png` | 512×128 | 源图 |
| `UI/Select/T_Return_Press.png` | 512×128 | 源图 |
| `UI/Select/T_SelectBg.png` | 1920×1080 | UFS |
| `VFX/T_ChipStone.png` | 256×256 | 源图 |
| `VFX/T_PuffBlood.png` | 256×256 | 源图 |
| `VFX/T_SparkGold.png` | 256×256 | 源图 |
| `VFX/T_SparkJade.png` | 256×256 | 源图 |

</details>

<details>
<summary>查看界面控件与数据表绑定</summary>

调整布局时保留 `BindWidget` 对应的控件名。重命名蓝图、表或图片后，需要同步核对类引用、资源路径与打包清单。

| 路径 | 引用入口 |
| --- | --- |
| `/Game/UI/Hall/HallMain_BP` | `TowersDefenceHallHUD.cpp` |
| `/Game/UI/Select/SelectMain_BP` | `TowersDefenceSlelectLevelHUD.cpp` |
| `/Game/UI/Game/MainScreen_BP` | `RuleofTheHUD.cpp` |
| `/Game/UI/Game/Drop/Drop_BP` | `RuleofTheHUD.cpp` |
| `/Game/GameData/TowersData` | `TowersDefenceGameState.cpp` |
| `/Game/GameData/MonsterData` | 同上 |
| `/Game/GameData/CharacterSkillData` | 同上 |
| `/Game/GameData/PlayerSkillData` | `TowersDefencePlayerState.cpp` |
| `/Game/GameData/Global/GlobalConfiguration_BP` | `TowersDefenceGameInstance.cpp` |

- **大厅**　`MainBord`、`BoxList`、`HallMenuSystem`、`GameStartButton`、`HistoryButton`、`GameSettingsButton`、`QuitGameButton`。
- **选关**　`ReturnMenuButton`、`SelectMap`、`LevelBorder`、`LevelProBar`、`SelectLevelButton`。
- **战斗主屏**　`NewWindows`、`SettingsButton`、`BoxList`、`GameMenuSystem`、`GameInfoPrintSystem`、`MiniMapSystem`、`MissionSystem`、`PlayerSkillSystem`、`RucksackSystem`、`ToolBarSystem`、`CharacterTip`、`FireConcentrationPoint`。
- **建造槽**　`SlotIcon`、`SlotCD`、`SlotNumber`、`SlotCDValue`、`ClickButton`、`TowersPBNumber`。
- **工具栏**　`GameGlob`、`TowersDeathNumber`、`GameCount`、`KillSoldier`、`GameLevelSurplusQuantity`、`GSQProgressBar`。
- **暂停菜单**　`ReturnGameButton`、`SaveGameButton`、`SaveSettingsButton`、`GameQuitButton`。
- **小地图**　`MiniMap`、`MiniMapImage`。
- **存档**　`SaveSlotList`、`LoadGameButton`、`SaveGameButton`、`GameThumbnail`、`SaveGameDateBlock`、`ChapterNameBlock`、`SaveNumberBlock`、`CheckBoxButton`、`DeleteMyDataButton`。
- **设置**　`AudioSettingBox`、`VideoSettingsBox`、`GameSettingsBox`、`SaveButton`、`RestoreDefaultButton`、`SettingsListWitcher`。
- **弹窗**　`IntroductionBox`、`ButtonListBox`。

</details>

<details>
<summary>查看 UI 贴图预览命令</summary>

在项目根目录运行 [repair-ui.ps1](AegisArtStyle/repair-ui.ps1)。默认输出目录为 `Saved/AegisArtPreview`，应用修改前会将原图备份到 `Saved/AegisArtBackups`。

~~~powershell
./Docs/AegisArtStyle/repair-ui.ps1
./Docs/AegisArtStyle/repair-ui.ps1 -Group Buttons,Frames -OutputDirectory ./Saved/ButtonsReview
./Docs/AegisArtStyle/repair-ui.ps1 -Group Buttons -Apply -WhatIf
~~~

支持 Buttons、Frames、HUD、VFX、Tiles 和 Discs 分组。`-Apply -WhatIf` 只预览写入操作。Tiles 只校正不透明度，地表接缝需在场景中检查。

</details>

[视觉设计](AegisArtStyle.md) · [构建与实测记录](UE5/Build.md) · [返回项目首页](../README.md)
