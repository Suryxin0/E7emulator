# E7Emulator

E7Emulator 的最终目标是做出可实际游玩的《第七史诗》私服，逐步由自建服务端承接账号、游戏业务、战斗结算和进度保存，为本地离线游玩及玩家自建联机提供服务。首个兼容路线使用 STOVE 版原版 Windows 客户端，让玩家在官方服务、STOVE 登录和资源下载停止后仍可用预先保存的文件启动、游玩并恢复存档。项目目标、玩法范围、存档要求及阶段验收条件见[项目需求基线](docs/项目需求基线.md)。

STOVE 欧服原版客户端已通过本地服务发出两段 `login_t1` 和 `stove_gs`。最新本地 TUN 实测仍然黑屏，监听器没有收到 `lobby_update`。x64dbg 无法打开游戏或 Wellbia loader 进程。Elysium 外挂在官方 STOVE 战斗中成功注入并记录了 Lua 引擎状态，但这还没有复现本地网关路径。当前下一步是在本地 TUN 黑屏时用 Elysium 注入，同时捕获它临时加载的 `WinMem.sys` 驱动。[最新交接文档](docs/research/交接文档-2026-12-12.md) · [驱动捕获器](tools/Capture-ElysiumKernelDriver.ps1)

当前主线是定位 build-28 客户端收到本地 `stove_gs` 后的初始化失败。服务端已覆盖成功登录、选服、大厅和已观察的启动响应，自动测试通过，原版客户端对合成账号/大厅链的接受仍未验证。7-1 战斗与奖励是后续产品阶段，不是当前故障的替代分支。[当前 STOVE 专项计划](.planning/2026-12-09-stove-private-server/task_plan.md) · [当前研究发现](.planning/2026-12-09-stove-private-server/findings.md) · [证据清单](docs/research/STOVE-gateway-evidence-inventory.md)

已从大号 STOVE 设置库的旧记录重建冒险 7-1 的战斗快照，用两份构建 23 资源核对了三波敌人与经验，并在隔离的历史 Lua 恢复函数中读回四名英雄的战斗状态。当前 Windows 客户端的续战、通关与发奖仍待验证。[天空追击者之路的战斗记录](docs/research/STOVE-PC-冒险7-1战斗恢复.md)

STOVE 大号上的执行官维德瑞（`c2007`）原版详情页和小号苍穹伊莉娜芙作为既有测试样本。通过本地存档改级并让 STOVE 原版界面显示结果的联调尚未完成，当前优先完成本地业务响应阶段门。[大号原版详情](docs/research/evidence/20261206-stove-c2007-detail/artifact.png)

为了接入本地服务端，可以给原游戏客户端打补丁，调整启动流程或连接方式。验收以游戏内容和操作体验为准，沿用原有角色、资源、界面、动画和玩法。第一次联调的目标是让客户端发起一项业务请求，并在原有界面显示本地服务端返回的数据。

## 服务端技术栈与分阶段扩展

正式服务端采用 **C# / .NET 10**，玩家存档采用 **SQLite**。实现按模块化单体推进，先打通 STOVE 原版客户端与本地单人服务的垂直切片，再逐步扩展完整游戏业务、离线玩法和好友联机。当前可读取英雄名单、按持有实例改级，并在事务中迁移旧版 SQLite。ASP.NET Core 只监听本机，提供管理和测试接口。Python 3.14 用于开发期提取静态资源、运行对照原型和回归测试。准备好的 Windows x64 发布目录自带 .NET 和 SQLite，玩家可以整目录复制运行。[服务源码](src/E7.Server) · [存档验证](tools/check_local_unit_instances.py)

