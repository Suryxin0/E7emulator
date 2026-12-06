# Steam 旧备份与当前 STOVE 连接对照

2026-11-30 核验。旧备份位于本机 `F:/Codex/old E7Emulator`。其样本来自 11 月 15 日的 Steam 客户端 1.0.1033.0。当前实机使用 STOVE 客户端 1.0.1031.0。

## 原始数据复核

旧备份包含 8 份原始 pcapng，其 SHA-256 均与旧项目的 `docs/research/capture_index.json` 一致。旧校验器列出的 6 条方向字节数样本全部与该索引相符。

对原包独立检查 TCP 3333。49 条有握手或数据记录的连接中，48 条满足完整开头的条件，即先见客户端 SYN 和服务端 SYN/ACK，再见双方相对序号为 1 的首个数据段。48 条都是客户端先发应用数据。双方首段均未匹配所检查的 HTTP 请求方法、HTTP 响应或 TLS ClientHello/ServerHello 前缀。余下一条排除在判断之外。此检查不能确定编码、压缩、加密方式或请求字段，也不能代替 STOVE 的实机协议验证。

复核命令从当前项目根目录运行。汇总器输出计数与格式标签。Lua 分类器已用合成 HTTP 请求、响应、TLS Hello 前缀和未知字节样本核验。

```powershell
$captures = (Get-ChildItem 'F:/Codex/old E7Emulator/docs/research/captures/*.pcapng' | Sort-Object Name).FullName
python -I -B tools/summarize_tcp_openings.py --tshark F:/Software/Wireshark/tshark.exe @captures
```

## 对当前项目的影响

- **大厅数据的候选来源。** Steam 的进大厅样本有一条 470 字节出、194,551 字节入的连接。操作后返回主界面有一条 638 字节出、183,720 字节入的连接。当前 STOVE 已确认从游戏进程到本地监听器的 TCP 3333 路径，且两次返回大厅均观察到同一主机的大量入站流量。两边按连接和按时间窗口统计的口径不同。下一步应优先核对大厅加载时持有角色数据的来源，以及原界面读取等级的环节。
- **另一条连接可能属于资源检查。** 旧包中 `epic7-sc.game.playstove.com/manifest/manifest.json` 有 14 个配对 HTTP 200 响应，出站 TCP 数据段均为 151 字节，入站段为 960 或 980 字节。当前 STOVE 在同一主机出现 151/958 字节组合。长度接近支持优先考虑清单请求；当前请求路径仍未核实。
- **可复用的静态分析。** 当前安装的 `BaseSDK.dll` SHA-256 与旧报告完全一致，均为 `ac6eaec12db1dd48f82b114cbf6671d130bd455a58b78e52928819f8ba32a2a6`。可以复用这一个模块的分析。旧报告将其 socket 表定位为通用传输设施，尚无证据说明该模块负责 TCP 3333 的游戏消息编码。两个版本的主程序不同。
- **业务样本。** Steam 两次企鹅升级均有 2,422 字节出、36 字节入，旧分析记录了会话间内容变化。该结果可指导筛选历史连接；STOVE 的英雄等级字段、完整响应和消息边界均待确认。

## STOVE 英雄列表的加载时机

按北京时间重算 21:46:42–21:46:55 和 21:47:26–21:47:44 两个打开列表并切换英雄的窗口（右端不含）。第一轮只采到归属 live-a-star 的出 374、入 662 字节，这两帧仅有单侧套接字归属。第二轮只采到资源主机和周期性 gate 通信。两窗分别有 36 和 49 次套接字覆盖快照，均未发现过滤范围外的已建立连接，短连接仍可能漏采。同一采样中两次返回大厅的 live-a-star 入站总量分别为 163,464 和 163,450 字节。已知打开列表与切换动作靠得很近，以上时间窗无法分开归因。

