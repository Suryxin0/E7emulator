# 原版客户端进入大厅时连接了哪些主机

2026-11-30 · STOVE PC · Meta TUN · 亚洲服 · 北京时间

本轮由用户从 STOVE 正常启动游戏并确认到达大厅。21:42:04.972 至 21:43:24.333，对同一个 `EpicSeven.exe` 进程取得 105 次有效快照。首次可以把本机实际建立的游戏进程连接与发布商域名对应起来。相比此前的进程连接计数，本次结果能区分同时存在的多条连接。[平台启动对照](STOVE-PC-平台依赖与区服交接.md)

## 观察结果

| 主机 | 首次看到已建立连接 | 命中快照数 / 105 | 最后一次看到 |
|---|---|---:|---|
| `ak-live-version.game.playstove.com` | 21:42:04.972 | 1 | 21:42:04.972 |
| `epic-down.game.playstove.com` | 21:42:04.972 | 105 | 21:43:24.333 |
| `static-resource.onstove.com` | 21:42:04.972 | 105 | 21:43:24.333 |
| `api.onstove.com` | 21:42:05.734 | 104 | 21:43:24.333 |
| `live-a-star-epic.game.playstove.com` | 21:42:07.261 | 2 | 21:42:11.839 |
| `sentry.onstove.com` | 21:42:07.261 | 102 | 21:43:24.333 |
| `apis.playstove.com` | 21:42:11.839 | 96 | 21:43:24.333 |
| `epic7-qa-sc.game.playstove.com` | 21:42:11.839 | 96 | 21:43:24.333 |
| `epic7-sc.game.playstove.com` | 21:42:12.603 | 95 | 21:43:24.333 |
| `live-a-gate-epic.game.playstove.com` | 21:42:12.603 | 95 | 21:43:24.333 |

游戏专属 SDK 在 21:42:06.985 的 `Base_SetGameProfile` 调用中记录了 `world_asia`。第一次观察到 `live-a-star-epic` 连接是 276 毫秒后；第二次见到是在 21:42:11.839。资源补丁完成记录写于 21:42:08.332，下载量为 0 文件、0 字节。随后 `live-a-gate-epic` 和两个带 `sc` 的主机均持续出现在快照中。这里只能确定观察顺序和套接字状态，无法由此判定地址何时下发、连接间是否有调用关系，或哪一条传输了大厅数据。

## 两项独立归属证据

- 先前两次正常启动及一次启动器退出的失败对照中，游戏专属 BaseSDK 日志均含 `api.onstove.com` 和 `static-resource.onstove.com` 的 URL。两次正常启动的 SDK 日志也出现 `apis.playstove.com`。这些域名有平台侧使用证据。
- 游戏安装目录 `temp` 中四个 `.c0` 文件的缓存 URL 指向 `epic-down.game.playstove.com`。按文件头记录的偏移检查正文，两项 MP3、一项 WebP 和一项 PNG 的格式特征与 URL 扩展名吻合。这证实该主机至少分发过游戏媒体。本次观察没有区分此主机每条连接的用途。

## 采样范围与复核

采样器先找到游戏 PID，再按 Meta 本地 IPv4 地址筛出属于该进程的 `ESTABLISHED` TCP 套接字。每次采样前后读取本机 Mihomo `cache.db` 有效事务的 `fakeip` 桶，只接受发布商域名与虚拟地址的正反向记录相符、且前后两次映射一致的结果。每行保留时间、PID、主机计数和未匹配数。虚拟地址由本机 TUN 分配，不能用作官网真实服务器 IP。

105 次快照均有未匹配连接，单次最多 6 条。短于采样间隔的连接、其他网卡、其他进程、UDP 和 IPv6 均可能未被记录。一次命中仅表明采样时存在已建立套接字。用户确认了大厅状态，精确进入时刻没有记录。本轮没有请求正文或逐主机字节计数，也未改变客户端目标地址。

进程快照保存在本地忽略目录 `local/host-attribution-20261130-214109/samples.jsonl`。如要复测，保持同一 TUN，先在项目根目录运行以下命令，再从 STOVE 启动游戏。输出文件路径应为尚不存在的新文件，默认等待启动 300 秒，发现游戏后采样 90 秒。[采样器](../../tools/observe_game_hosts.py)

```powershell
$metaIp = Get-NetIPAddress -InterfaceAlias Meta -AddressFamily IPv4 | Select-Object -First 1 -ExpandProperty IPAddress
python -X utf8 tools/observe_game_hosts.py local/game-hosts-rerun.jsonl $metaIp
```

下一项有区分力的证据，是把某个已知游戏动作与特定主机的收发活动对应，并与大厅静置对照。现有六帧的历史观察没有主机身份，无法追溯归给 `gate` 或 `sc`。确定连接用途与确定原版客户端能否指定独立业务服务，仍是两个问题。[此前的操作对照](STOVE-PC-英雄切换对照.md)