本机 HTTP/JSON 接口用于管理和测试存档。原版客户端内已发现网关加密接口签名和协议标签，实际握手与业务消息格式仍待静态引用、资源和在线实流共同确认。接入时复用同一套账号读写逻辑。2023 年的英雄构造和装备页 Lua 函数已在独立测试中从本地经验算出预期等级，游戏内等级联调和完整离线发行物验收仍待完成。[历史函数实测](docs/research/evidence/20261206-stove-main-hero-load/historical-unit-creation.json) · [离线验收条件](docs/项目需求基线.md#阶段验收点)

## 项目资料

- [需求理解、技术判断和下一步](docs/项目启动报告.md)
- [STOVE 客户端文件清单 · 1.0.1031.0](docs/research/STOVE-PC-1.0.1031.0.json)
- [STOVE 启动与接入可行性 · 版本副本及平台依赖](docs/research/STOVE-PC-启动与接入可行性.md)
- [区服选择、资源下载与游戏会话的来源核验](docs/research/STOVE-PC-区服与启动配置来源.md)
- [两次正常启动的 STOVE 依赖、区服交接与独立运行条件](docs/research/STOVE-PC-平台依赖与区服交接.md)
- [原版客户端进大厅时的主机连接与资源、平台归属](docs/research/STOVE-PC-大厅启动连接归属.md)
- [两次返回大厅时的主机收发与静置对照](docs/research/STOVE-PC-返回大厅主机对照.md)
- 历史平台对照资料仍留在 `docs/research/`，不属于当前 STOVE 兼容目标。
- [业务主机名的本地来源核验](docs/research/STOVE-PC-业务主机名来源核验.md)
- [Fable 复核交接 · GatewayCryptoContext 与当前项目状态](docs/research/Fable复核交接-GatewayCrypto-2026-12-07.md)
- [原版客户端与本地私服路线评估](docs/research/路线评估与下一步-2026-12-07.md)
- [首次业务候选连接与同一游戏进程的文件读取顺序](docs/research/STOVE-PC-首次业务连接前的文件读取.md)
- [userdef.xmb 的设置职责与 Ghidra 核验](docs/research/STOVE-PC-userdef设置职责.md)
- [首次实机观察 · TUN 网卡与英雄列表](docs/research/STOVE-PC-首次英雄列表观察.md)
- [英雄切换对照 · 再次进入列表与返回大厅](docs/research/STOVE-PC-英雄切换对照.md)
- [苍穹伊莉娜芙 · 三个技能图标与本地资源的对应关系](docs/research/STOVE-PC-苍穹伊莉娜芙技能图标核验.md)
- [英雄静态记录 · 三名英雄的表键、中文名、属性、职业和星座](docs/research/STOVE-PC-英雄静态记录.md)
- [大号关闭 TUN 后首次查看、再次查看英雄及打开秘密商店的对照](docs/research/STOVE-PC-大厅关闭TUN后查看英雄.md)
- [历史对话转录 · 124 页](docs/research/E7Emulator_对话资料包/第七史诗_完整对话记录.md)

资源研究基线为 STOVE `1.0.1031.0`、安装版本 `54`、资源构建 `23`。业务探针实机测试使用当前安装的 `1.0.1053.0` 与资源构建 `28`。已验证两版的 TCPRequest 掩码一致。

下方示例使用当前 STOVE 安装的 `F:/Software/STOVE/Games/EpicSeven/gameres` 或留存副本。读取器支持按 SSRA v4 布局解析清单，输出实际资源构建号，并检查索引与分块边界。目前用真实 STOVE 客户端资源验证过的构建号为 23。

## 本地测试账号的英雄等级

开发者在项目根目录用 .NET 10 SDK 发布服务，再从自己保存的游戏安装生成 `hero-catalog.json`，放在 EXE 旁。该文件保存当前四个测试角色的定义和对应经验表。准备好后，复制整个发布目录即可在其他可写位置启动服务，运行时只需发布目录和玩家存档。

```powershell
dotnet publish src/E7.Server -c Release -r win-x64 --self-contained true -o local/server-win-x64
python -B -X utf8 tools/export_hero_catalog.py F:/Software/STOVE/Games/EpicSeven/gameres local/server-win-x64/hero-catalog.json
```

在发布目录运行以下命令。`--profile main` 选用大号样本，通过 EXE 同目录下的 `saves/main-account.sqlite` 保留进度。新建测试存档中的执行官维德瑞、洁若米亚均为 `Lv. Max/60`。使用已有项目存档时，可以用 `--save` 指定其绝对路径。英雄姓名、职业和技能定义来自准备好的本地资源，未观测到的技能强化值返回 `null`。[维德瑞样本](examples/main_account/c2007.json) · [洁若米亚样本](examples/main_account/c1079.json)

```powershell
.\E7.Server.exe --profile main
```

`GET /heroes` 一次返回当前测试账号的英雄详情，按角色编号排序。大号样本只有两名英雄。以下示例在另一个 PowerShell 窗口取一次名单，再从返回值中选出维德瑞。持有数、排序与原版账号的完整名单仍待联调。

```powershell
$roster = Invoke-RestMethod 'http://127.0.0.1:8765/heroes'
$roster.heroes | Where-Object hero_id -eq 'c2007' | Select-Object name, level_display
```

在另一个 PowerShell 窗口中读取详情。新建存档的初始值为 `Lv. Max/60`。以下操作只写入项目的本地 SQLite，依次读回 `Lv. 59/60` 和 `Lv. 58/60`。停止服务后用同一条启动命令重开，运行最后一行，应读回 `Lv. 58/60`。

```powershell
$heroUrl = 'http://127.0.0.1:8765/heroes/c2007'
Invoke-RestMethod $heroUrl | Select-Object name, level, level_display
foreach ($level in 59, 58) {
    Invoke-RestMethod -Method Put -Uri "$heroUrl/level" -ContentType 'application/json' -Body (@{level=$level} | ConvertTo-Json) | Out-Null
    Invoke-RestMethod $heroUrl | Select-Object name, level, level_display
}
Invoke-RestMethod $heroUrl | Select-Object name, level, level_display
```

省略 `--profile` 会使用原有三名英雄的样本和发布目录下的 `saves/hero-account.sqlite`。其中维德瑞的历史读数为 41 级，小号苍穹伊莉娜芙在截图中为 50/50，[历史 SQLite 示例](examples/hero-account.sqlite)中为 49/50。两个模式均可用 `--save` 指定各自的存档路径。

### 按持有实例读取和改级

`GET /account/units` 返回本地账号中每一名持有英雄的 `id`、角色代码 `code`、当前星级 `g`、累计经验 `exp`、存档等级 `level` 和上限 `level_cap`。对于已知上限的普通英雄，测试服务从上限推算当前星级，用指定安装的经验表计算刚好达到该级的经验。旧样本上限未知时，`g` 和 `exp` 返回 `null`。这些字段用于本地兼容性实验。

以下命令先列出实例，再按你选择的编号读取详情并调整本地存档。每个存档独立分配编号，重启后保留。若同一角色代码有多份，旧的按代码读写接口返回 HTTP 409，调用方可从名单中选定具体实例。

```powershell
$units = 'http://127.0.0.1:8765/account/units'
(Invoke-RestMethod $units).units | Format-Table id, code, level, level_cap, g, exp
$instance = Read-Host '输入上表中要测试的维德瑞实例编号'
Invoke-RestMethod "$units/$instance"
Invoke-RestMethod -Method Put -Uri "$units/$instance/level" -ContentType 'application/json' -Body '{"level":59}'
```

首次用新服务打开旧版 SQLite 时，服务在一个事务中迁移持有表，沿用原行号作为实例编号，并复制原有的等级、上限及技能强化。当前开发验收以 STOVE 构建 23 和临时存档为准。[逐次读数](docs/research/evidence/20261206-stove-main-hero-load/local-unit-instances.json)

以下命令使用临时存档，通过 HTTP 复核旧档迁移、两份同名英雄的独立改级和洁若米亚对照。脚本在停服后用 SQLite 备份接口复制存档，分别从原档和副本启动服务，再按原编号核对三名英雄。

```powershell
python -B -X utf8 tools/check_local_unit_instances.py F:/Software/STOVE/Games/EpicSeven/gameres --server local/server-win-x64/E7.Server.exe
```

2026-12-06 使用 STOVE 构建 23 生成静态数据，上述 C# 回归均通过。新档与旧版样本的英雄详情、技能强化、未知上限、实例名单和改级结果也与 Python 对照原型一致。另将自包含发布目录复制到本机临时目录，从发布目录以外启动，使用默认数据路径新建存档并改级，重启后读回 59/60。STOVE 原版客户端在全新断网环境中的验收仍待完成。

### 怎样验证游戏已经接入

正式 C# 服务支持为每次成功写出的英雄名单记录请求编号。在发布目录执行下列命令后，`GET /account/units` 的响应头 `X-Request-Id` 与标准错误中 `roster_response` 事件的 `request_id` 相同。每条记录包含处理请求和写出响应的时间（UTC）、对端端口、状态码以及这次实际返回的名单。默认关闭。进程仍需从连接记录核对，原版是否采用了名单则以详情页读数验收。

```powershell
.\E7.Server.exe --profile main --trace-roster true 2> roster-trace.log
```

上述实例回归脚本已用 STOVE 构建 23 资源核验。测试客户端通过同一连接先后读取 59 级和 58 级执行官维德瑞，两次逐项比较收到的名单、请求编号、来源端口与服务端记录，洁若米亚均为 60 级。

以下历史观测使用 [Python 研究原型](tools/serve_local_heroes.py) 的 `--trace-peer`。它在 Windows 环回连接建立时输出 `tcp_accept`、对端端口与 PID。在写出测试接口响应后输出 `http_response`、状态码、英雄 ID 和等级。短连接或套接字查询失败时 PID 可能为 `null`。响应日志只能证明服务端写出了数据。

本机隔离实验使用单独的 Mihomo 实例、显式 HTTP 代理和测试域名 `e7-route.test`，保持目的端口 8765。测试客户端通过代理取得苍穹伊莉娜芙的 49 级详情，另一未匹配的测试域名得到 502。服务端看到的 PID 与该代理进程一致。该实验没有启用 TUN、启动游戏或修改当前 VPN 配置。

进一步对照了 Windows 进程名和目标域名能否同时生效。两个测试域名在隔离实例中均解析到本机。规则只放行 `python.exe` 请求 `e7-route.test`，其余组合在测试代理中显式拒绝。该组合取得 HTTP 200 和 49 级英雄详情。同一进程请求对照域名、`curl.exe` 请求任一测试域名，均得到 502。此结果验证了显式代理下的进程与域名分流，游戏经 TUN 的路径仍待实测。

23:09 另做了一次真实进程测试。保留 STOVE 和原有 TUN，在原发行加载器的进程环境中指定一次性本地代理。Windows 套接字表确认游戏 PID 12368 与该环回代理端口建立过连接。SDK 随后记录 `IPC Connect Failed` 并要求从启动器运行，游戏退出。目标 `live-a-star-epic` 的定向规则和本地探测监听器均未命中，本轮没有英雄业务请求。[单次路由实验](tools/test_stove_proxy_route.py)

23:13 从带临时代理环境的 STOVE 正常点击开始游戏，用户确认进入大厅。游戏 PID 17940 的 SDK 完成初始化并提交 `world_asia`。55 秒内采到了该进程经现用 TUN 连接 `live-a-star-epic`，没有采到它连接临时代理入口；目标代理规则和探测监听器均未命中。大厅另一次快照将 `live-a-gate-epic` 的远端端口定位为 TCP 5443、`epic7-sc` 定位为 TCP 80。端口只描述传输目的地。这个样本表明，给 STOVE 设置代理环境变量没有将本次目标连接送到本机探测监听器。后续优先验证现用 TUN 能否按进程和目标临时分流。

使用 `--control` 可单独复核探测监听器。进行正常启动对照时，先从托盘退出 STOVE，再运行 `python -B -X utf8 tools/test_stove_proxy_route.py --via-stove`。从新开的 STOVE 点击开始游戏。工具最多等待启动五分钟，看到游戏后观测 55 秒。目标规则命中且监听器接到连接后即结束，监听器不读取游戏数据。临时代理随测试结束关闭；退出这次启动的 STOVE 后从原快捷方式打开，即恢复日常启动环境。

实机验收有两步。先把游戏进程发起的一条连接与本地监听记录对应起来。若经代理转发，还要核对代理入口的游戏进程、原目标与该次转发记录。再把本地样本中的维德瑞分别设为 59 和 58 级，两次刷新同一原版英雄详情页，逐次核对请求、响应和显示值。客户端使用的端口、传输方式与消息格式仍需匹配，单独改变域名解析不会把游戏流量转换为本项目的 HTTP/JSON 接口。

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