构建 23 的 `wnd/unit_detail.csb` 带有 `t_lv`、`lv_slash`、`txt_exp` 和等级上限图像等展示资源。角色静态表中 `c2113`、`c2007`、`c2109` 的 `grade`、`exp_table`、`exp` 均分别为 5、1000000、4800，而该账号截图中的等级分别为 50、41、39。布局和静态成长参数不能定位账号实例值的加载时刻。

对照方法为在大厅已加载、游戏没有活动 TCP 3333 连接时，通过 [Test-HeroListWithout3333.ps1](../../tools/Test-HeroListWithout3333.ps1) 限时 40 秒阻止该程序向远端 TCP 3333 新建连接。记录是否为本次启动后首次打开英雄列表，及列表和详情能否展示不同英雄的实际等级。成功显示支持此次操作可以在无新 TCP 3333 连接时完成。其他端口、先前存入的本地数据及大厅加载时收到的内容仍须区分。出现全局网络错误时无法据此证明等级来自该端口。

23:50:13 Windows 防火墙事件 2097 记录该出站阻断规则已启用，应用路径指向当前 STOVE 安装的 EpicSeven.exe，协议为 TCP，远端端口为 3333。23:50:53 事件 2006 记录删除同名规则。用户在本轮操作中读到默认英雄 50 级、执行官维德瑞 41 级，并说明先前脚本报错后已经打开过列表。当时脚本在添加规则前退出。按再次打开样本计入，点击时刻来自用户操作顺序，未单独记录。本次结果支持已打开过的列表在限制新建 TCP 3333 连接期间仍能展示等级。首次打开所需的数据及其首次加载来源仍待核验。

按重启后首次打开列表的测试安排，Windows 记录新游戏进程 11796 于 23:55:08 启动；防火墙事件 2097 于 23:55:38 启用同一路径的 TCP 3333 出站阻断，事件 2006 于 23:56:19 删除规则。用户截图中 PowerShell 已显示 Ready，游戏前景弹窗为「网络连接异常，请重新连接。」。弹窗后方的默认英雄苍穹伊莉娜芙详情显示 Lv. Max/50，右侧执行官维德瑞列表行显示 41。未观察到在阻断期间成功切换到维德瑞详情。由截图可确认该轮能够绘制等级且出现网络错误，无法定位失败请求、弹窗相对点击的精确时刻或等级的原始来源。

## 网络弹窗与恢复后的正常收发

构建 23 的简体中文表将「网络连接异常，请重新连接。」映射到 `game_connect_try`。「点击重试」同时对应 `pre_retry` 和 `tab_to_retry`。提示文字本身不含业务名称。现场三个防火墙配置均关闭了丢弃流量日志，当前普通权限无法读取 Windows Security 日志，未核实阻断窗口中的具体失败连接。

旧 Steam 原包中有三条 373 字节出、662 字节入的完整 TCP 3333 交互，分别为 11150321 的流 122、11150331 的流 51 和 11150339 的流 61。每次之前还有另一条返回 85 字节的流；前一响应至下一请求约隔 92、34、35 毫秒。第三份样本中两者都落在用户标记的英雄界面窗口。现有 STOVE 记录中的 374/662 因两帧仅有单侧进程归属，且未保存 TCP 流号，只列为候选。两项交互的字段与用途均未知。

12 月 1 日零点，用户已完成重试并回到英雄页，随后返回大厅、停约 5 秒、再次打开列表。原网络路径保持可用。在 Meta 网卡上限时 150 秒观察当时映射到 live-a-star 的 198.18.0.76:3333，未保存应用正文。46 个包同属一条 TCP 连接，有 SYN 与 SYN/ACK。00:00:44.220 客户端首先发送 4,266 字节，服务端自 00:00:45.884 起返回共 163,494 字节。首个数据段的前缀在双方都未匹配所检查的 HTTP 或 TLS Hello 格式。该长度接近既有两次 STOVE 返回大厅的结果。本轮无第二条到该地址端口的连接，没有 374/662 的小交换。用户报告操作顺序，未记录单独点击时间。本轮按目标地址与端口采样，未逐包关联进程。恢复时的重试请求在采样开始前，不能用这条大响应给先前弹窗定因。帧元数据位于 `local/stove-opening-20261130-235931/frames.tsv`。

