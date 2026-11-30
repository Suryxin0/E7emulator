# E7Emulator

为《第七史诗》原版 Windows 客户端独立实现服务端。当前研究对象是 STOVE 版，初期目标是本地正常游玩，长期目标是尽可能覆盖原有玩法。已将原版客户端的一条启动连接送达本地 TCP 监听器。本地英雄服务可保存等级，游戏界面读取本地存档仍待联调。

截至 2026-12-01，原版客户端还不能依靠本地服务进入大厅。本地 SQLite 中苍穹伊莉娜芙为 49 级，原版界面实测为 50 级。下次从大厅加载时持有英雄数据的来源和请求响应关系继续，验收目标为同一原版详情页依次显示本地的 49 和 48 级。当前项目的实测元数据、截图和测试存档已归档。[实测资料](docs/research/evidence) · [测试存档](examples/hero-account.sqlite)

为了接入本地服务端，可以给原游戏客户端打补丁，调整启动流程或连接方式。验收以游戏内容和操作体验为准，沿用原有角色、资源、界面、动画和玩法。第一次联调的目标是让客户端发起一项业务请求，并在原有界面显示本地服务端返回的数据。

- [需求理解、技术判断和下一步](docs/项目启动报告.md)
- [STOVE 客户端文件清单 · 1.0.1031.0](docs/research/STOVE-PC-1.0.1031.0.json)
- [STOVE 启动与接入可行性 · 版本副本及平台依赖](docs/research/STOVE-PC-启动与接入可行性.md)
- [区服选择、资源下载与游戏会话的来源核验](docs/research/STOVE-PC-区服与启动配置来源.md)
- [两次正常启动的 STOVE 依赖、区服交接与独立运行条件](docs/research/STOVE-PC-平台依赖与区服交接.md)
- [原版客户端进大厅时的主机连接与资源、平台归属](docs/research/STOVE-PC-大厅启动连接归属.md)
- [两次返回大厅时的主机收发与静置对照](docs/research/STOVE-PC-返回大厅主机对照.md)
- [Steam 旧备份与 STOVE 的 TCP 3333、资源清单和 SDK 对照](docs/research/Steam旧备份与STOVE连接对照.md)
- [业务主机名的本地来源核验](docs/research/STOVE-PC-业务主机名来源核验.md)
- [首次业务候选连接与同一游戏进程的文件读取顺序](docs/research/STOVE-PC-首次业务连接前的文件读取.md)
- [userdef.xmb 的设置职责与 Ghidra 核验](docs/research/STOVE-PC-userdef设置职责.md)
- [首次实机观察 · TUN 网卡与英雄列表](docs/research/STOVE-PC-首次英雄列表观察.md)
- [英雄切换对照 · 再次进入列表与返回大厅](docs/research/STOVE-PC-英雄切换对照.md)
- [苍穹伊莉娜芙 · 三个技能图标与本地资源的对应关系](docs/research/STOVE-PC-苍穹伊莉娜芙技能图标核验.md)
- [英雄静态记录 · 三名英雄的表键、中文名、属性、职业和星座](docs/research/STOVE-PC-英雄静态记录.md)
- [历史对话转录 · 124 页](docs/research/E7Emulator_对话资料包/第七史诗_完整对话记录.md)

实机联调以 STOVE 正常更新后的当前安装为目标。已有的主程序 `1.0.1031.0`、STOVE 安装版本 `54`、资源构建 `23` 副本用于复现历史观察。更新后分别记录这三个版本，按变更重测受影响的资源读取、启动流程或业务交互。原版客户端与独立服务端的业务交互仍待验证。

下方示例的资源目录可以使用当前安装的 `F:/Software/Games/EpicSeven/gameres` 或留存副本。读取器支持按 SSRA v4 布局解析清单，输出实际资源构建号，并检查索引与分块边界。目前用真实客户端资源验证过的构建号为 23。

## 本地测试账号的英雄等级

