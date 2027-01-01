# Aegis 换皮清单

## UE 5.9 实机进度

[大厅](UE5/Hall59.png)、[选关](UE5/Select59.png)、[战斗](UE5/Battle59.png)和[结算](UE5/Victory59.png)已接入石堡主题。运行时打包清单包含 30 张 PNG。战场使用 `Content/Aegis/World` 中的石材贴图、城墙和地砖材质，塔和敌人的主体模型仍沿用原有资产。

## 早期美术制作记录

对照：[AegisArtStyle.md](AegisArtStyle.md)  
风格样张：`Docs/AegisArtStyle/v2/first-watch.png`（构图参考，未进 `Content/`）。旧宣传图带英文，不要当成品。  
规则：新图进 `Content/Aegis/`，接到现有 UMG / DataTable 上。**不要改 Widget 名、不要改 C++ 里写死的 `/Game/...` 路径。** 教程原素材先留着，试金石过关再考虑删。

勾选：`- [ ]` 未做，`- [x]` 完成。改风格先改宪法，再改本清单里的规格。

2026-12-25 复审后已按优先级修过一轮：无字石条按钮、真透明遮罩、网格对齐图标。下列勾选以修后 PNG 为准。图标身份按现有网格：Alice 菱晶加四翼、Cannon 炮、Ball 双球、LittleMonster1 地狱人形。四张图已改为晶碑、双球及其对应攻击。

## 当前接入方式

清单中的素材勾选只表示 PNG 已制作。下面是代码已接入的范围，仍需在 UE 4.24 中验证显示、存档和打包。

| 场景 | 当前行为 |
|---|---|
| 大厅、暂停、选关 | 大厅 MainBord 使用城墙背景。大厅八键、暂停四键和选关返回共用一套无字按钮，保留原控件、布局与点击事件。 |
| 建造、拖拽 | 从角色蓝图路径识别守誓晶碑、城防火炮、双生法球，两个界面共用同一张图。 |
| 角色技能 | 根据四种已有子弹类选择图标。玩家主动技能仍按原表。 |
| 非写实小地图 | 开局主塔为盾，普通塔为菱形，敌人为倒三角。主塔由生成入口标记，ID 相同的玩家建造塔不会误标。旧存档缺少主塔标记时按普通塔显示。 |

[显示代码](../Source/StoneDefence/UI/AegisArt.cpp) 在首次使用时读取 PNG，UMG 持有贴图，缓存使用弱引用。14 张图按 UFS 随游戏打包，路径在 [模块构建文件](../Source/StoneDefence/StoneDefence.Build.cs) 中列出。图片缺失时保留原刷子或表中图标。没有往存档写入临时贴图，也没有改原蓝图和 DataTable。以后用编辑器正式导入时，先去掉对应显示覆盖和 UFS 条目，避免两套来源。

### 复测顺序

1. 完整重编译 Editor 目标后打开 HallMap，检查按钮悬停、按下和文字可读性。
2. 进入 TestMap，新建三塔并拖拽，检查建造栏、拖拽图和技能图能否对应。打开非写实小地图，检查主塔与普通晶碑不同，怪物死亡后标记消失。
3. 新局保存再载入，核对主塔盾形。单独检查旧档兼容。打包后再核对三个界面和日志。守夜胜负机制没有随本批切换。

### 修图脚本

在项目根目录运行以下命令。默认写入 Saved/AegisArtPreview，显式应用时将原图备份到 Saved/AegisArtBackups 的时间戳目录。批次目录是素材档案，不随脚本自动覆盖。

~~~powershell
./Docs/AegisArtStyle/repair-ui.ps1
./Docs/AegisArtStyle/repair-ui.ps1 -Group Buttons,Frames -OutputDirectory ./Saved/ButtonsReview
./Docs/AegisArtStyle/repair-ui.ps1 -Group Buttons -Apply -WhatIf
~~~

确认预览后移除 -WhatIf 才会写入 Content。分组可用 Buttons、Frames、HUD、VFX、Tiles、Discs。Tiles 只校正不透明度，仍须检查平铺。新晶碑和双球图标来自 [四格母版](AegisArtStyle/v2/crystal-twins.png)，不由脚本重画。

## 其余素材的编辑器接入方式

