# STOVE PC 英雄静态记录

2026-11-30 · 主程序 1.0.1031.0 · 资源构建 23

苍穹伊莉娜芙在本地 `db/character_player.db` 中有一条键为 `c2113` 的记录。通过记录的 `name` 列查简体中文表 `text/zhs/text.db`，得到的名字与截图一致。此前由三个技能图标独立推定的资源编号，现在也能从角色表直接读出。[技能图标比较](STOVE-PC-苍穹伊莉娜芙技能图标核验.md) · [实机观察](STOVE-PC-首次英雄列表观察.md)

| 角色记录键 | 名称键 → 简体中文 | `ch_attribute` | `role` | `zodiac_sphere2` |
|---|---|---|---|---|
| `c2113` | `chrn_c2113` → 苍穹伊莉娜芙 | `light` | `knight` | `crab` |
| `c2007` | `chrn_c2007` → 执行官维德瑞 | `dark` | `assassin` | `lion` |
| `c2109` | `chrn_c2109` → 海军上校兰蒂 | `light` | `knight` | `lion` |

首行三个字段分别对应截图中的光明、骑士、巨蟹座。`skill1`、`skill2` 和 `skill3` 分别为 `sk_c2113_1`、`sk_c2113_2`、`sk_c2113_3`，顺序与截图的三个图标匹配。后两行在本轮核对了用户报出的名字，职业和星座仅记录表值。

另有键为 `c2113_s01` 的记录，同样引用 `chrn_c2113`。因此按名称查询时，至少苍穹伊莉娜芙会命中两个记录键。角色表共 735 行，这个数字包含上述同名记录。账号拥有的英雄实例、等级和技能强化值需要各自的证据；协议是否传输这些静态键仍待验证。

## 复核方法

读取器使用固定副本中的 SSRA 资源。角色表和文本表在外层解包后仍有按字节位置重复的编码。读取器从本构建角色表估算 256 个位置的重复模式，按签名确定各表起点，然后核对文件尾、条目长度、列名、行索引和行内 ID。角色表的 735 行各有 98 列，简体中文表的 146,585 行各有 3 列。列按文件内编号排列。展示的属性、职业、星座和技能取自对应列名，中文名通过完整名称键查得。

在项目根目录用已安装的 Python 3.14 执行以下命令。任意追加本构建角色子表中的记录键即可查询，程序输出 JSON。传入缺失的记录键会报告该键并返回失败状态。[角色读取器](../../tools/inspect_hero_records.py)

```powershell
python -X utf8 tools/inspect_hero_records.py local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/game/gameres c2113 c2007 c2109
```

## 2026 年 12 月 6 日的队伍缓存与经验表对照

历史文件追踪曾记录 STOVE 游戏进程读取 config.db。本次在当前安装的文件中查找能完整解析的 JSON 队伍片段。找到了两处带相邻 team 和 team_info 对象的记录，其中 team.units 的角色节点 code 均为 c2007（执行官维德瑞），exp 均为 1,384,450。同一片段中按该节点的实例 ID 关联 team_info.units，又读到相同的经验值。两个角色节点均没有名为 level 或 lv 的字段，有一个布尔型的 l。外层 team 自己带有 level 和队长代码 c2109（海军上校兰蒂）。重合记录不能充当两次独立观测。[历史文件读取](STOVE-PC-首次业务连接前的文件读取.md) · [队伍经验核对工具](../../tools/inspect_cached_team_exp.py)

从构建 23 的资源解出 db/exp.db，有 200 行和 7 列，第一列是 lv，随后是 tier1 到 tier6。1,384,450 在六列中只精确匹配 lv=59 行的 tier5 值。该行对应的是达到什么等级之前或之后的阈值，以及当前玩家实例采用哪一列，还需要同一实例的原版显示值加以验证。11 月 30 日截图中的持有英雄来自另一次观察，名单、账号归属和缓存写入时刻均未与本次片段对齐，不能据此给该节点指认实际等级。

当前 Steam 的 config.db 对同样三个角色键没有找到符合该形状的配对实例。两份配置来自不同运行历史，不能据此推断平台间的存档格式差异。此次检查仅覆盖明文 JSON 片段。工具在内存中使用实例 ID 关联记录，输出限于指定角色的代码、经验值和字段核对结果。下一项有区分力的证据是同一个角色实例的缓存经验、成长表换算结果和原版详情显示值能否对应；当前仍未定位详情页实际读取该值的环节。

```powershell
python -B -X utf8 tools/inspect_cached_team_exp.py F:/Software/STOVE/Games/EpicSeven/config.db c2007 c2109 c2113
```

## 关卡 con001 的 58 级助战校准

