# 苍穹伊莉娜芙的三个技能图标

在 2026-11-30 的英雄列表截图中，界面显示的名字是苍穹伊莉娜芙。对比 STOVE PC 资源构建 23 之后，三个技能槽各自最接近的本地图片都带有 `c2113`，末尾编号与屏幕从左到右的顺序一致。这是当前构建中可以复核的美术资源对应关系。英雄表主键、技能公式、技能强化等级的数据来源，以及原版客户端收发的字段仍待验证。[实机观察和截图哈希](STOVE-PC-首次英雄列表观察.md)

| 技能槽 | 截图强化标记 | 最接近的文件 | 平均绝对误差 | 第二名 | 第二名误差 |
|---|---|---|---:|---|---:|
| 左 | +1 | `skill/sk_c2113_1.png` | 24.08 | `skill/sk_c2049_3.png` | 29.38 |
| 中 | +2 | `skill/sk_c2113_2.png` | 39.51 | `skill/sk_c4023_1.png` | 54.69 |
| 右 | +1 | `skill/sk_c2113_3.png` | 34.32 | `skill/sk_m9246_3.png` | 59.05 |

比较对象是清单中 `skill/` 直属目录的全部 1,705 张 PNG。每个技能槽独立搜索，评分前没有按英雄名、文件编号或槽位过滤。以截图中图标的近似中心为基准，对四种边长及横纵三个偏移各自取样。截图裁块与资源图统一缩放至 32×32，取中央 18×18 的 RGB 通道计算平均绝对误差，每张候选保留误差最低的裁法。误差越小表示颜色越接近。取中央区域减少了边框和右上角强化标记的影响。第一槽与第二名差距较小，判断同时用到了另两个槽位的独立结果。

## 角色数据的读取进度

下段记录图标比较当时的进度。后续已用角色子表和简体中文表核实 `c2113` 的记录键、名称和三个界面字段。[后续静态记录核验](STOVE-PC-英雄静态记录.md)

`db/character.db` 解包后是 561 字节的制表符文本。表头为 `YUNADBSET` 和 `FILTER`，其中一行引用 `character_player`，筛选列为 `*`。对应的 `db/character_player.db` 解包后为 372,803 字节，简体中文 `text/zhs/text.db` 为 23,432,562 字节。在这两份正文中按 UTF-8 查找三名已观察英雄的中文全名，均未命中。目前能定位角色子表，尚不能从中读出苍穹伊莉娜芙的职业、属性或星座。截图中这些值可作为未来读取器的独立验收样本。

## 本机复跑

在项目根目录执行下列命令。系统 Python 3.14 负责读取 SSRA 和解压分块，Codex 自带的 Python、Pillow 和 NumPy 负责比较图像。比较程序适配这张 2560×1376 截图的技能栏位置，输出包括截图 SHA-256、候选数量和各槽位前两名。[比较程序](../../tools/compare_hero_skill_icons.py)

```powershell
$resourcePython = (Get-Command python).Source
$imagePython = "$env:USERPROFILE/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/python.exe"
& $imagePython tools/compare_hero_skill_icons.py compare local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/game/gameres "F:/Codex/pictures/epicseven 2026-11-30 20-36-26-330.jpg" --resource-python $resourcePython
```
