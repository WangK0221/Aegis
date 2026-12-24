# Aegis 美术宪法：石堡圣盾

状态：**已锁定**（2026-12-25）  
用途：后续所有 AI 出图、人工换皮、UI 重绘，都以本文为准。  
换皮条目、路径和勾选进度见 [AegisArtChecklist.md](AegisArtChecklist.md)。  
仓库名 Aegis，工程和模块仍为 `StoneDefence`，不要为了改名去动模块、`.uproject` 或 C++ 模块名。  
引擎保持 **UE 4.24**，换皮不顺带升引擎。

## 一句话

暗色石堡上的圣金徽记，挡住从地底涌上来的腐化。风格化，不是写实，也不是 Q 版。

风格样张（概念预览，尚未导入 `Content/`，不要当成品 UI / 头像用）：

![石堡圣盾风格样张](AegisArtStyle/aegis-wardens-style-preview.jpg)

不要继续用现在的教程拼盘（Alice 亮色布料、Cannon 原版炮、Ball 闪电球、地狱小怪贴图、占位 UMG 框）。那是教程素材，不是目标风格。

## 为什么锁这套

- 仓库已命名 Aegis，和「圣盾 / 石堡 / 守城」同一套意象，也接得上原项目名 StoneDefence。
- 现有三座塔轮廓都能重新讲：Alice → 圣盾祭司，Cannon → 城防机弩，Ball → 护界法球；小怪本就是地狱轮廓，改成腐化斥候即可。
- 先换 UI / 图标 / 材质，沿用现有骨架、插槽、动画，不必重做网格。
- AI 对「有限色板 + 石材金线」批次一致性较好；二次元脸、写实毛孔、赛博霓虹最容易每张一个样。

备选（已否决，仅作对照，不要混用）：

- 二次元抽卡风：和 Cannon 机械轮廓打架，AI 脸会漂移。
- 写实黑暗奇幻：UI 和图标难统一，4.24 教程模型也撑不住。
- 科幻能量盾：和石堡底子、Alice 布料都冲。

## 色板

逻辑阵营仍是 `ETeam::RED`（塔）/ `BLUE`（怪），不要改枚举名。视觉上我方用青玉 + 旧金，敌方用暗血 + 焦橙，避免和教程里的粉紫、电竞蓝混用。

| 角色 | 名称 | Hex | 用法 |
|------|------|-----|------|
| 底 | 墨青石 | `#1B2422` | UI 底、城墙、图标底 |
| 底 | 冷灰绿 | `#3D4F48` | 石材高光、未点亮金属、面板 |
| 强调 | 旧金 | `#C4A35A` | 边框、圣徽、可交互、选中 |
| 我方 | 青玉 | `#4EC8B6` | 护盾魔法、我方特效、建造预览 |
| 安全 | 苔绿 | `#6B8F71` | 生命安全段、任务完成 |
| 敌方 | 暗血 | `#8B2E3A` | 敌人、受伤、小地图敌标 |
| 危险 | 焦橙 | `#D4783A` | 警告、即将被破、倒计时低 |
| 字 | 羊皮纸 | `#E8DCC4` | 正文、标题、线稿 |
| 禁用 | 雾石 | `#6C757D` | CD、锁、次要信息 |

大面积只用墨青石 / 冷灰绿。旧金和青玉是点缀，不要整屏金，也不要整屏青。

样张里的黄昏天光可以当大厅/关卡氛围，**HUD 不要跟天空走暖黄**，界面继续锁墨青石底。

## 形状语言

- **角色 / 塔**：现有模型能认出来。布料和金属走凿石 + 金纹，不要光滑塑料。魔法是薄薄一层青玉盾面，不是霓虹描边。
- **敌人**：干裂岩石渗暗血缝，像城墙被腐蚀，不是卡通血、不是纯红恶魔皮。
- **场景**：湿石头城垛、金线嵌缝、缺口、暮色。不要绿油油草地、科幻抛光地板。
- **UI**：深石框 + 细金线。九宫格能切。边角有缺口即可。不要巴洛克卷草（AI 一画花纹就崩）。样张城墙上的大面积金纹只给概念用，按钮框要更素。
- **图标**：主体居中、石圆盘、一圈金纹，缩到 64px 仍能认。技能/建造图标当图形符号，不当插画海报。
- **特效**：青玉短弧、石屑、暗血渗出。不要彩虹拖尾、过曝光晕、粉色闪电。

## 英文出图后缀