## 2026 年 12 月 6 日 Steam 在线与离线启动对照

当前 Steam 客户端主程序为 1.0.1033.0，资源构建为 23。Steam 安装中 109 个 SSRC 分块的 SHA-256 均匹配历史 STOVE 基线，两个当前安装的资源清单哈希相同。使用现有角色读取器从两边读取 c2113、c2007、c2109，角色、简中标签、技能键和表结构统计输出一致。

| 条件 | 界面结果 | 北京时间与本机记录 |
|---|---|---|
| Steam 在线 | 用户确认正常进入游戏大厅，随后退出 | 13:02:58 Steam 跟踪到游戏主程序。SDK 日志头的 GameExe 为 EpicSeven_Steam，初始化参数 platform_name 为 Steam。13:03:04.515 进入 Base_InitializeEx，13:03:05.515 进入 Base_GetUser，13:03:11.715 进入 Base_SetGameProfile 并记录 world_jpn。13:05:46 Steam 结束进程跟踪。 |
| Steam 离线模式 | 用户报告持续停在标题画面。截图可见游戏标题和背景，无可见错误码或登录按钮 | 13:10:51 Steam 连接日志记为 Logged Off、Disconnected。游戏主程序的跟踪时间为 13:10:58 至 13:19:47。13:11:58 截图，13:13 观察时进程仍响应，资源补丁完成时间仍为上一轮的 13:04:34。13:19:42 退出前，临时 SDK 日志以 GameExe = EpicSeven_Steam 标出游戏，记录 Base_GetGds、Base_UnInitialize 和“BaseSDK is not initialized”。本轮找到的日志中没有 Base_InitializeEx、Base_GetUser 或区服资料提交记录。 |
| 恢复 Steam 在线模式 | 用户确认重启后正常进入大厅 | 13:19:58 Steam 恢复在线。13:20:24 跟踪到游戏主程序。SDK 再次记录 GameExe = EpicSeven_Steam、platform_name = Steam，13:20:29.118 进入 Base_InitializeEx，13:20:29.635 进入 Base_GetUser，13:20:29.985 进入 Base_SetGameProfile 并记录 world_jpn。13:20:31 游戏补丁诊断记为 complete，计划和实际下载均为 0 文件、0 字节。 |

两个在线样本在初始化前也短暂报告过同样的“未初始化”提示，约半秒后均记录 Base_InitializeEx，并继续读取用户、提交区服资料。离线样本退出前仍报告未初始化。三轮对照将调查范围缩小到标题画面至平台初始化之间，具体等待的操作仍未知。离线模式下曾有 5 条非环回的已建立 TCP 连接，仅凭数量无法确定目的和业务结果。[三轮 SDK 摘要](evidence/20261206-steam-startup/startup-sdk.json) · [离线标题画面截图](evidence/screenshots/steam-offline-title-20261206.png)

在线诊断从本机 STOVEPCSDK3/logs/STOVE_EPIC7 读取，离线退出诊断从 STOVEPCSDK3TEMP/logs/EpicSeven_Steam 读取。游戏名在日志中省略 .exe 后缀。按三个日志文件依次运行摘要工具即可复核调用时刻、区服和已知提示，输出时间为北京时间。[日志摘要工具](../../tools/inspect_stove_profile.py)