同一份 STOVE 配置中，有一个完整的战斗 JSON 对象，其 enter 为 con001，use_friend_npc 和 friend_data.unit.code 均为 c1091_lm，后者还记录 g=5、exp=1,180,650。用 enter 查构建 23 的 db/level_enter_adventure.db，对应行的 supporter_1 同样是 c1091_lm，grade_s1=5、level_s1=58。关卡键和角色代码共同确定了这一组对照。同一个角色在其他关卡的配置等级不同。[实测输出](evidence/20261206-stove-supporter-exp/con001.json)

在 db/exp.db 的全部 200 行、六个 tier 列中，1,180,650 只匹配 lv=57 行的 tier5。lv=58 同列为 1,275,050。因此这个预设 **58 级** 的助战使用了 **57 行** 的经验值。这一项校准适用于该助战的配置等级和确切经验。持有英雄使用哪列、两个阈值之间怎样取级，以及英雄详情页是否直接使用经验值，仍需持有实例的独立对照。用 Steam 的构建 23 资源读取同一 STOVE 缓存，可复现完全相同的结果；当前 Steam 自己的 config.db 没有这条助战观测。[助战经验核对工具](../../tools/inspect_supporter_exp.py)

```powershell
python -B -X utf8 tools/inspect_supporter_exp.py F:/Software/STOVE/Games/EpicSeven/gameres F:/Software/STOVE/Games/EpicSeven/config.db con001
```

### 用持有英雄验证

维德瑞缓存的 1,384,450 恰好落在 tier5 的 59 行。若这名持有英雄沿用助战样本的对应关系，预计原版显示 **60 级**。同一缓存节点的 g 是 6，角色定义表的基础 grade 是 5；当前证据不足以把缓存 g 直接当作经验表列号。

为辨认这份战斗缓存里的维德瑞，按 team.units 的同一个队员对象读取其 equips，并用 db/equip_item.db 和简体中文表核对，其中包含神器 **雅莉莎的提篮**（efa07）、85 级武器 **被诅咒的恶魔之双刃剑**（ecd6w）及 85 级戒指 **智龙红玉**（ecw6r）。两处已配对缓存记录具有相同的这三项。下一次从这份 STOVE 安装的当前账号打开维德瑞详情，核对显示等级和配装。若配装或账号不对应，应把界面读数作为新样本，保留历史缓存的等级为未验证。11 月 30 日旧截图里的 41 级不能代替这次对照。

### 60 级预测的原版实测结果

12 月 6 日提供的三张 STOVE 原版截图来自用户当前登录的大号。当前英雄均为执行官维德瑞，详情栏均显示 **Lv. Max/60**，战斗力均为 **135,695**。三个弹窗分别显示预先从战斗缓存查出的神器、武器和戒指。神器弹窗内的 Lv.Max/6 属于神器自身。[神器截图](evidence/20261206-stove-c2007-detail/artifact.png) · [武器截图](evidence/20261206-stove-c2007-detail/weapon.png) · [戒指截图](evidence/20261206-stove-c2007-detail/ring.png)

| 装备 | 画面读数 | 与缓存的交叉核对 |
|---|---|---|
| 雅莉莎的提篮 | 神器 +15 | efa07 的简中名称匹配 |
| 被诅咒的恶魔之双刃剑 | 85 级，+15 | ecd6w 的名字与装备等级匹配。缓存 op 数组首项之后的条目按属性求和，得到暴击率 13%、暴击伤害 8%、效果命中 5%、攻击力 10%，四项均与画面相同 |
| 智龙红玉 | 85 级，+15 | ecw6r 的名字与装备等级匹配。用同一方法得到生命值 10%、速度 13、暴击率 4%、暴击伤害 10%，四项均与画面相同 |

两处配对的战斗缓存片段指向同一个本地实例 ID。按角色代码、三件配装和八个副属性对照，本次原版读数与事先的 **60 级** 预测吻合。构建 23 目前有两个经验值恰好命中表项的参照：助战角色的配置等级 58 对应 tier5 的 57 行，持有维德瑞的原版显示等级 60 对应 tier5 的 59 行（经验 1,384,450）。11 月 30 日的 41 级样本仍按原观察保留。对其他星级、两行之间的经验取值和账号持有列表的业务字段，还需独立证据。[本轮读数和截图指纹](evidence/20261206-stove-c2007-detail/observation.json)

为检查是否遗漏了独立的持有名单，另在同一指纹的 `config.db` 全文件中查找带双引号的 `"c2007"`。三处命中都位于可完整解析、含有 `unit` 和 `equips` 的对象中。三个 `unit.id` 相同，`unit.exp` 均为 1,384,450。其中两处能关联上文的 `team_info`，第三处的外层用途待定。仅凭这三处仍无法确定英雄列表从哪里取数。