1. 按本表尺寸出 PNG（透明底，sRGB）。提示词末尾带宪法里的英文后缀。
2. 导入到「新图路径」，导入设置：Texture Group `UI`，无 Mip 或只给 UI 用。
3. 在「接到」一列的资源里改引用，不改资源自身名字。
4. 提交 Diversion 时只提交 `Content/Aegis`、`Docs` 和改过的表/控件，例如 `dv commit Content/Aegis Docs -m "..."`。
5. 过关：缩到 HUD 实际尺寸仍能认；青玉 / 旧金不跟暗血打架；同一批图像一套。

试金石用现成建造链最全的 **三座塔 Icon + 大厅框**。角色显示名以后可改，蓝图路径先不动。

---

## 第 0 批：试金石（先做完再铺开）

### 0.A 三座塔 Icon（2D）

接到 `/Game/GameData/TowersData` 对应行的 `Icon`。

| 做完 | ID | 资产 | 规格 | 新图路径 | 对照现有 |
|------|----|------|------|----------|----------|
| - [x] | T-01 | 守誓晶碑 Icon（Alice） | 512²，石圆盘，竖直菱晶和四片侧翼 | `Content/Aegis/Towers/Alice/T_Icon.png` | `Content/Character/Towers/Alice/Texture/Alice_ICO` |
| - [x] | T-02 | 城防火炮 Icon（Cannon） | 512²，横炮管 | `Content/Aegis/Towers/Cannon/T_Icon.png` | `Content/Character/Towers/Cannon/Texture/Canon_ICO` `CannonICO` `Tower_ico_Gun` |
| - [x] | T-03 | 双生法球 Icon（Ball） | 512²，双球分离 | `Content/Aegis/Towers/Ball/T_Icon.png` | `Content/Character/Towers/Ball/Texture/Ball_ICON` |

现有占位（不要覆盖，表改指向新图即可）：

- 角色蓝图：`/Game/Character/Towers/Alice/BP/Alice_BP` `/Cannon/BP/Cannon_BP` `/Ball/BP/Ball_BP`
- 基类：`/Game/Character/Towers/Core/Twoers_Base`（路径拼写先不动）

### 0.B UI：大厅外壳

改贴图和样式，**控件名必须保留**：`MainBord` `BoxList` `HallMenuSystem`，以及菜单按钮 `GameStartButton` `SecretTerritoryButton` `HistoryButton` `GameSettingsButton` `TutorialWebsiteButton` `BrowserButton` `SpecialContentButton` `QuitGameButton`。

接到：`/Game/UI/Hall/HallMain_BP`、`/Game/UI/Hall/System/HallMenuSystem_BP`。

| 做完 | ID | 资产 | 规格 | 新图路径 |
|------|----|------|------|----------|
| - [x] | U-01 | 大厅背景 | 1920×1080，墨青石城垛，可参考样张氛围，HUD 别跟天空走暖黄 | `Content/Aegis/UI/Hall/T_HallBg.png` |
| - [x] | U-02 | 主菜单面板（可九宫格） | 512² 或 1024×512，深石 + 细金线 | `Content/Aegis/UI/Hall/T_MenuPanel.png` |
| - [x] | U-03 | 主按钮 默认 / 悬停 / 按下 | 512×128 ×3，无字，同一套石条 | `Content/Aegis/UI/Hall/T_Btn_Nor.png` `T_Btn_Hor.png` `T_Btn_Press.png` |
| - [x] | U-04 | 弹窗框（存档确认 / 设置共用） | 可九宫格 | `Content/Aegis/UI/Common/T_Popup.png` |

对照现有按钮三态习惯：`Content/UI/Hall/System/history/Texture/Savebar_Nor` `Savebar_Hor` `Savebar_Press`。

### 0.C 一种怪 Icon

只出 2D，本批不换网格。

| 做完 | ID | 资产 | 规格 | 新图路径 | 对照现有 |
|------|----|------|------|----------|----------|
| - [x] | M-01 | 腐化幽影 Icon | 512²，空兜帽人形，暗血缝，不要岩甲巨怪 | `Content/Aegis/Monsters/LittleMonster1/T_Icon.png` | `Content/Character/Monster/LittleMonster/LittleMonster1/Texture/Monster1` ；表：`/Game/GameData/MonsterData` |

### 第 0 批过关

建造栏和大厅已接入运行时贴图。下列项目待 PIE 验收后勾选。

- [ ] 三座塔 Icon 放到建造栏实际尺寸仍能分开认
- [ ] 大厅按钮三态是同一套石头框，不是三套皮肤
- [ ] 怪 Icon 和塔 Icon 像同一世界，敌方偏暗血、我方偏青金
- [ ] 缩到 64px 不糊成色块

---