从项目根目录启动服务。首次启动时，服务用已有的三名英雄样本初始化 SQLite 存档 `local/hero-account.sqlite`。英雄姓名、职业和技能定义来自指定的客户端资源目录。HTTP 路径和 JSON 字段属于项目的测试接口，正式游戏客户端的协议仍待验证。[服务程序](tools/serve_local_heroes.py)

```powershell
python -B -X utf8 tools/serve_local_heroes.py F:/Software/Games/EpicSeven/gameres
```

在另一个 PowerShell 窗口中读取苍穹伊莉娜芙的详情，把测试账号中的等级设为 49，再读一次。写入接口用于编辑测试数据。停止服务后用同一条启动命令重开，再执行最后一行，应显示 49 级。需要独立存档时，启动命令可传 `--save` 指定文件。

```powershell
$heroUrl = 'http://127.0.0.1:8765/heroes/c2113'
Invoke-RestMethod $heroUrl | Select-Object name, level, level_display
Invoke-RestMethod -Method Put -Uri "$heroUrl/level" -ContentType 'application/json' -Body '{"level":49}' | Select-Object name, level
Invoke-RestMethod $heroUrl | Select-Object name, level, level_display
```

### 怎样验证游戏已经接入

服务加 `--trace-peer` 启动后，在 Windows 环回连接建立时会输出 `tcp_accept`、对端端口与 PID。在写出测试接口响应后输出 `http_response`、状态码、英雄 ID 和等级。短连接或套接字查询失败时 PID 可能为 `null`。响应日志只能证明服务端写出了数据。

本机隔离实验使用单独的 Mihomo 实例、显式 HTTP 代理和测试域名 `e7-route.test`，保持目的端口 8765。测试客户端通过代理取得苍穹伊莉娜芙的 49 级详情，另一未匹配的测试域名得到 502。服务端看到的 PID 与该代理进程一致。该实验没有启用 TUN、启动游戏或修改当前 VPN 配置。

进一步对照了 Windows 进程名和目标域名能否同时生效。两个测试域名在隔离实例中均解析到本机。规则只放行 `python.exe` 请求 `e7-route.test`，其余组合在测试代理中显式拒绝。该组合取得 HTTP 200 和 49 级英雄详情。同一进程请求对照域名、`curl.exe` 请求任一测试域名，均得到 502。此结果验证了显式代理下的进程与域名分流，游戏经 TUN 的路径仍待实测。

23:09 另做了一次真实进程测试。保留 STOVE 和原有 TUN，在原发行加载器的进程环境中指定一次性本地代理。Windows 套接字表确认游戏 PID 12368 与该环回代理端口建立过连接。SDK 随后记录 `IPC Connect Failed` 并要求从启动器运行，游戏退出。目标 `live-a-star-epic` 的定向规则和本地探测监听器均未命中，本轮没有英雄业务请求。[单次路由实验](tools/test_stove_proxy_route.py)

23:13 从带临时代理环境的 STOVE 正常点击开始游戏，用户确认进入大厅。游戏 PID 17940 的 SDK 完成初始化并提交 `world_asia`。55 秒内采到了该进程经现用 TUN 连接 `live-a-star-epic`，没有采到它连接临时代理入口；目标代理规则和探测监听器均未命中。大厅另一次快照将 `live-a-gate-epic` 的远端端口定位为 TCP 5443、`epic7-sc` 定位为 TCP 80。端口只描述传输目的地。这个样本表明，给 STOVE 设置代理环境变量没有将本次目标连接送到本机探测监听器。后续优先验证现用 TUN 能否按进程和目标临时分流。

使用 `--control` 可单独复核探测监听器。进行正常启动对照时，先从托盘退出 STOVE，再运行 `python -B -X utf8 tools/test_stove_proxy_route.py --via-stove`。从新开的 STOVE 点击开始游戏。工具最多等待启动五分钟，看到游戏后观测 55 秒。目标规则命中且监听器接到连接后即结束，监听器不读取游戏数据。临时代理随测试结束关闭；退出这次启动的 STOVE 后从原快捷方式打开，即恢复日常启动环境。