每张图的提示词末尾都带这一段，不要改写到认不出：

```
stylized dark fantasy, stone fortress, weathered granite, inlaid antique gold filigree, jade-teal ward magic, parchment UI text, muted, game asset, consistent art bible, limited colors ink-stone antique-gold jade-teal, no PBR photo realism, no chibi, no neon
```

中文侧写「石堡圣盾、墨青石、旧金细线、青玉护盾」即可，仍以后面的英文后缀约束模型。

负向（出图时带上）：

```
anime screenshot, cyberpunk, cute chibi, vibrant rainbow, chrome sci-fi, pixel art, oil painting, photoreal, Disney, glowing RGB, pink, purple haze, baroque gold frame
```

## 禁用

不要出现：

- 毛孔级写实、扫描风皮肤
- 赛博霓虹、全息、电路
- Q 版 / chibi
- 彩虹粒子、过曝泛光
- 泛光大眼奇幻脸、日式大眼睛头像框
- 白灰科幻、玻璃拟态 UI
- 水彩晕染、水墨大留白
- 巴洛克卷草金框（概念图墙饰可有一点，UI 框禁止）
- 粉、电竞蓝、纯白描边
- 继续用教程亮色 Alice / 原版 Cannon 图标当成品

## 现有单位怎么重新讲

显示名以后可改，蓝图路径先不动。

| 现有 | 视觉身份 | 现有路径 |
|------|----------|----------|
| Alice | 圣盾祭司 | `/Game/Character/Towers/Alice/BP/Alice_BP` |
| Cannon | 城防机弩 | `/Game/Character/Towers/Cannon/BP/Cannon_BP` |
| Ball | 护界法球 | `/Game/Character/Towers/Ball/BP/Ball_BP` |
| LittleMonster1 | 腐化斥候 | `/Game/Character/Monster/LittleMonster/LittleMonster1/BP/LittleMonster1` |

## 按资产类型出图

| 类型 | 规格建议 | 额外约束 |
|------|----------|----------|
| 塔 / 怪 Icon | 256² 或 512²，石圆盘 | 中心图形清楚，金圈不要太花 |
| 技能图标 | 256² PNG，可缩到 64 | 深石底，不要场景背景 |
| 小地图标 | 64² / 128² | 极端剪影，我方青金、敌方暗血 |
| UI 框 | 可九宫格的 PNG | 墨青石 + 细金线，四角对称 |
| 按钮三态 | 同一套框，只改亮度/金线 | `Nor` / `Hor` / `Press` 命名 |
| 大厅 / 关卡概念 | 16:9 | 只出概念，不要当可绑定网格 |
| 血条 / 金币 | 可拉伸横条或小 Icon | 苔绿生命、旧金货币 |

三维模型：沿用现有骨架和插槽（开火点、受击点、Destructible 先留着），先换贴图和粒子颜色。AI 先出 2D（图标、UI、概念），不要一上来生成整套可绑定网格。

## 替换顺序

先做一套试金石，风格过了再铺开。不要整包覆盖 `Content/`。完整条目、路径和勾选表见 [AegisArtChecklist.md](AegisArtChecklist.md)。

1. 大厅背景 + 主菜单按钮三态
2. Alice / Cannon / Ball 建造 Icon
3. 局内 HUD 框、金币、血条、小地图外框

过关标准：缩到 HUD 实际尺寸仍能认、青玉/旧金不跟暗血打架、同一批图看起来像一套而不是五套。

## 工程注意

- 新 2D 进 `Content/Aegis/`，接到现有 UMG / DataTable 上。教程原件先留着，试金石过关再考虑删。
- 提交 Diversion 时按路径提交（例如 `dv commit Content/Aegis Docs -m "..."`），不要无必要 `dv commit -a`。
- 很多 HUD 和表写死了 `/Game/...` 路径，换皮时优先 **改引用或同路径换贴图**，不要改资源名，除非同时改代码。
- UMG 靠 `BindWidget` 控件名绑定，换皮只换贴图、字体、刷子，不要改 C++ 里的控件名。
- 样张和源 PNG 放 `Docs/AegisArtStyle/`，不要放 `SourceArt/`（`.dvignore` 会忽略 `SourceArt/**/*.png`）。
- 阵营逻辑继续用 `ETeam`，只改材质和 UI 着色。

## 修订

改色板、后缀或禁令时，先改本文再出图。不要在提示词里临时「稍微鲜艳一点」而不回写文档。