恢复在线后的大厅观测取得 25 次有效快照。13:27:48 至 13:28:06，游戏进程在 Meta 网卡上的已建立 IPv4 TCP 连接均可归属到 epic7-sc、epic7-qa-sc、live-j-gate-epic 三个主机。该采样始于进大厅后，无法回推首次加载数据的来源。Steam 样本提交的 world_jpn 与此前 STOVE 样本的 world_asia 不同，两个区服的具体目标主机应分别取证。主机采样工具新增 `--client steam` 选择项，原有 STOVE 调用方式保持可用。[大厅进程快照](evidence/20261206-steam-startup/lobby-hosts.jsonl) · [观测工具](../../tools/observe_game_hosts.py)

从本机 Steam 的 appinfo.vdf 核对了产品 5019180 的名称和 config/launch。该记录只有一个 Windows x64 启动项，执行发行加载器，参数仅为 EpicSeven_Steam.exe。Steam 的实际进程跟踪与此一致。该发行配置没有列出可供玩家选择的离线或本地服务启动项，其覆盖范围仅限这份配置。[发行启动配置摘录](evidence/20261206-steam-startup/steam-launch.json)

另用 Steam 的 gameres 启动项目现有英雄服务，传入全新的临时 SQLite。实测从 50 级开始，两次 HTTP 写入再读取分别得到 49、48；重启后 HTTP 和 SQLite 均读到 48，另两名英雄仍为 41、39。此次操作仅作用于项目测试接口，原版客户端显示双值仍待验证。[服务程序](../../tools/serve_local_heroes.py)

### 本轮技术决策

继续用 STOVE 的实机样本研究大厅加载到英雄详情显示之间的数据来源。该样本已有目标英雄的原版截图和连接时序，适合推进 49 → 48 的界面验收。保留 Steam 作为启动独立性的对照。要改变主线的有力证据，是某一版本出现可复现的独立启动路径，或能让原版界面消费第一项本地业务数据。研究工具与当前英雄服务继续使用 Python 3.14 和 SQLite；正式服务端选型待第一条原版业务交互足以比较版本适配和状态事务的实际成本时决定。

12 月 6 日用两版资源复测时，Python 原型的同名英雄独立改级、旧档迁移、重启和备份恢复均通过。随后发起人确认正式服务端采用 C# / .NET 10 和 SQLite，Python 原型留作测试对照。原版业务联调改用 STOVE 大号的执行官维德瑞（59/60、58/60）。[当前技术栈与依据](../../README.md#首版单人本地服务端技术栈)

### 离线启动目前能定位到哪一步

复核本机 Steam 安装目录的 `logs/console_log.txt`，按应用 5019180 和三次启动时刻核对 `LaunchApp changed task`。三轮分别在北京时间 13:02:54、13:10:56、13:20:22 记录了 `CreatingProcess`、`WaitingGameWindow`、`Completed`。两轮在线还列出统计和控制器配置同步任务，离线这一轮略过它们，随后仍进入 `Completed`。结合进程跟踪及用户看到的标题画面，Steam 已经在离线模式下启动了游戏。

离线主程序从 13:10:58 到 13:19:47 被跟踪了 8 分 49 秒。能定位到的首条游戏侧 SDK 诊断写在 13:19:42，接近退出。该日志没有给出前八分多钟标题画面究竟在等哪项操作。两次在线启动都记录了 `Base_InitializeEx`、`Base_GetUser` 和区服资料提交；离线启动留下的 SDK 日志均未记录这些调用。“BaseSDK is not initialized”在正常启动时也短暂出现，单凭该句无法区分等待 Steam 登录、等待其他网络服务或游戏自身初始化失败。[三轮 SDK 摘要](evidence/20261206-steam-startup/startup-sdk.json)