## 第 1 批：局内 HUD

接到 `/Game/UI/Game/MainScreen_BP`。控件名不动。

| 做完 | ID | 资产 | 规格 | 新图路径 | 接到 |
|------|----|------|------|----------|------|
| - [x] | G-01 | 建造槽框 | 256² 九宫格（HUD 缩到 128） | `Content/Aegis/UI/Game/T_InventorySlot.png` | `Content/UI/Game/Inventory/InventorySlot_BP` `Inventory_BP` |
| - [x] | G-02 | 玩家技能槽框 | 256² | `Content/Aegis/UI/Game/T_SkillSlot.png` | `Content/UI/Game/Skill/SkillSlot_BP` `PlayerSkillSlot_BP` |
| - [x] | G-03 | 金币 Icon | 256²，真透明底 | `Content/Aegis/UI/Game/T_Gold.png` | `UI_ToolBarSystem`（`GameGlob`） |
| - [x] | G-04 | 顶栏底板 | 1920×160 可拉伸 | `Content/Aegis/UI/Game/T_ToolBar.png` | `Content/UI/Game/System/ToolBarSystem_BP` |
| - [x] | G-05 | 波次进度条轨道 | 1024×48 可拉伸 | `Content/Aegis/UI/Game/T_WaveBar.png` | `GSQProgressBar` 背景 |
| - [x] | G-06 | 小地图外框 | 512²，中心真透明 | `Content/Aegis/UI/Game/T_MiniMapFrame.png` | `Content/UI/Game/System/MiniMapSystem_BP` |
| - [x] | G-07 | 角色血条填充 | 512×32 苔绿可拉伸 | `Content/Aegis/UI/Game/T_HealthFill.png` | `Content/Character/UI/Health_BP` 的 Fill |
| - [x] | G-08 | 设置按钮 | 128² | `Content/Aegis/UI/Game/T_SettingsBtn.png` | `SettingsButton` |
| - [x] | G-09 | 暂停菜单底板 | 768×1024；四按钮复用大厅 `T_Btn_Nor/Hor/Press` | `Content/Aegis/UI/Game/T_GameMenu.png` | `Content/UI/Game/System/GameMenuSystem_BP` |
| - [x] | G-10 | 拖拽建造 ICO 底 | 256² | `Content/Aegis/UI/Game/T_DragICO.png` | `Content/UI/Game/Inventory/DraDrop/ICODragDrog_BP` |
| - [x] | G-11 | 塔信息 Tip 底板 | 512×768 | `Content/Aegis/UI/Game/T_TowerTip.png` | `Content/UI/Game/Tip/TowerTip_BP` |

局内控件名必须保留：`NewWindows` `SettingsButton` `BoxList` `GameMenuSystem` `GameInfoPrintSystem` `MiniMapSystem` `MissionSystem` `PlayerSkillSystem` `RucksackSystem` `ToolBarSystem` `CharacterTip` `FireConcentrationPoint`。

槽控件名：`SlotIcon` `SlotCD` `SlotNumber` `SlotCDValue` `ClickButton` `TowersPBNumber`。  
工具栏：`GameGlob` `TowersDeathNumber` `GameCount` `KillSoldier` `GameLevelSurplusQuantity` `GSQProgressBar`。  
暂停菜单：`ReturnGameButton` `SaveGameButton` `SaveSettingsButton` `GameQuitButton`。  
任务：`ConditionBase` `ConditionA` `ConditionB` `ConditionButton`。  
小地图：`MiniMap` `MiniMapImage`。

玩家技能表：`/Game/GameData/PlayerSkillData`。角色技能表：`/Game/GameData/CharacterSkillData`。本批可先换槽框，技能图形第 4 批再换。

PNG 已修（2026-12-25）。运行时覆盖范围见页首，其余待编辑器接入。原图在 `Docs/AegisArtStyle/batch1/`。

- [ ] 建造槽、技能槽、拖拽底缩到 64～128 仍是同一套石框
- [ ] 金币在顶栏旁能认成货币，没有字母
- [ ] 血条 Fill 拉伸后仍是苔绿，不是红条
- [ ] 暂停菜单底板和大厅按钮像一套，不是两套皮肤

---

## 第 2 批：选关

接到 `/Game/UI/Select/SelectMain_BP`。控件名：`ReturnMenuButton` `SelectMap`。关卡按钮：`LevelBorder` `LevelProBar` `SelectLevelButton`。