同日稍后在用户退出游戏后，按 `config.db` 的当前哈希索引复核，三处维德瑞编号全部位于索引可达记录之外。此前全文件命中可用于历史战斗样本的配装及经验对照，作为当前持有名单需要独立的加载证据。[退出后索引复核](STOVE-PC-大厅关闭TUN后查看英雄.md#退出后按配置索引核对英雄片段)

### 同一大号从大厅到首次选中维德瑞

12 月 6 日由用户正常启动 STOVE 并操作游戏。下表采用北京时间，时间为每次读取文件的时刻，点击发生在用户报告之前。[首次列表截图](evidence/20261206-stove-main-hero-load/first-hero-list.png) · [各阶段文件指纹与读数](evidence/20261206-stove-main-hero-load/observation.json)

| 采样时间 | 用户操作及界面 | 文件对照 |
|---|---|---|
| 14:28:02 | 游戏尚未启动 | `config.db` 已含两处可配对的维德瑞战斗记录，经验均为 1,384,450 |
| 14:30:32 | 已进大厅，期间在秘密商店购买了书签 | `config.db` 和 `keep_config.db` 的 SHA-256 都变了。维德瑞的两处配对读数相同。这段包含启动和商店操作，无法区分是哪项引起文件变化 |
| 14:32:17 | 首次打开英雄列表，默认选中洁若米亚。左侧显示 `Lv. Max/60`、战斗力 144,059。列表显示 370/400，第 4 位维德瑞已显示战斗力 135,695 | 两份文件的 SHA-256 分别与大厅采样一致 |
| 14:34:19 | 用户选中维德瑞，报告详情显示 `Max/60` | 两份文件的 SHA-256 分别与列表采样一致 |

维德瑞的名字和战斗力最迟在列表首次显示时已可用。详情页的等级可能在进入大厅、打开列表或选中英雄时取得。文件快照只能比较采样时刻的内容，无法观测文件读取、内存复用或网络响应。

对选中维德瑞时的两份文件，按每个左花括号尝试解析完整 JSON 对象，筛选带构建 23 已知角色 `code`、整数经验 `exp` 和实例 `id` 的对象。`config.db` 中有 14 处命中，按角色代码和实例 ID 去重后为 7 个，`keep_config.db` 为 0 个。截图的持有数为 370。当前已识别的明文对象只能覆盖列表的一部分。[筛选计数](evidence/20261206-stove-main-hero-load/observation.json)

对构建 23 的 `wnd/unit_detail.csb` 按布局树遍历，共读到 530 个节点。右侧名单的节点是 `Layer/clipper/n_herolist_base`，与手柄焦点表 `gamepad_path_map/unit_ui.json` 记录的路径吻合。截图中打开的是装备页签，其英雄等级区域对应 `Layer/n_menu_equipment/left_equipment/name/n_lv/n_lv_num`，下有数字精灵 `l1`、`l2` 及斜线 `lv_slash`。英雄页签有另一份同结构节点。名为 `t_lv` 的文字节点实际位于个人资料页 `n_menu_profile/left_profile/n_box/n_love` 下。布局树提供了继续查等级赋值的位置，尚未给出运行时使用的持有数据或加载时机。

本地服务用洁若米亚作固定对照。两名英雄在临时存档中均从 `Max/60` 开始，将维德瑞改为 59 再改为 58，每次都重新请求两人详情，洁若米亚均返回 `Max/60`。重启服务后分别读回 `58/60` 和 `Max/60`。此次用户在原版详情看到的是官服等级。[本地样本与复核步骤](../../README.md#本地测试账号的英雄等级)

### 等级控件和角色方法清单

按 Cocos Studio 的字段定义复读装备页 `n_lv` 子树，9 个节点均未填写回调类型、回调名、帧事件或自定义属性。`max` 使用 `img/hero_lv_max.png`，4 个数字精灵的初始资源均为 `img/hero_lv_9.png`，整个布局的时间轴数为 0。实机画面显示 `Max/60`，可见这套初始数字资源还需要运行时设置。STOVE 与 Steam 的构建 23 在布局和方法清单上得到相同的 SHA-256 和解析结果。[逐节点读数](evidence/20261206-stove-main-hero-load/level-ui.json) · [Cocos Studio 字段定义](https://github.com/cocos2d/cocos2d-x/blob/cocos2d-x-3.17.2/cocos/editor-support/cocostudio/CSParseBinary_generated.h)

`bin64/game64_bin.txt` 的 `[UNIT]` 段列有 `getEXP`、`getLv`、`getMaxLevel`、`isMaxLevel`、`setExp`、`updateLevel` 和 `getGrowthBoostLvAndMaxLv`。这些条目只有名称和标识值。对清单中 JSON、YAML、INI、TSV、TXT、WORK、OPT 共 255 项逐项检查，217 项在本机可读。对 `getEXP`、`getLv`、`getMaxLevel`、`updateLevel` 作区分大小写的完整标识符匹配，均只命中上述方法清单。尚未确认装备页调用哪个方法或调用时从何处取得持有实例。经验表 `tier5` 第 57、58、59 行分别为 1,180,650、1,275,050、1,384,450。此前 58 级助战和 60 级大号维德瑞各有一项精确命中；59 级维德瑞对应中间一行仍为待验证预测。[等级布局核对工具](../../tools/inspect_hero_level_ui.py)

```powershell
python -B -X utf8 tools/inspect_hero_level_ui.py F:/Software/STOVE/Games/EpicSeven/gameres
```

### 外部项目与构建 23 的交叉核验

Super Creative 官网将 YUNA 明确列为自研引擎。本机两个 Windows 主程序均含 `LuaStack@cocos2d`、`UserDefault@cocos2d` 和 `EventCustom@cocos2d` 类型名。结合已解析的界面布局、既有的 STOVE LuaStack 调用核对，当前英雄页优先沿 Cocos2d-x 原生组件与 Lua 脚本的交互调查。YUNA 完整源码的公开可用性及整体实现语言仍未证实。[开发商官网](https://www.supercreative.kr/en/) · [STOVE 原生类型与脚本层对照](STOVE-PC-业务主机名来源核验.md)

| 项目 | 本次核实的内容 | 对当前工作的用途 |
|---|---|---|
| Aikiooo/e7codex | 读取 PC 版 SSRA v4，给出 32 字节分块记录、40 字节资源记录、16 字节 SSRC 尾标，其源码注释标注使用构建 12 验证。 | 用作构建 23 资源索引与版本归档的外部参照。[SSRA 读取器](https://github.com/Aikiooo/e7codex/blob/1edf249f5b8dbda734ea96432e22ab108a8e308c/convert/ssra.py) |
| CeciliaBot/EpicSevenAssetRipper | `2.0` 分支已有独立的 SSRA 实现，解析分块的组号、长度和校验字段。README 的主要示例仍是旧版 `data.pack`。 | 与 e7codex 及本项目读取器交叉核对分块格式。[SSRA 实现](https://github.com/CeciliaBot/EpicSevenAssetRipper/blob/40e73aeac3cf02a3cc2c9f11ac0618e009332d0b/app/util/SSRA.py) |
| Fribbels Optimizer | 静态英雄数据把 Arbiter Vildred 对应到 `c2007`、Cermia 对应到 `c1079`。导入器把 `g` 映射到星级、`z` 映射到觉醒。读到的 `units` 来自导入服务的响应。 | 核对持有字段和养成数据的候选含义。本机两个战斗缓存样本的 `g`、`z` 均为 6。导入器自身的响应结构不能直接当作本构建官服协议。[转换代码](https://github.com/fribbels/Fribbels-Epic-7-Optimizer/blob/02762bea478a10203764b364bf86a47b769b602f/app/js/lib/scanner.js#L565) · [静态英雄数据](https://github.com/fribbels/Fribbels-Epic-7-Optimizer/blob/02762bea478a10203764b364bf86a47b769b602f/data/cache/herodata.json) |
| NineS11942/ChaosZero-Toolkit | 面向《卡厄思梦境》的 `data.pack`、PLPcK 和本地化补丁。 | 遇到相同格式时可比对表结构。此次所查文件未提供 E7 大厅持有名单或等级控件的调用证据。[项目说明](https://github.com/NineS11942/ChaosZero-Toolkit/blob/46498080aaac67b633ffbc2cf7fd90b1e102f37f/README_EN.md) |

本机两个版本的清单均列出 177 个分块、100,363 项资源，各已安装 109 个分块。在每个已安装文件末尾读取 16 字节，与清单逐项核对 `SSRC` 标记、分块编号、校验值及文件长度。两版各 109 项全部匹配。这次对照校验字段及文件结构，未重新计算分块正文的 xxHash64。其余 68 个分块在各自安装中缺失，当前观测无法判定离线玩法具体需要其中哪些分块。

将截图的面板总值直接代入 Fribbels 的战斗力公式。下表依次列出攻击、防御、生命、速度、暴击率、暴击伤害、效果命中和效果抗性。按源码的浮点运算与整数截取，两次都低于原版显示。这个结果只检验了把截图读数直接当作该公式的输入，差异来源待定。[Fribbels 计算式](https://github.com/fribbels/Fribbels-Epic-7-Optimizer/blob/02762bea478a10203764b364bf86a47b769b602f/backend/src/main/java/com/fribbels/core/StatCalculator.java#L123)

| 英雄 | 截图面板总值 | 公式输出 | 原版战斗力 |
|---|---|---:|---:|
| 洁若米亚 | 4562、895、10937、160、89%、340%、0%、0% | 116,236 | [144,059](evidence/20261206-stove-main-hero-load/first-hero-list.png) |
| 执行官维德瑞 | 3482、1103、9873、234、84%、238%、5%、0% | 101,250 | [135,695](evidence/20261206-stove-c2007-detail/ring.png) |

### 持有实例、列表和装备页的等级

2023-11-21 的公开脚本快照给出了旧版的数据流。登录完成时，脚本将已取得的账号资料交给 `Account:setAccountInfo`。普通启动分支在 `startGame` 中处理账号资料，逐条用 `AccountData.units` 构造角色实例，把普通实例放进 `Account.units`。[账号资料交接](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/17.lua#L959-L966) · [启动分支](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/295.lua#L61-L67) · [账号资料处理](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6723-L6735) · [创建持有实例](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6971-L7001)

英雄列表浅复制 `Account:getUnits()` 的集合。选中时传递其中的角色对象，详情页把它交给当前页签。装备页读取对象的 `getLv()` 和 `getMaxLevel()` 交给等级控件。若角色已登记成长加成，旧版会复制角色、应用加成并刷新显示。这个流程可以解释大号在已进大厅的同一进程中断网后仍能切换英雄。构建 23 的方法名、控件及实机现象与它相符，当前版本实际执行的调用仍待验证。[列表来源](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/334.lua#L1457-L1481) · [选择事件](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/334.lua#L1498-L1501) · [详情页分发](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/345.lua#L1217-L1229) · [装备页与成长加成](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/803.lua#L139-L185) · [等级控件](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/354.lua#L1756-L1792)

**大号磁盘记录。** 上一轮用角色代码检索了索引中的值。本轮用另一条线索复查了同一指纹的文件。旧版 `updateUnitSummaryData` 将实例的当前等级写到 `game.unit.<实例编号>.lv`。构建 23 的 STOVE `config.db` 有 413 条索引可达记录，其中 374 个键符合该格式，值均为类型标记 `n` 加 8 字节小端浮点数。两名目标英雄各有两处战斗片段，均按同一英雄的实例编号配对到一条索引等级。另一个 Steam 安装有 1 个等级键，未配对到这两名英雄。[历史写入位置](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L4158-L4160) · [账号处理时的等级比较](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L7004-L7011) · [两端复核输出](evidence/20261206-stove-main-hero-load/instance-levels.json)

| STOVE 大号英雄 | 战斗片段的当前星级 | 累计经验 | 索引等级 | 原版装备页 |
|---|---:|---:|---:|---|
| 执行官维德瑞 `c2007` | 6 | 1,384,450 | 60 | [Max/60](evidence/20261206-stove-c2007-detail/ring.png) |
| 洁若米亚 `c1079` | 6 | 1,384,450 | 60 | [Max/60](evidence/20261206-stove-main-hero-load/first-hero-list.png) |

截图持有数为 370，索引等级键有 374 个。单个等级键只给出实例编号和等级，无法据此重建持有名单、辨认所有英雄或确定这四条差额的来源。旧版在角色对象构造后比较并更新等级摘要。现有证据支持把摘要作为核对读数使用，把本地账号资料交给原版客户端的入口仍待定位。

### 用本地测试名单核对经验边界

两份构建 23 的角色表将维德瑞和洁若米亚均列为 `type=character`、初始五星。旧版普通角色按初始星级选择经验列，按当前星级乘 10 计算上限。第 N 行记录升出 N 级所需的累计经验，达到阈值即升级。这两名六星样本使用 `tier5`、上限 60。另复跑了关卡 `con001` 的 58 级助战，它是 `type=monster`，其 1,180,650 经验可核对表的行号，怪物上限在旧版使用独立配置。[角色初始化](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L1092-L1099) · [定级](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L873-L897) · [上限与经验列](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L5543-L5571) · [关卡助战观测](evidence/20261206-stove-supporter-exp/con001.json)

| 目标等级 | 少 1 点的经验 → 推算等级 | 达到阈值的经验 → 推算等级 |
|---|---|---|
| 58 | 1,180,649 → 57 | 1,180,650 → 58 |
| 59 | 1,275,049 → 58 | 1,275,050 → 59 |
| 60 | 1,384,449 → 59 | 1,384,450 → 60 |

对两份资源各用独立的临时 SQLite 运行本地 HTTP 服务，通过现有接口将维德瑞从 60 改到 59，再改到 58。每轮重新请求名单及两人详情，用名单中的等级生成刚好达到该级的经验样本。洁若米亚三轮均为 60。服务重启后两人的等级分别为 58 和 60。旧账号模式中没有记录上限的英雄跳过换算。这些是本地工具的读数，原版画面目前只观察到大号两人均为 Max/60。[边界与重启读数](evidence/20261206-stove-main-hero-load/instance-levels.json) · [名单经验核对工具](../../tools/inspect_roster_experience.py)

以下第一条命令只读游戏退出后的配置。最后两条用于核对正在运行的本地测试服务，服务按本项目 README 中的 `--profile main` 方式启动。经验工具根据保存的上限推算普通角色当前星级，输出达到该级的最低经验；存档里原先只保存了等级和上限。

```powershell
python -B -X utf8 tools/inspect_cached_team_exp.py F:/Software/STOVE/Games/EpicSeven/config.db c2007 c1079 --level-summaries
$roster = (Invoke-RestMethod 'http://127.0.0.1:8765/heroes') | ConvertTo-Json -Depth 8 -Compress
$roster | python -B -X utf8 tools/inspect_roster_experience.py F:/Software/STOVE/Games/EpicSeven/gameres
```

### 英雄实例编号与队伍席位

2023 年普通账号初始化先创建持有实例，再调用 `buildTeamInfo`。角色输入提供 `id` 时可用作 `uid`。`buildTeamInfo` 取出队伍的非空英雄席位，按其中的编号调用 `getUnit`，用实例的 `inst.uid` 查找后把对象放入对应位置。另有 `getUnitsByCode` 遍历并返回同一角色代码下的多份实例。[初始化次序](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6789) · [组建队伍](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L1875-L1905) · [输入编号](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L1066) · [按实例或代码查找](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L2171-L2214)

构建 23 的 STOVE 大号战斗缓存中，两处可配对的片段均把执行官维德瑞放在第 2 位、洁若米亚放在第 3 位。两人各自的 `team.units[].unit.id` 为整数；以其十进制字符串查 `team_info.units`，对应节点内的 `id` 与原整数相等，`pos` 与外层队员的 `pos` 相等，经验也相符。该席位来自保存过的战斗，无法确定当前酒馆队伍或本次登录时传入的数据结构。

本地服务据此区分角色代码和持有实例编号。在每份平台资源的临时存档里，实例 2 与实例 3 均为 `c2007`，实例 1 为 `c1079`。通过实例接口将 2 号设为 59、58 级，所得经验分别为 1,275,050、1,180,650；3 号及洁若米亚都保持 60 级、经验 1,384,450。重启进程后按原编号重新读取三名英雄，结果一致。第二个维德瑞是本地测试人为加入的对照。原版客户端接收本地实例集合的位置尚待验证。[本地接口和复跑命令](../../README.md#按持有实例读取和改级) · [两份资源的 HTTP 读数](evidence/20261206-stove-main-hero-load/local-unit-instances.json)

### 历史装备页代码接收本地英雄经验

2023 年快照中，客户端把收到的账号资料按顶层键合并进一个表，`getAccountData()` 返回该表。旧版 `table.merge` 对每个键直接赋值。以 `units` 为例，同一键再次出现会替换其对应集合。这个历史行为可用于检查本地账号样本的组织方式。构建 23 如何把收到的资料交给角色构造函数仍需当前版本的证据。[顶层合并](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/4.lua#L1209-L1213) · [账号资料暂存](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/17.lua#L480-L484) · [取回集合](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/17.lua#L136-L138)

用临时大号样本正常启动本地 HTTP 服务，执行官维德瑞从 60 改为 59、58，每轮重新读取 `/account/units`，只把 `id/code/g/exp` 交给测试程序。角色定义和经验表来自本机 STOVE 构建 23。逐个核验公开快照中六份 Lua 文件的 Git blob 指纹后，在独立 Lua 运行时执行其中的账号检索、经验定级、详情页分发及装备页函数。测试程序负责构造普通角色对象，模拟 Cocos 节点，并记录装备页调用 `UIUtil:setLevelDetail` 时的两个数值参数。原版 Windows 程序、完整的角色构造流程和画面渲染未参与这个实验。[原版历史装备页函数](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/803.lua#L139-L185) · [实际执行的函数、输入与读数](evidence/20261206-stove-main-hero-load/historical-level-calls.json)

| 本地维德瑞经验 | 装备页传入的等级、上限 | 同轮洁若米亚 |
|---:|---:|---:|
| 1,384,450 | 60、60 | 60、60 |
| 1,275,050 | 59、60 | 60、60 |
| 1,180,650 | 58、60 | 60、60 |

随后把上轮手工构造普通角色对象的一步换成 2023 年的 `UNIT.create`、其输入字段归一化函数及 `makeInstData`。输入沿用本地 HTTP 返回的四个字段。每次构造后单独检查 `inst.uid`、`inst.grade` 和 `inst.exp`，再将该对象交给同一套历史详情页逻辑。三轮均得到上表的数值。数据库绑定、战斗状态、技能和 Cocos 节点在独立测试环境中模拟。两份构建 23 的 `[UNIT]` 清单均列有 `create`、`makeInstData`、`getUID` 和 `getGrade`，清单只给出名称和标识，当前 Windows 客户端调用构造函数的位置仍待实测。[历史构造函数](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L1071-L1119) · [构造实验读数](evidence/20261206-stove-main-hero-load/historical-unit-creation.json) · [当前版本的方法清单摘录](evidence/20261206-stove-main-hero-load/level-ui.json)

### 同一列表区分服务端改级、缓存改写与实例更新

使用正式 C# 服务、临时 SQLite 和同一个 Lua 会话，依次改变维德瑞的存档、模拟缓存和列表持有的实例。调用历史函数 `Account.addUnitsByUnitInfos` 装入名单，由 `UnitMain.createUnitList` 创建列表。以下等级直接取自交给 `HeroBelt:resetData` 的对象。每轮均检查它与账号按实例编号查出的对象相同，洁若米亚始终为 60/60。分别从 STOVE、Steam 的构建 23 生成角色与经验数据，结果一致。[账号装入](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6971) · [列表读取](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/334.lua#L1457) · [逐轮输出](evidence/20261206-stove-main-hero-load/historical-list-refresh.json)

| 同一会话中的操作 | 服务端维德瑞 | 列表实例 | 操作后的模拟等级缓存 |
|---|---:|---:|---:|
| 缓存预置 60，装入账号名单并首次打开列表 | 59 | 59 | 59 |
| 在服务端改级，随后重新打开列表 | 58 | 59 | 59 |
| 将缓存单独改回 60，再次打开列表 | 58 | 59 | 60 |
| 将服务返回的实例编号和养成数据交给历史 `Account.updateUnitByInfo`，读取已打开的同一列表 | 58 | 58 | 58 |

构建 23 的本机设置索引中，STOVE 有 374 个 `game.unit.<编号>.lv` 键，Steam 有 1 个，两份索引均未找到对应的无后缀键 `game.unit.<编号>`。模拟设置按此形态预置，历史函数在装入时把维德瑞的缓存写为按经验算出的等级。实验由测试程序显式传入名单和更新，数据库绑定、战斗、缓存和界面节点均在独立环境中模拟。当前版的存档读取者、消息格式及屏幕显示仍待实机验证。[原版设置文件指纹](evidence/20261206-stove-main-hero-load/startup-and-first-selection.json) · [按实例更新的历史实现](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L4100)

在当前 STOVE 和 Steam 主程序中，分别以 ASCII 和 UTF-16LE 搜索 `procAccountInfo`、`addUnitsByUnitInfos`、`updateUnitByInfo`、`updateUnitSummaryData` 和 `createUnitList`，两种编码下均为零次。实机曾记录的 `lobby_update` 和 `get_contents_data` 也均为零次。仅靠这两种明文检索无法定位构建 23 的名单入口。

接入验收先定位启动时装入持有名单的步骤，让全新进程读到本地 59/60。验证第二个值时，可在另一次冷启动前把存档设为 58。若要在同一运行中验证，则须确认本地更新已送达客户端角色实例。现有实机记录首次读到大厅时最近命令已是 `lobby_update`，记录没有覆盖更早的名单交接。[实机时间线](evidence/20261206-stove-main-hero-load/startup-and-first-selection.json)

开发者可在 Python 3.14 的研究环境安装 `lupa==2.8`，给下列命令传入构建 23 资源和上述公开快照的 `luajit-decoded/game` 目录。脚本校验四份 Lua 源文件的 Git blob 指纹，启动本地服务并检查四轮结果。

```powershell
python -B -X utf8 tools/check_historical_hero_list.py local/server-win-x64/E7.Server.exe F:/Software/STOVE/Games/EpicSeven/gameres $luaSnapshotDir
```

### 构建 23 的账号名单入口调查

2026-12-06。现阶段优先核对原版在进入大厅前如何装入英雄名单。上次 STOVE 正常启动，首次采到大厅时最近命令已是 `lobby_update`，启动前后两份样本中的 374 个实例编号及等级完全相同。重复打开详情页能观察到已有角色，无法据此判定新名单从哪里进入。[本机启动采样](evidence/20261206-stove-main-hero-load/startup-level-cache.json)

| 候选路线 | 本轮核对结果 |
|---|---|
| Steam 的其他启动方式 | 只读解析本机 Steam `appcache/appinfo.vdf` 的 App 5019180 条目。`config.launch` 只有一个 Windows x64 项，由 `ucldr_Epic7_SM_loader_x64.exe` 启动 `EpicSeven_Steam.exe`。本机应用元数据只列出 `public` 分支，其 Build ID 26453836 与安装清单一致。公开元数据可交叉核对启动项。这些记录仅覆盖 Steam 登记的选项。[应用元数据](https://api.steamcmd.net/v1/info/5019180) |
| 两版随包的接口或符号 | 两份 SSRA 清单的 SHA-256 均为 `38c210d7abe903db101caf1e297775c9b09b43abde805ab05ca00f72bbaa550d`，各含 100,363 条路径。按扩展名检索未见单列的 Lua 源码、PDB、Proto、FBS 或 IDL。唯一的 INI 仅含 `rescdn` 和 `global`。两个主程序均有 CodeView 记录，分别指定 `EpicSeven.pdb` 和 `EpicSeven_Steam.pdb`，安装内未找到这两份文件。两程序的具名 PE 导出数及 COFF 符号数均为零。此项检索只核对文件名、清单及 PE 元数据。[SSRA 读取器](../../tools/inspect_startup_resources.py) |
| E7 Forge 与 Fribbels | E7 Forge 的说明将完整名单的采集时机放在载入大厅期间。实时同步依赖外部解码服务，结果进入优化器。直接读取其随附导出样例，共含 10 名英雄、772 件装备。10 个英雄对象都有 `id`、`name`，均缺少 `code`、`g`、`exp`、`level` 和 `lv`。字段统计只针对这个样例。Fribbels 的导入说明同样以导出并合并到优化器存档为终点。两者公开的这条流程均未提供让原版读取本地名单的操作。[E7 Forge 同步说明](https://github.com/Mystic7AuDJa/e7-forge/blob/60d895eef9b8f4b97fbf6a7d71c4d5d7f2716a56/README.txt#L17-L32) · [同步数据方向](https://github.com/Mystic7AuDJa/e7-forge/blob/60d895eef9b8f4b97fbf6a7d71c4d5d7f2716a56/README.txt#L102-L113) · [样例](https://github.com/Mystic7AuDJa/e7-forge/blob/60d895eef9b8f4b97fbf6a7d71c4d5d7f2716a56/data/sample-fribbels-export.json) · [Fribbels 导入说明](https://github.com/fribbels/Fribbels-Epic-7-Optimizer/blob/02762bea478a10203764b364bf86a47b769b602f/README.md#L309-L323) |

2023 年公开脚本给出了两个具体调用点。登录完成时，`Login:getAccountData()` 的返回值传给 `Account:setAccountInfo`，后者写入 `AccountData`。随后 `startGame()` 在普通账号分支调用 `Account:procAccountInfo()`，读取 `AccountData.units` 并将其交给 `addUnitsByUnitInfos`。另一个出现在当前构建方法清单中的 `UNIT.restorePureData`，其历史实现向既有角色恢复生命、行动资源、死亡状态和经过时间，未读取英雄名单或经验。现有依据只够把它归为历史战斗状态恢复线索。[账号交接](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/17.lua#L958-L966) · [接收对象](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6656-L6662) · [启动调用](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/295.lua#L61-L67) · [读取名单](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6723-L6735) · [构造实例](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L6789) · [战斗状态字段](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/158.lua#L538-L555)

在两个当前主程序及各自外层解包的 `bin64/game.bin` 中，以区分大小写的 ASCII 和 UTF-16LE 查上述 `startGame`、`getAccountData`、`setAccountInfo`、`procAccountInfo`、`AccountData.units`、`addUnitsByUnitInfos` 和 `restorePureData`，均未命中字面量。运行包内部仍未解析。当前缺少构建 23 中实际接收账号名单的代码、接口说明或可重放输入。获得其中之一后，先在独立本地存档上验证该入口能取到一次 C# 响应，再请玩家在原版确认执行官维德瑞先后显示 59/60 和 58/60，每轮记录请求、响应与画面，洁若米亚作 60/60 对照。仅有方法名或缓存变化时，暂停重复大厅操作。

### 启动记录能辨认哪些账号操作

两份构建 23 的 STOVE 启动采样首次观察到的非空命令都是 `lobby_update`。2023 年的同名请求由大厅的 `onEnter` 发出，响应处理会更新货币和好友数量，也可合并 `account_data_update`，按实例编号查找已有队员。历史代码支持在进入大厅时更新部分账号数据。原版进入英雄页时曾出现的 `get_contents_data`，其历史处理函数读取支线进度和开放日程。两份采样都只保存最近命令标签，无法由此确认构建 23 在哪条响应中收到完整名单。[首次英雄列表采样](evidence/20261206-stove-main-hero-load/startup-and-first-selection.json) · [第二次启动采样](evidence/20261206-stove-main-hero-load/startup-level-cache.json) · [历史大厅请求](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/211.lua#L49-L89) · [大厅响应处理](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/479.lua#L157-L267) · [支线进度处理](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L446-L469)

历史 `startGame()` 在处理账号之后检查装备编号和特殊物品列表。对本机两版的 `config.db` 做只读索引遍历，均找到 `equip_maxUid0` 至 `equip_maxUid6`、`equip_artifactMaxUid`、`inventory.special_item_list` 共九个键。STOVE 的神器编号是数值，Steam 的是字符串。历史初始化会按条件写这些键，其他历史代码也会在后续操作中更新神器编号和特殊物品列表。现存键名可用于对照版本，无法确定某次启动执行了哪些函数或玩家英雄的来源。核验时的两份设置文件 SHA-256 依次为 `26907ecbbbb3481003050718b902b0d019c543405e3b26f9addeaddc64282b41` 和 `1dc46b9ce01541257a512d29193b53aaf30169154f61219059b2fbd66904b1bb`。[索引读取器](../../tools/inspect_cached_team_exp.py) · [历史初始化写入](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/295.lua#L61-L90) · [神器编号更新](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/560.lua#L2791-L2796) · [特殊物品更新](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/566.lua#L367)
