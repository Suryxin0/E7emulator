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