| 做完 | ID | 资产 | 规格 | 新图路径 | 接到 |
|------|----|------|------|----------|------|
| - [x] | S-01 | 选关背景 | 1920×1080 | `Content/Aegis/UI/Select/T_SelectBg.png` | `SelectMain_BP` |
| - [x] | S-02 | 关卡按钮框 | 256² 空心，中心真透明 | `Content/Aegis/UI/Select/T_LevelBtn.png` | `Content/UI/Select/ButtonLevel/LevelButton_BP` 的 `LevelBorder` |
| - [x] | S-03 | 返回按钮 | 与大厅按钮同一套；默认 + 悬停 + 按下，无字 | `Content/Aegis/UI/Select/T_Return.png` `T_Return_Hor.png` `T_Return_Press.png` | `ReturnMenuButton` |
| - [x] | S-04 | 关卡缩略图（TestMap） | 512²，无字，墨青石地面，不要霓虹墙 | `Content/Aegis/UI/Select/T_Level_TestMap.png` | `LevelButton_BP` 内图；关卡数据 `01` `02` `03` 可先共用 |

代码里开局进 `SelectMap`，关卡按钮目前一律 `OpenLevel("TestMap")`。本批只换皮，不改关卡逻辑。

PNG 已修（2026-12-25）。运行时覆盖范围见页首，其余待编辑器接入。原图在 `Docs/AegisArtStyle/batch2/`。`LevelProBar` 可暂用第 1 批 `T_WaveBar` / `T_HealthFill`。

- [ ] 选关背景和大厅是同一座城，不是另一套黄昏
- [ ] 关卡框套上 TestMap 缩略图后仍能认路
- [ ] 返回钮三态和大厅主按钮同一套石条

---

## 第 3 批：存档 / 设置 / 教程外壳

接到大厅的 `ArchivesSystemClass` `GameSettingsClass` `TutoriaSystemClass` `PopupClass`。只换外壳和共用按钮，页内列表后置。

控件名不要改：存档 `SaveSlotList` `LoadGameButton` `SaveGameButton`，存档条 `GameThumbnail` `SaveGameDateBlock` `ChapterNameBlock` `SaveNumberBlock` `CheckBoxButton` `DeleteMyDataButton`；设置 `AudioSettingBox` `VideoSettingsBox` `GameSettingsBox` `SaveButton` `RestoreDefaultButton` `SettingsListWitcher`；弹窗 `IntroductionBox` `ButtonListBox`。

| 做完 | ID | 资产 | 规格 | 新图路径 | 接到 |
|------|----|------|------|----------|------|
| - [x] | L-01 | 存档条三态 | 1024×128 | `Content/Aegis/UI/Hall/T_Savebar_Nor.png` `T_Savebar_Hor.png` `T_Savebar_Press.png` | `ArchivesBar_BP`；旧图 `Savebar_Nor/Hor/Press` 改引用 |
| - [x] | L-02 | 存档系统底板 | 1280×720 | `Content/Aegis/UI/Hall/T_ArchivesPanel.png` | `ArchivesSysten_BP`（文件名拼写先不动） |
| - [x] | L-03 | 设置页底板 / 页签 | 底板 1280×720；页签 256×64 关/开，要能看出石条 | `T_SettingsPanel.png` `T_SettingsTab_Off.png` `T_SettingsTab_On.png` | `GameSettingsSystem_BP` 的 `AudioSettingBox` `VideoSettingsBox` `GameSettingsBox`；Save/Restore 复用大厅 `T_Btn_*` |
| - [x] | L-04 | 教程外壳 / 列表槽 | 底板 1280×720；槽 1024×128 | `T_TutoriaPanel.png` `T_TutoriaSlot.png` | `TutoriaSystem_BP` `TutoriaList_BP` `TutoriaSlot_BP`；播放钮复用大厅 `T_Btn_*` |
| - [x] | L-05 | 通用弹窗 | 底板已有；确认钮三态无字 | `Content/Aegis/UI/Common/T_Popup.png` `T_PopupBtn_Nor/Hor/Press.png` | `Plugins/SimplePopup/Content/SimplePopup_BP` |

---

PNG 已修（2026-12-25）。运行时覆盖范围见页首，其余待编辑器接入。原图在 `Docs/AegisArtStyle/batch3/`。

- [ ] 存档条三态是同一块石板，不是三套皮
- [ ] 设置页签开关态能分开，叠上 Audio/Video 字仍能读
- [ ] 弹窗底板和第 0 批大厅框是一套石头

---

## 第 4 批：技能图标与其余 2D

