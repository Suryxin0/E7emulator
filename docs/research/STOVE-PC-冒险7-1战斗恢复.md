# 构建 23 的冒险 7-1 战斗恢复记录

从 STOVE 大号的一份 `config.db` 重建了「7-1.天空追击者之路」的战斗快照。关卡编号为 `con001`，地图为 `con00100`，战斗恢复格式为 `1.1`。同一份快照分别与 STOVE、Steam 的构建 23 关卡数据比对。两次都还原出相同的队伍、路线与敌人总表。[逐项读数](evidence/20261206-stove-main-hero-load/con001-checkpoint.json)

## 快照从哪里来

在按索引遍历设置文件时，没有找到仍然有效的本关战斗快照。在索引以外找到一个结构可读、值为 JSON 空数组的 `game.restore_battle_data` 旧条目。其后从字节偏移 35,199 起，保留了 33,028 字节的连续文本。它从 `eam_index"` 开始，到该对象闭合并以零字节结束。根据历史导出函数的键名补入三个字节 `{"t`，即可解析为一个对象。该字段的数值也与独立保留在 `team.team_index` 的值相同。更早处是否原有其他顶层字段无法从这份残留确定。工具只在同一段未被索引占用的空间里读取，`--indexed-only` 会拒绝该残留。[读取工具](../../tools/check_battle_checkpoint.py) · [历史快照字段](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/184.lua#L4608-L4633)

得到的对象包含地图、初始队伍、已开始战斗的数据、战斗状态、队员恢复状态和剧情进度。队伍里有布里克、执行官维德瑞、洁若米亚、迪埃妮，以及另一项 `s0002`。四名出战英雄的位置和实例编号在入场队伍、恢复用站位和按实例编号索引的恢复状态中逐一对应。原始设置库副本保存在本机 `local/battle-checkpoints/` 下，以 SHA-256 命名。仓库中的核对结果只记录角色代码、关卡和实验数值。

## 一份实际队伍与三波敌人

| 路线次序 | 地图节点 | 内容 | 敌人数 | 该节点经验字段 |
|---:|---|---|---:|---:|
| 1 | `con00100_1` | 空节点 | 0 | 0 |
| 2 | `con00100_2` | 战斗 | 3 | 2,820 |
| 3 | `con00100_10` | 战斗 | 4 | 2,820 |
| 4 | `con00100_15` | 普通宝箱 | 0 | 0 |
| 5 | `con00100_16` | 战斗 | 4 | 2,820 |

五个节点的次序和逐波敌人来自快照。`level_enter_adventure` 与 `level_stage_1_info` 独立对应到同一地图。`level_enter_drops` 给出的三波、总经验 8,460 及四种敌人的数量、等级、星级和强化值，与快照逐项一致。该表提供关卡汇总数据，逐波的站位与随机掉落仍以这一次战斗为限。记录未覆盖本次领取奖励后的账号状态。

另从同一设置文件中直接解析了深渊 70 层的一段地图 JSON，未补任何前缀。地图为 `abyss07000`，两波各四名敌人，均为 80 级，节点经验之和为零。STOVE 构建 23 的 `level_enter_battle` 指向同一地图，`level_enter_drops` 的波数、经验和五种敌人的数量、等级、星级及强化值也逐项匹配。该段只用于复核敌人总表在另一种 PvE 玩法中的含义，未拿来做续战实验。

## 把本地英雄经验交给恢复函数

2023 年公开快照的 `get_restore_battle` 从设置读取战斗数据、选队，再将地图、队伍和恢复对象交给 `BattleLogic:makeLogic`。隔离实验替代了场景、战斗构造器及角色对象外围依赖，实际执行原有的格式检查、恢复入口、按实例查找及 `BattleLogic.loadRestoreData` 函数。实验先把四个角色排成逆序，逐一核对恢复后的编号、席位、生命、经验、行动资源、技能冷却、传给状态恢复方法的对象及队伍资源。当前两版资源的 BattleLogic 清单都列有 `makeLogic`、`loadRestoreData` 和 `exportPureLogicData`。方法名只确认当前版本仍有这些条目。[历史恢复入口](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/194.lua#L839-L864) · [恢复经验与站位](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/169.lua#L5353-L5409) · [实验环境](../../tools/check_historical_battle_restore.lua)

两轮平台资源核验均使用临时 C# 服务和独立 SQLite 存档。测试程序将 `/account/units` 中执行官维德瑞的经验交给内存中的战斗样本，通过两边各自唯一的角色代码选定要比较的实例。每次都在恢复完毕后读取战斗对象的经验，洁若米亚保持 1,384,450。

| 本地服务等级 | 入场队伍经验 | 续战记录经验 | 恢复后战斗对象的经验 |
|---:|---:|---:|---:|
| 59 | 1,275,050 | 1,384,450 | 1,384,450 |
| 59 | 1,275,050 | 1,275,050 | 1,275,050 |
| 58 | 1,180,650 | 1,180,650 | 1,180,650 |

构建 23 在进入大厅时如何装入账号英雄仍待确认。旧版续战入口在构造战斗前要先选择已有队伍。本轮也核对了构建 23 简中表，推荐编队文案明确排除未持有英雄，骑士团的复制攻击队也有相应的持有检查。两版的 `unit_share` 布局用于面板展示。STOVE 的 17 份竞技场和 5 份世界竞技场回放文件均以 `E7RP` 和字节 `01` 开头，未从中验证账号名单导入或当前原版离线播放。下一项 PvE 实机测试需取得由游戏正常保存、仍在设置索引中的快照，记录原版正常续战前后的队伍、节点及状态。原版英雄页仍按本地请求、响应及对应画面独立验收。[项目验收点](../项目需求基线.md#阶段验收点)

## 复跑

用 Python 3.14 运行。第一个命令只依赖项目读取器。第二个命令还需要开发依赖 `lupa==2.8`、已发布的 C# 服务及指定公开提交中 `luajit-decoded/game` 下的 4、169、184、194 四份 Lua 文件，工具会核对 Git blob 指纹。

```powershell
$db = 'local/battle-checkpoints/26907ecbbbb3481003050718b902b0d019c543405e3b26f9addeaddc64282b41.db'
$gameres = 'F:/Software/STOVE/Games/EpicSeven/gameres'
python -B tools/check_battle_checkpoint.py $db $gameres
python -B tools/check_battle_checkpoint.py $db $gameres --lua-source $luaSnapshotDir --server local/server-win-x64/E7.Server.exe
```
