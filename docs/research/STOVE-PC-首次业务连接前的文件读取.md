# 首次业务候选连接前读了哪些文件

2026-11-30 · 北京时间 · STOVE PC · 构建 23 · 游戏 PID 18264

用户通过 STOVE 正常启动。Windows 的文件读取事件和 TUN 套接字快照由两条独立观测取得，两者的游戏 PID 一致。网络侧 40 次快照没有采样错误。文件侧的已知测试文件产生 1 个可还原路径的读取事件。游戏侧保留了 83,245 个读取事件和 3,367 个打开事件，另有 6 个读取事件无法还原路径。分析按游戏进程和时间关联，仅将明确的 Read 事件视为读取。[网络观测方法](STOVE-PC-大厅启动连接归属.md) · [文件观测脚本](../../tools/Trace-StoveStartupFiles.ps1)

| 北京时间 | 本轮事件 |
|---|---|
| 22:02:15.222 | 游戏进程创建 |
| 22:02:15.299 | 首次记录读取 `userdef.xmb` |
| 22:02:15.705 | 首次记录读取 `gameres/manifest.ssra` |
| 22:02:16.206 | 首次采到 `ak-live-version` 与 `epic-down` 已建立连接 |
| 22:02:17.273 | 首次记录读取平台数据文件 `STOVEPCSDK3/data/BaseSDKData` |
| 22:02:17.592 | SDK 日志记录进入 `Base_GetUser` |
| 22:02:17.727 | 首次采到 `live-a-star-epic` 已建立连接 |
| 22:02:17.943 | SDK 日志记录进入 `Base_SetGameProfile`，调用内出现 `world_asia` |
| 22:02:18.631 | 首次记录读取 `config.db` |
| 22:02:18.954 | 首次记录读取已识别的 SSRC 分块。对应 `bin64_b01_0.ssrc`，清单将 `bin64/game.bin` 定位到此分块 |
| 22:02:18.960 | 首次记录读取包含 `ini/resource.ini` 的 `base_b01_0.ssrc` |
| 22:02:26.973 | 首次记录读取 `keep_config.db` |
| 22:02:28.402 | 首次采到 `live-a-gate-epic` 与 `epic7-sc` 已建立连接 |

本次最早观察到的 `star` 连接早于两份游戏设置库和已识别 SSRC 分块的首次可归属读取。按这次可见的读取顺序，将这些文件解释为发起首个 `star` 连接前现读的地址来源，缺少支持。对稍后的 `gate` 与 `sc` 不适用这个时序判断。早于 `star` 的文件中，`userdef.xmb` 的内部表示仍未解析；事后按 ASCII 和 UTF-16LE 检查 `BaseSDKData` 及其同名 SQLite 辅助文件，未找到三个业务候选的完整主机名。读取先后本身无法确认文件提供了地址。

上轮 `star` 首次快照在 SDK 的 `world_asia` 记录之后 276 毫秒，本轮则早于该调用记录 216 毫秒。网络时间是约每 0.76 秒观察已建立套接字的采样时刻，SDK 时间是日志标记。两次记录不支持把 `Base_SetGameProfile` 作为定位 `star` 连接的固定先决步骤。客户端何时首次取得区服标识仍待验证。

另核对了 SDK 配置目录中的两个候选文件。以首次观察到 `star` 连接为截止时刻，`StoveConfigs/debugConfig.json` 有两条打开事件，`StoveConfigs/launcherData.json` 有一条，两者均未记录到读取事件。事后检查对应本机路径时，两份文件均不存在。追踪未记录打开是否成功，因此没有依据将这两处路径当成已生效的地址配置。

这次只导出了匹配游戏及平台目录的路径。内存映射、其他进程的读取和不能匹配路径的事件未纳入比较。本轮 CSV 未保存读取偏移，所以只能说读过容纳资源的分块；目前脚本已为以后的运行保留 Windows 事件中的 ByteOffset。SQLite 检查只检索候选主机，不导出账户记录。短时原始 ETL 已按脚本在提取成功后删除。

复核原始统计可使用本机 `local/startup-files-20261130-220200/summary.json`、同目录 `files.csv` 及 `local/startup-file-host-pair/hosts-20261130-220116.jsonl`。本机 Windows 自带的 Kernel-File 提供程序需管理员权限才能启动追踪。先运行已知文件读取对照，避免把空采样误判为游戏没有读文件。

### 构建 23 启动时的角色表与成长指数表

按旧清单的 SHA-256 对照两份当前安装，再把事件中的分块名和读取长度，与该分块内所有资源的压缩长度逐项比较。下表四种长度在各自分块内各只对应一项资源，归档中各有一次同长度的读取。时刻为 11 月 30 日北京时间。旧 CSV 缺少读取偏移，表中“起始偏移”取自资源清单。[清单指纹](STOVE-PC-1.0.1031.0.json) · [逐表比对](evidence/startup-files-20261130-220200/hero-tables.json)

| 时刻 | 候选资源 | 分块 | 起始偏移 | 长度（字节） |
|---|---|---|---:|---:|
| 22:02:25.176579 | character_player.db | cat_db_b01_0.ssrc | 1,370,400 | 229,178 |
| 22:02:25.182341 | exp.db | cat_db_b00_0.ssrc | 4,611,136 | 18,086 |
| 22:02:25.415279 | account_growth_index.db | cat_db_b00_0.ssrc | 5,728 | 10,075 |
| 22:02:25.415319 | account_growth_index_reward.db | cat_db_b01_0.ssrc | 0 | 4,847 |

在首尾两条之间的 0.239 秒内，同样的方法在这两个分块中一共匹配到 262 张不同的候选表，涵盖角色、怪物、背景和音乐等。更符合启动时成批读取静态定义的解释。12 月 6 日另一次运行在大厅里出现 `update_account_growth_index_score`；两份构建 23 的成长指数表均有 71 行，其中装备 58 行、英雄 9 行、神器 4 行。英雄条件为刻印档位及战斗力至少达到 150,000、180,000、200,000、220,000 的英雄数量。命令名与这些统计相符，但缺乏当次计算输入、执行位置及持有实例编号。两次运行的时间轴应分别解读。[12 月 6 日实测记录](STOVE-PC-大厅关闭TUN后查看英雄.md#1735-正常启动与首次英雄入口实测)

复跑下面的命令可比较已有记录。对于含有效 `offset` 的新记录，工具按实际读取的半开字节区间分别统计与目标资源部分重叠、覆盖整个资源的次数。[读取范围核对工具](../../tools/inspect_hero_table_reads.py)

```powershell
python -B tools/inspect_hero_table_reads.py F:/Software/STOVE/Games/EpicSeven/gameres docs/research/evidence/startup-files-20261130-220200/files.csv
```