每个技能一张 256²。新图放 `Content/Aegis/Skills/`。

表里目前 `PlayerSkillData` 几乎只有 `NewRow`（默认 `SkillIDs` 含 ID 0），`CharacterSkillData` 能看到 Alice/Cannon/Ball/怪子弹引用。玩家四张按教程注释的冻结 / 爆炸 / 恢复 / 修主塔重讲，接到表时按行改 `Icon`。

| 做完 | ID | 资产 | 规格 | 新图路径 | 接到 |
|------|----|------|------|----------|------|
| - [x] | K-01 | 玩家技能 Icon ×4 | 256² 石圆盘，霜 / 裂 / 愈 / 盾能分开 | `Content/Aegis/Skills/Player/T_Skill_Frost.png`（凝霜） `T_Skill_Burst.png`（崩裂） `T_Skill_Mend.png`（愈合） `T_Skill_Aegis.png`（圣盾祭礼） | `/Game/GameData/PlayerSkillData` 的 `Icon`；旧 HUD 名 Freeze / Explosion / Recovery / RecoveryMainTowers |
| - [x] | K-02 | 角色技能 Icon ×4 | 256²，和对应塔 / 幽影同一套轮廓 | `Content/Aegis/Skills/Character/T_Skill_Alice.png` `T_Skill_Cannon.png` `T_Skill_Ball.png` `T_Skill_Scout.png` | `/Game/GameData/CharacterSkillData` 的 `Icon` |
| - [x] | K-03 | 技能 Tip 底板 | 512×768 | `Content/Aegis/UI/Game/T_SkillTip.png` | `Content/Character/UI/SkillTip_BP` |
| - [x] | K-04 | 信息条底板 | 1024×160 | `Content/Aegis/UI/Game/T_GameLog.png` | `GameInfoPrintSystem_BP` 的 `TDGameLog`；飘字 `DrawText_BP` 只改颜色，本批不换网格 |
| - [x] | K-05 | CD 遮罩贴图 | 256² 空石盘，盘外真透明 | `Content/Aegis/UI/Game/T_CDOverlay.png` | `CDmat` 仍要在编辑器里把参数改到墨青石 + 旧金，算法不动；此图可当底贴 |

---

PNG 已修（2026-12-25），**尚未接到 DataTable**。原图在 `Docs/AegisArtStyle/batch4/`。

- [ ] 四张玩家技能缩到 64px 仍能分开（霜 / 裂 / 愈 / 盾）
- [ ] 角色技能和对应塔 Icon 是一套，不是第二套脸
- [ ] `CDmat` 在编辑器里改完色，冷却扇形仍可用

---

## 第 5 批：三维、粒子与场景（试金石 2D 过关后再动）

| 做完 | ID | 资产 | 说明 |
|------|----|------|------|
| - [ ] | 3-01 | Alice 材质 / 贴图 | 青玉晶心 + 旧金镶边石翼；网格和动画不动 |
| - [ ] | 3-02 | Cannon 材质 / 贴图 | 青铜炮管 + 石座；`CannonMesh` 骨架不动 |
| - [ ] | 3-03 | Ball 材质 / 粒子色 | 两枚青玉法球，保留双球间隔，攻击时连短弧 |
| - [ ] | 3-04 | LittleMonster1 材质 | 空兜帽破袍 + 暗血缝 |
| - [ ] | 3-05 | 子弹 / 开火粒子 | Alice / Cannon / Ball / 怪的 `*Bullet` `*OpenFile` `Thunder`，只改色和材质 |
| - [ ] | 3-06 | HallMap / TestMap 灯光与地表 | 概念先行，不要整张重做景观 |
| - [ ] | 3-07 | 建造范围 Mesh 材质 | `Content/CommonMaterial/blockMat` |
| - [ ] | 3-08 | 塔死亡破碎 | `UDestructibleComponent` 先留；没有新 Apex 资源就改隐藏网格 + 粒子 |

三维不要换骨架、不要改开火点 / 受击点名字。Apex 破碎维持现状，等以后若升引擎再替换。

---

## 不要改名的路径（C++ 硬引用）

换皮只换这些资源的**内容或内部贴图引用**，不要改资产路径。