实机验收有两步。先把游戏进程发起的一条连接与本地监听记录对应起来。若经代理转发，还要核对代理入口的游戏进程、原目标与该次转发记录。再把本地测试账号的英雄设为 49 和 48 两个不同等级，分别刷新原有英雄详情页，同时核对请求、响应和显示值。客户端使用的端口、传输方式与消息格式仍需匹配，单独改变域名解析不会把游戏流量转换为本项目的 HTTP/JSON 接口。

23:25 独立测试网卡 `E7RouteTest` 收到 PowerShell 发向文档测试地址的连接，Mihomo 记录匹配的进程和目的地址，本地监听器接受连接。退出后测试网段路由已清理。实机模式 `tools/Test-TunControl.ps1 -GameProbe` 在管理员 PowerShell 中运行，先对照当前 DNS 与猫熊缓存，再给该虚拟 IP 添加一条临时系统主机路由。临时网卡仅将匹配游戏进程和目标地址的 TCP 连接送到探测监听器，同地址的其余流量配置为转交现用 VPN。探测器不读取应用数据，最多等待 120 秒，最后清理临时路由并核对原选路。

23:31:49 从 STOVE 正常启动后，Mihomo 记录 `EpicSeven.exe` 连接 `198.18.0.76:3333/TCP` 并命中 `E7-GAME`。目标地址当时映射到 `live-a-star-epic.game.playstove.com`。本地监听器接受连接后关闭，脚本报告 PASS 和路由清理成功。截图显示「网络连接异常，请重新连接。」及 `code:302`。后续查询确认目标选路已恢复到 Meta，用户点击重试后进入大厅。该次测试没有交换游戏业务消息，该端口的应用协议和启动请求的用途仍待确认。

## 运行第一个英雄详情样本

在项目根目录使用 Python 3.14 和本机的构建 23 副本运行下列命令。程序输出一条 JSON 详情，从角色表和简体中文表读取名字、属性、职业、星座及三个技能键，再按技能键关联持有样本中的强化值。[持有样本](examples/owned_hero/c2113.json) · [详情程序](tools/hero_detail.py)

```powershell
python -X utf8 tools/hero_detail.py local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/game/gameres examples/owned_hero/c2113.json
```

样本对应苍穹伊莉娜芙。输出应显示「光明属性」「骑士」「巨蟹座」、`Lv. Max/50` 和按槽位排列的强化值 1、2、1。本例将截图中的 `Max/50` 表示为当前等级 50、当前上限 50。持有样本字段及 JSON 输出采用项目自己的格式，目前验证范围为本地读取与组合。[截图观察](docs/research/STOVE-PC-首次英雄列表观察.md) · [静态记录核验](docs/research/STOVE-PC-英雄静态记录.md)

## 复跑两轮英雄切换

在项目根目录运行下列命令。`--members` 按实机列表中前三名的显示顺序传入持有样本，`--actions` 中的数字代表从 1 开始的列表位置。输出 JSON 的 `roster` 给出样本顺序，`events` 逐步给出当前画面、选中位置和详情。[列表回放程序](tools/hero_roster.py) · [实机操作记录](docs/research/STOVE-PC-英雄切换对照.md)

```powershell
python -X utf8 tools/hero_roster.py local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/game/gameres --members examples/owned_hero/c2113.json examples/owned_hero/c2007.json examples/owned_hero/c2109.json --actions open 2 lobby open 3 lobby
```

| 操作 | 选中位置 | 详情 |
|---|---:|---|
| 打开列表 | 1 | 苍穹伊莉娜芙，50 级 |
| 选第二位 | 2 | 执行官维德瑞，41 级 |
| 返回大厅 | — | 无 |
| 再次打开列表 | 1 | 苍穹伊莉娜芙，50 级 |
| 选第三位 | 3 | 海军上校兰蒂，39 级 |
| 返回大厅 | — | 无 |

三个名字和列表顺序有实机观察记录。维德瑞和兰蒂的等级取自同一张原始截图的右侧列表。两人的等级上限和逐技能强化值在截图中不可见，样本输出 `null`。重新打开时选中首位是对此次账号及排序的复现。列表选中状态在正式游戏中由哪一端维护仍待核验。
