# Aegis

石堡塔防。暗色石墙上的圣金徽记，挡住从地底涌上来的腐化。风格化，不是写实，也不是 Q 版。

引擎 **UE 4.24**。仓库名 Aegis，工程和模块仍为 `StoneDefence`，不要为了改名去动模块、`.uproject` 或 C++ 模块名。

本仓可以带 `Content/`（已去掉未使用的 StarterContent，现在大约几十 MB）。完整资源和换皮过程也在 Diversion。

## 现在能做什么

- 大厅：开始游戏、存档、设置、退出（教程网站等按钮还在，点了先不跳外人宅课程）
- 选关
- 局内：金币随时间增长、建造冷却、按波刷怪、主塔全灭或倒计时结束则失败
- 三座塔：Alice（圣盾祭司）、Cannon（城防机弩）、Ball（护界法球）
- 一种怪：LittleMonster1（腐化斥候）
- 局内 HUD：建造栏、技能槽、小地图、血条、金币

模型和关卡仍是教程底子，第 0 批石堡风图标和大厅框已经出图，还没全部接到 UMG / 表上。

## 设定

最后一座石堡砌在花岗岩断崖上。城心嵌着青玉与旧金的圣徽，名叫 Aegis。腐化沿岩缝上涌，斥候从裂缝里爬出来。守城的人用金币和冷却中的信仰竖起祭司、机弩和护界法球。主塔全灭，封印就裂开。

代码里阵营仍是 `ETeam::RED`（塔）/ `BLUE`（怪）。视觉上我方青玉 + 旧金，敌方暗血 + 焦橙。

更完整的背景见 [Docs/Setting.md](Docs/Setting.md)，出图规则见 [Docs/AegisArtStyle.md](Docs/AegisArtStyle.md)。

## 目录

```
Source/                 游戏代码（模块名 StoneDefence）
Config/                 工程配置
Content/                关卡、角色、UI、Aegis 新图
Plugins/                存档、设置、弹窗、教程播放等
Docs/                   设定、美术宪法、换皮清单
StoneDefence.uproject
```

不跟踪：`Binaries/`、`Intermediate/`、`Saved/`、`.diversion/`。

`Content/StarterContent` 只留了爆炸粒子和设置页两段音频，其余初学者包已删。

## 许可与来源

业余项目。关卡和角色网格仍含 UE 教程资源，换皮完成前不要当可发行素材用。