| 路径 | 出处 |
|------|------|
| `/Game/UI/Hall/HallMain_BP` | `TowersDefenceHallHUD.cpp` |
| `/Game/UI/Select/SelectMain_BP` | `TowersDefenceSlelectLevelHUD.cpp` |
| `/Game/UI/Game/MainScreen_BP` | `RuleofTheHUD.cpp` |
| `/Game/UI/Game/Drop/Drop_BP` | `RuleofTheHUD.cpp` |
| `/Game/GameData/TowersData` | `TowersDefenceGameState.cpp` |
| `/Game/GameData/MonsterData` | 同上 |
| `/Game/GameData/CharacterSkillData` | 同上 |
| `/Game/GameData/PlayerSkillData` | `TowersDefencePlayerState.cpp` |
| `/Game/GameData/Global/GlobalResource_BP` | `GlobalManagement.cpp` |
| `/Game/GameData/Global/GlobalConfiguration_BP` | 同上 |

大厅按钮名：`GameStartButton` `SecretTerritoryButton` `HistoryButton` `GameSettingsButton` `TutorialWebsiteButton` `BrowserButton` `SpecialContentButton` `QuitGameButton`。  
选关：`ReturnMenuButton` `SelectMap` `LevelBorder` `LevelProBar` `SelectLevelButton`。  
槽：`SlotIcon` `SlotCD` `SlotNumber` `SlotCDValue` `ClickButton`。

拼写错误的资产名（`Twoers_Base` `ArchivesSysten_BP` `TowersAIContorller_BP` `SimpleScrrenLoading` 等）**先不要改文件名**，改名等于改引用。

---

## 补遗批：现在能出、清单里原来没有的 2D

第 0～4 批之外，AI 还能补这些（仍是 PNG，不进三维网格）。**第 5 批材质/粒子系统本身不能靠出图完成**，但下面的贴图可以喂给它。

| 做完 | ID | 资产 | 新图路径 |
|------|----|------|----------|
| - [x] | X-01 | 胜利 / 失败底图 | `Content/Aegis/UI/Game/T_Victory.png` `T_Defeat.png` |
| - [x] | X-02 | 敌方血条填充 | `Content/Aegis/UI/Game/T_HealthFill_Enemy.png` |
| - [x] | X-03 | 裂岩重卫 / 裂囊吐息者 Icon | `Content/Aegis/Monsters/Brute/T_Icon.png` `Spitter/T_Icon.png` |
| - [x] | X-04 | 小地图点：主塔 / 防御塔 / 怪 | `T_Pip_Keep.png` `T_Pip_Tower.png` `T_Pip_Monster.png` |
| - [x] | X-05 | HUD 小图标：死亡 / 击杀 / 时间 / 锁 | `T_Ico_Death.png` `T_Ico_Kill.png` `T_Ico_Time.png` `T_Ico_Lock.png` |
| - [x] | X-06 | 关闭、勾选、播放控件 | `UI/Common/T_Ico_Close.png` `T_Check_Off/On.png`；`UI/Hall/T_Ico_Play/Pause/Prev/Next.png` |
| - [x] | X-07 | 建造范围圈 | `Content/Aegis/UI/Game/T_BuildRange.png` |
| - [x] | X-08 | 任务底板 | `Content/Aegis/UI/Game/T_MissionPanel.png` |
| - [x] | X-09 | 盾徽（大厅 Logo，无字，开口金盾 + 青玉菱晶） | `Content/Aegis/UI/Hall/T_Mark.png` |
| - [x] | X-10 | 关卡缩略 02 / 03 | `Content/Aegis/UI/Select/T_Level_02.png` `T_Level_03.png` |
| - [x] | X-11 | 粒子精灵（Cascade 可贴，真透明底） | `Content/Aegis/VFX/T_SparkJade.png` `T_SparkGold.png` `T_ChipStone.png` `T_PuffBlood.png` |
| - [ ] | X-12 | 地表已出图，平铺接缝待验收 | `Content/Aegis/Tiles/T_Stone.png` `T_Corruption.png` |

PNG 已修（2026-12-25）。原图在 `Docs/AegisArtStyle/batchX/`。

现在 **不能** 靠出 PNG 完成的：骨骼/动画、Apex 破碎、Cascade 模块参数、灯光、把贴图接到 DataTable。那些走第 5 批和编辑器。

---

## 建议出图目录

```
Content/Aegis/
  Towers/Alice|Cannon|Ball/
  Monsters/LittleMonster1|Brute|Spitter/
  Skills/Player|Character/
  UI/Hall|Game|Select|Common/
  VFX/
  Tiles/
Docs/AegisArtStyle/
```

本清单只跟踪换皮。功能缺陷（波次表、胜负界面逻辑、关卡数据）另开程序清单，不要写进这里。