官方 Steam FAQ 说明了 Steam 登录、在 STOVE 侧转换已有账号及跨平台游玩。FAQ 和发行清单均未给出离线建号或自设账号服务的入口。当前实际阻塞分两步：先取得标题画面到 SDK 初始化这段的具体诊断或可验证的本地启动入口，再证明原版能消费本地账号响应。SDK 调用缺失、已知的 TCP 连接和旧版脚本都不足以单独证实根因。[官方 Steam FAQ](https://store.steampowered.com/news/app/5019180/view/1841579228670590) · [官方上线说明](https://store.steampowered.com/news/app/5019180/view/1847920302230453)

### 离线标题期间留下的文件

2026 年 12 月 6 日的 Steam 进程日志记录，离线轮的游戏主程序在 13:10:58 启动跟踪，13:19:47 结束，退出码为 0。该游戏安装的 `temp/inet` 目录有四个媒体缓存文件的创建或末次写入时间落在这次启动的头两秒。下面是本机文件系统记录的北京时间。格式取自现存文件头中的 URL 扩展名，并与正文起始标记交叉核验。

| 缓存文件 | 格式 | 本次离线轮内的时间 | 恢复在线后是否有写入 |
|---|---|---|---|
| `6fc0b1b504de872d0.c0` | WebP | 13:10:58.932 创建 | 有 |
| `19c24b6204b8d3b20.c0` | MP3 | 13:10:59.185 末次写入 | 未见晚于该时刻的写入 |
| `9cfac3237b1ebc2a0.c0` | MP3 | 13:10:59.369 创建 | 有 |
| `e1a38348a4db93870.c0` | PNG | 13:10:59.371 创建 | 有 |

四份现存文件的缓存头均标有 `epic-down.game.playstove.com`。其中三份在恢复在线后又被写入。文件时间可以证明标题期间本机有缓存活动，无法据此确认当时从外网成功下载媒体，或判断客户端在等哪项服务。Steam 的离线模式仅是此次实验的一个变量。无外网、无旧会话的首次启动仍须独立验收。

恢复在线那轮保留了游戏自己的 Sentry 运行记录。`EpicSeven_Steam.exe` 在北京时间 13:20:39.704 已记录场景为 `lobby` 的点击，晚于 13:20:29.985 的区服提交调用。该轮最终场景为 `lobby`，最近命令为 `lobby_update`。现存 Steam 运行目录均不对应此前 13:10 的离线轮，因而无法用该目录复原当时的场景。采样器现可选择 Steam，在原版下次启动时只读记录场景和最近命令标签的变化。保留相同 TUN 条件的复测可以把平台模式与游戏联网条件分开观察。[场景采样器](../../tools/observe_hero_startup.py) · [已建立连接的主机归属工具](../../tools/observe_game_hosts.py)

### 保持 TUN 可用时复测 Steam 离线启动

20:39 的在线启动由玩家提前退出，只作开头约 11 秒的连接对照。20:40:09 Steam 记录平台断开，20:40:16 跟踪到新游戏主进程，20:45:33 记录该进程以 0 退出。玩家报告这次一直停在标题，图 6 于 20:40:43 写入，画面有游戏标志和背景，没有可见登录控件或错误提示。这轮使用已有安装和会话历史，并保持 VPN TUN 可用。[两轮采样摘要](evidence/20261206-steam-startup/title-rerun.json)

离线轮开头 95 秒获得 127 次归属到游戏进程和 Meta 网卡的有效 TCP 快照。第一次是空集，第二次同时看到 `ak-live-version.game.playstove.com` 和 `epic-down.game.playstove.com` 的已建立连接，后续 125 次均看到后一个主机。开头的在线对照也出现这两个域名。126 次离线快照中还有无法归属主机名的连接。没有应用层响应记录，连接状态无法证明版本检查或媒体下载成功。到退出后，构建 23 的补丁完成记录仍停在 13:20:31。

同一离线进程的场景和最近命令在 95 秒观察窗内一直没有有效标签，退出后的最终快照也如此。原版保留的四条详细事件发生于 20:45:27.763 至 20:45:27.869，均为正常退出流程。该轮 SDK 记录从 20:45:27.844 开始，只观察到 `Base_GetGds`、`Base_UnInitialize` 和未初始化提示。相同提示也见于正常启动早期。当前可确认 Steam 离线时游戏能启动并建立网络连接，具体阻止 SDK 初始化和进入大厅的依赖仍未确认。本次没有本地账号请求的证据。

另查两版主程序的 PE 普通导入目录。Steam 主程序直接列有 Valve 的 `steam_api64.dll`、Smilegate 的 `APIModule.dll`（产品名 `PcClientModule`）及 `BaseSDK.dll`。STOVE 主程序同样列有 `BaseSDK.dll`，普通导入中没有前两项。Steam 的 `APIModule.dll` 与 `BaseSDK.dll` 的普通和延迟导入表均未列出对方或 `steam_api64.dll`。这些静态声明无法证明运行时调用顺序或故障归属。本轮时间窗内两个 STOVE PC 客户端模块数据目录均无新写入的诊断。

### 初始化之前还有两条可对照的 SDK 记录

此前摘要的调用名筛选漏掉了 Steam 使用的异步启动检查。重新核对五份原始 SDK 日志，正常进大厅的两轮均出现 `Base_GetVersion`（平台 SDK 版本查询）和 `Base_RestartAppIfNecessaryAsyncEx2`（平台启动检查）。从启动检查的进入标记至 `Base_InitializeEx` 分别为 511 和 504 毫秒，同一窗口还有 SDK 配置服务的成功记录。13:10、20:40 两轮离线日志均无上述版本查询或启动检查的记录，20:39 提前退出的在线轮也没有。在线提前退出的样本说明，仅凭调用缺失无法将原因唯一归为 Steam 离线。此处的 SDK 版本查询与游戏向 `ak-live-version` 建立网络连接是两个观测项。

这将调查位置缩小到标题启动后、正常启动首次记录平台版本查询和启动检查之前。具体是哪项前置操作未完成，仍需要游戏侧返回结果。摘要器已补收三个调用名，并用原有三轮 Steam 样本及当天六份 STOVE 启动日志复核。[五轮对照](evidence/20261206-steam-startup/title-rerun.json) · [SDK 日志摘要器](../../tools/inspect_stove_profile.py)

### 版本主机和平台配置的实测对照

2026 年 12 月 6 日，玩家保持同一 VPN TUN，从 Steam 库分别在线和离线启动。21:09 一轮正常进大厅，21:13 一轮停在标题。Meta 网卡只采两个指定主机的帧字段，另按游戏进程采样已建立连接。版本主机 `ak-live-version` 两轮均有 TLS ClientHello、ServerHello 和后续双向数据，12 个非空 TCP 数据段的方向逐项相同，仅服务端握手所在段相差 2 字节。计数基于观测到的段。TLS 加密之内的请求、响应及业务状态未知。[两轮数据与来源指纹](evidence/20261206-steam-startup/version-host-and-platform.json)

| 在线轮北京时间 | 观测 |
|---|---|
| 21:09:52.640 | 版本主机连接的最后一个带数据的 TCP 段 |
| 21:09:52.710 | Smilegate PC 模块记录 `APIModule_GetVersionCpp` 和 `APIModule_InitializeCpp` |
| 21:09:52.735 至 21:09:53.052 | PC 模块日志记录公开默认配置 URL，随后 `ServerConfigService` 记录成功 |
| 21:09:55.524 | BaseSDK 进入初始化 |
| 21:10:02.413 | 游戏首次记录场景 `lobby` 和命令 `lobby_update` |
| 21:10:03.441 至 21:10:03.634 | 向 `epic7-sc` 发 GET，同一流收到 HTTP 200、application/json。该轮抓取的 URI 路径字段为空 |

13:03、13:20、21:09 三次进入大厅的原版都在 `%LOCALAPPDATA%/STOVEPCCLIENTMODULE/logs/EpicSeven_Steam/` 留下独立的 PC 模块日志，包括上述版本查询、初始化和默认配置 URL。当天三次离线标题轮在该目录均无对应运行日志。21:13 离线轮的游戏专属临时 BaseSDK 日志只记录了 `Base_GetGds` 和退出清理。由此可以确定正常启动在 BaseSDK 之前已有另一层可观测的初始化步骤。仍缺少离线时这一阶段的游戏侧返回结果。

另从历史记录指明的 `epic7-sc` 公开清单路径获取 JSON，与当前 Steam 安装中 `tflite/banpick/manifest.json`、`tflite/battle/manifest.json` 逐字节一致。六项模型文件均匹配各自的清单大小和哈希前缀。当前这一路径应归为选禁和战斗模型资源。以上判断基于公开 URL 与安装文件的独立比对，本轮大厅后的 GET 仅确认到主机级。[清单指纹](evidence/20261206-steam-startup/version-host-and-platform.json)

**本地响应复核。** 三份成功日志共同记录的配置为 `static-resource.onstove.com` 上的 `ServerDefaultConfig_0.0.0.json`。公开响应共 949 字节，包含平台 URL、日志配置和 HTTP 客户端参数。本机已保留原始文件 `local/server-content/ServerDefaultConfig_0.0.0.json`。在准备好的 Windows x64 服务端上启用该文件即可按原 URL 的路径提供内容。复测时另起临时 SQLite，使用环回 HTTP GET 得到 200，响应 SHA-256 为 `90b3ef74adde2e59d3e2971a60194a7e7aacf7f8703499f252209b1a04b8b524`。未启用该文件时同路径返回 404，两组账号名单读取均成功。原版使用 HTTPS，本次两轮实机仍走原有网络，平台配置最终由原版从本机读取的验收待做。[本地服务代码](../../src/E7.Server/Program.cs) · [复测数据及公开文件来源](evidence/20261206-steam-startup/version-host-and-platform.json)

按项目 README 发布程序和样本后，可在项目根目录载入本机保存的配置。

```powershell
.\local\server-win-x64\E7.Server.exe --profile main --pc-module-config .\local\server-content\ServerDefaultConfig_0.0.0.json
```

### 两轮启动都向 Steam 请求了一次身份票据

12 月 6 日在同一 Steam 安装上保持 TUN 开启，用 Steam 官方按进程的 IPC 调用统计观察两轮原版启动。21:31 离线轮与 21:33 在线轮的游戏进程各调用一次 `GetAuthTicketForWebApi`，并各调用一次 `CancelAuthTicket`。两份统计均与 Steam 控制台退出统计时记录的汇总逐行核对。取消票据也出现在成功启动中，单凭它无法判断离线轮失败。官方接口通过稍后送达的回调报告结果，本轮汇总没有记录该回调是否送达或结果码。[本轮统计](evidence/20261206-steam-startup/steam-ipc-comparison.json) · [Steamworks 接口说明](https://partner.steamgames.com/doc/api/ISteamUser#GetAuthTicketForWebApi)

离线游戏进程从 21:31:04 到 21:31:53 被跟踪，该运行窗口无对应 PC 模块初始化日志。在线进程从 21:33:10 到 21:33:38 被跟踪，21:33:10.887 记录 PC 模块初始化，21:33:15.303 记录 BaseSDK 初始化，21:33:26.731 已有大厅点击。进程汇总按整轮计数。当前可以确认离线模式下游戏确实调用了 Steam 票据接口，尚不能证明标题画面等待此回调。

OpenMFF 的 AES 对应其应用层业务协议。当前 E7 版本主机的两轮归档仅保留 TLS 帧字段，TCP 3333 的业务编码仍未知。取得版本请求的业务结果可以判定版本检查是否返回错误；调查 Steam 票据请求的异步结果还需独立的客户端诊断。[前一轮版本主机实测](evidence/20261206-steam-startup/version-host-and-platform.json)
