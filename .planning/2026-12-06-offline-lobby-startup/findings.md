# Findings & Decisions

## Requirements
- 用户目标是关服后可以在本机首次启动并游玩原版客户端。
- 本任务的第一项交付验收为没有旧平台登录会话、断开外网后，从启动进入大厅，并由本地服务提供启动所需的账号数据。
- 用户负责实际游戏内操作。项目技术路径及工具侧调查由 Codex 判断和执行。
- 遇到平台 SDK、启动器或协议方面的实质阻塞时，需要及时报告具体证据和影响。

## Research Findings
- 2026-12-07 对项目目标的对齐：用户将最终目标明确为本机私服，保留兼容版原版客户端与资源，在没有 Steam/STOVE 旧会话并断开外网时创建本地账号、进入大厅、游玩和保存。当前阶段先验收冷离线启动与原版首条本地业务请求。实时联机不在离线验收内，异步竞技需本地 AI/幽灵对手。正式服务端采用 C#/.NET 10 和 SQLite，Python 仅作开发辅助。[需求基线](../../docs/项目需求基线.md)
- 2026-12-07 对 Steam 样本 SHA-256 `d7032ca58977613b13411e98529ad7da373fb144a5b7be0e9ec52f341d228a62` 的进一步静态核验：`FUN_14045efe0` 通过 `FUN_140458d70` 查询进程内配置映射。未命中时使用默认空字符串。`FUN_1401de030` 对 `stove.environment` 只接受 `sandbox` 或 `live`，并要求 `stove.game_id` 非空。调用者 `FUN_1401e15c0` 在谓词失败分支写入 `Client:stove_config_invalid`。异步回调 `FUN_1401dfde0` 的失败分支写入 `SteamTicket:issue_failed`，成功分支才进入 `FUN_1401dd9b0`。这些是不同的可观测分支，Steam 离线样本实际走哪条仍未验证，回调与 Steamworks 票据结果的直接关系也未确认。[启动分支审查](../../reports/project-status-decision-20261206.md) · [配置映射反编译](../../reports/config-map-lookup-20261207.log) · [回调反编译](../../reports/startup-callers.log)
- 当前 Steam EXE SHA-256 与报告固定样本一致。常见 PATH、`F:/Software`、`C:/Program Files` 和 `C:/Program Files (x86)` 未发现 x64dbg 或 WinDbg。运行时测试前需定位或准备一个用户可运行的调试器。
- 用户已准备 64 位 x64dbg，路径为 `F:/Software/x64dbg/release/x64/x64dbg.exe`，可用于下一轮在线/离线成对运行时对照。当前 Steam EXE 哈希仍匹配报告样本，因此 `+0x1e15c0`、`+0x1de030`、`+0x1dfde0`、`+0x1dd9b0` 四个 RVA 仍有效。
- 已准备 `tools/Attach-EpicSevenWithX64dbg.ps1` 和 `tools/x64dbg/steam_startup_breakpoints.x64dbg`。辅助脚本只轮询游戏进程、调用 x64dbg `-pid` 附加并加载四个软件断点，未写入注册表或修改客户端。
- 用户截图确认 x64dbg 已附加到 `EpicSeven_Steam.exe`，当前停在 `ntdll.dll` 的系统断点，进程仍有游戏窗口。该状态本身属于正常的初始暂停，尚不能证明四个目标断点已成功加载。
- 第二次运行的断点列表截图显示四个目标地址均已启用且命中数为 0。当前暂停原因是 `basesdk.dll` 的 TLS 回调，与目标启动断点不同；应继续运行至目标断点再采集分支数据。
- 新一轮图11显示 x64dbg 已在 Steam 游戏进程入口点暂停，底部原因标注 `入口断点`，游戏界面处于 `轻触画面开始` 标题页。该状态是启动时的自动断点，并非目标命中。
- 图13显示游戏弹窗 `Already Running : stove_epic7/live`。用户补充该弹窗每次都在启动一段时间后才出现，不是启动瞬间弹出。图14显示 x64dbg 暂停在 `kernelbase.dll` 的首次 C++ 异常 `0xE06D7363`。该异常不能单独证明进程崩溃，重复实例提示的具体检测时点仍未知。
- 在 Steam EXE 文件偏移 `0x1AAE298` 找到字符串 `Already Running : `，邻近内容包括 `app.id`、`app.writable_id` 和 `app.launch_time` 等应用配置字符串。这说明弹窗文本嵌入游戏客户端，但尚未通过代码交叉引用定位到确切检测逻辑。
- 弹窗出现时的进程快照曾同时存在 `EpicSeven_Steam.exe` PID 20004 与 PID 6380，后者的父进程是 x64dbg PID 18048。这说明截图时确有进程重叠，并使调试启动链造成实例冲突成为候选原因；由于提示延迟出现，该快照不能证明冲突从启动瞬间已存在，也不能单独证明自动附加流程是根因。自动附加脚本继续暂停使用。
- 查询 WELLBIA 官方 FAQ，`0xE0191014` 表示游戏执行文件或 XIGNCODE3 进程被检测为重复运行；若未重复运行仍出现，官方建议重启并复测。不要继续用当前流程反复启动。[WELLBIA 中文 FAQ](https://faq.wellbia.com/index_cn.html)
- 用普通记事本做无害控制测试，x64dbg `-pid <PID> -cf <script>` 命令行确实能附加现存进程，未创建第二个记事本进程。游戏重复实例可能与游戏启动链/反作弊交互有关，不能仅归因于命令行参数拼写。
- 2026-12-06 Steam 静态跟进，样本 SHA-256 `d7032ca58977613b13411e98529ad7da373fb144a5b7be0e9ec52f341d228a62`：`FUN_1401e15c0` 调用 `FUN_1401de030` 检查本地配置，并在异步路径注册 `FUN_1401dfde0` 作为完成回调。回调成功时将返回的一段 UTF-8 字符串写入上下文后调用 `FUN_1401dd9b0`，由该函数开始 PC 模块初始化。`FUN_1401de030` 读取 `stove.environment`、`stove.game_id`，仅接受 `sandbox` 或 `live` 环境字符串。该证据没有证明回调就是 `GetTicketForWebApi` 的直接结果，也没有证明它是离线停滞根因。[调用者](../../reports/pre-module-callers.log) · [函数反编译](../../reports/callback-functions.log) · [审查决策](../../reports/project-status-decision-20261206.md)
- 项目决策：继续到两个阶段门（可重复冷离线 PC 模块启动、原版首条请求抵达本地服务），之后再扩大玩法范围。现有 C# 服务仍是 loopback HTTP/JSON；不实现原版 TCP 3333/TLS 协议。本轮 `dotnet build src/E7.Server -c Release --nologo` 通过，0 warning、0 error。
- 2026-12-06 Steam 三轮对照显示，在线两轮均进入 `Base_InitializeEx`、`Base_GetUser` 和 `Base_SetGameProfile`，离线模式进程停留在标题约 8 分 49 秒，退出前日志仍显示 `BaseSDK is not initialized`，没有记录上述初始化和取用户调用。[启动对照报告](../../docs/research/Steam旧备份与STOVE连接对照.md#离线启动目前能定位到哪一步)
- 已有报告只能将 Steam 离线启动的范围缩小到标题画面至平台 SDK 初始化之间。SDK 日志未说明标题停留具体等待项，无法仅据 `BaseSDK is not initialized` 判断根因。
- 当前 Steam appinfo 记录只有经发行加载器启动 `EpicSeven_Steam.exe` 的 Windows 入口。该记录没有提供可直接选择的本地服务启动参数。[启动配置证据](../../docs/research/Steam旧备份与STOVE连接对照.md)
- STOVE 已验证的本地转发实验能使游戏进程连到本机 TCP 3333 监听器，但连接后客户端显示 `code:302`，尚未完成任何本地业务协议交换。
- 现有的本地英雄服务和构建 23 资源读取已经可独立运行。它们目前还没有证明原版客户端能在首次启动阶段消费本地账号响应。[项目 README](../../README.md)
- 用户指出此前使用的 `.active_plan` 选择了旧的 STOVE 区服与持有实例调查计划。已新建本任务专属计划 `2026-12-06-offline-lobby-startup` 并更新活动指针。
- 当前开发优先级有独立的提交证据 `fc7b52c`。项目需求基线提供最终验收，项目 README 开头提供最近确定的工作顺序。
- Steam 离线轮头两秒内，三份媒体缓存被创建，另一份 MP3 缓存留下末次写入时间。该现象只能定位到本机文件活动。恢复在线轮的原版诊断在 13:20:39.704 已有大厅点击。离线轮的场景快照目前缺失。[文件与场景时序](../../docs/research/Steam旧备份与STOVE连接对照.md#离线标题期间留下的文件)
- 20:40 的独立离线样本在 TUN 可用时仍停在标题。127 个有效进程连接快照至少识别出两个发行方域名。前 95 秒与退出后的最终快照均无有效场景或最近命令标签，SDK 只在退出阶段留下调用。正常启动和离线启动都可能出现未初始化提示。当前缺的是能区分候选原因的游戏侧操作结果。[复测摘要](../../docs/research/evidence/20261206-steam-startup/title-rerun.json)
- 调整 SDK 摘要器后，成功进大厅的两份 Steam 日志均出现 `Base_GetVersion` 与 `Base_RestartAppIfNecessaryAsyncEx2`，启动检查至初始化分别隔 511、504 毫秒。两轮离线和一轮提前退出的在线日志中均无这两个标记。调查范围可提前到这两项调用之前，根因仍待游戏侧诊断。
- 退出后读取 Windows 现存诊断，WinHTTP 和 WinINet Operational 均开启但事件数为 0，DNS Client Operational 未开启，离线窗口内系统 Schannel 无记录。这些来源无法补出此次版本请求的返回结果。

## Technical Decisions
| Decision | Rationale |
|----------|-----------|
| 先厘清平台 SDK 初始化是否是离线大厅的硬依赖，再决定是否做客户端适配 | 离线样本缺少 SDK 初始化，现有本地服务连接实验也停在业务响应前。 |
| 保留 Steam 离线与 STOVE 启动路径作为两个对照 | Steam 离线样本可复现标题停滞，STOVE 资料能分析启动器和 SDK IPC 依赖。 |
| 复测时保持平时能进大厅的 TUN 可用，仅切换 Steam 平台模式 | 先查标题至 SDK 初始化这段。完全断网和新本地账号留作独立验收。 |

## Issues Encountered
| Issue | Resolution |
|-------|------------|
| `.planning/.active_plan` 指向已完成的旧研究计划，且解析器未设 `PLAN_ID` 时因多份命名计划拒绝选择 | 按用户纠正新建并 pin 当前任务计划。 |

## Resources
- 本仓库现有 `Test-TunControl.ps1 -GameProbe` 固定匹配 STOVE 版 `EpicSeven.exe` 和另一业务主机，不能用它现有的命中日志证明 Steam 访问版本主机被阻断。下一轮需把命中证据对应到实际 Steam 游戏进程和本轮解析的版本主机。
- 复核外部审查。Steam 离线且 TUN 开启时，原版已经与版本主机交换 TLS 数据。离线是否发起过特定配置请求、收到什么版本结果，现有元数据均不能证明。两轮实机均沿用原有网络，本地配置服务的 949 字节响应由独立 HTTP 客户端验证。STOVE 另有退出启动器后 SDK 明报启动器 IPC 连接失败的记录。[版本主机对照](../../docs/research/evidence/20261206-steam-startup/version-host-and-platform.json) · [STOVE 启动器实验](../../docs/research/STOVE-PC-平台依赖与区服交接.md)
- Valve 文档将票据完成事件的 `m_eResult` 定义为操作结果。控制台 `log_callbacks` 的公开说明仅列出按 ID 范围记录事件，未说明是否输出该字段或进程。只有回调事件时仍须分清事件被记录、原版收到通知及原版如何处理三个环节。[控制台诊断](https://partner.steamgames.com/doc/sdk/api/debugging?l=english) · [票据回调](https://partner.steamgames.com/doc/api/ISteamUser#GetTicketForWebApiResponse_t)
- 21:31 离线、21:33 在线的游戏进程均向 Steam 请求一次 Web API 身份票据，均调用一次取消。在线轮成功初始化 PC 模块、BaseSDK 并到达大厅；离线轮没有相应初始化日志。两份汇总缺少异步结果码，无法归因。Valve 文档确认操作结果另由回调报告。[本轮证据](../../docs/research/evidence/20261206-steam-startup/steam-ipc-comparison.json) · [Steamworks 结果回调](https://partner.steamgames.com/doc/api/ISteamUser#GetTicketForWebApiResponse_t)
- 21:13 离线进程保留的 Sentry 最终快照在 extra 中只有界面返回栈，四条详细事件均发生在退出窗口。两版现有安装的两份设置库按有效索引检查，相关键名只见 `patch.pk.version`，没有版本请求的状态或错误字段。这些文件无法补出版本请求的明文。此次采样本身也没有保存 TLS 应用正文。
- Valve 的 `log_ipc` 可以按进程生成调用计数，停止统计后可查看汇总。统计可补充游戏是否调用 Steam、调用种类与次数的证据，无法据此判定每次调用的返回值、回调送达或标题等待的根因。此次实验开始前，本机 Steam logs 目录未见既有 `ipc_*` 文件。[Steamworks 官方诊断说明](https://partner.steamgames.com/doc/sdk/api/debugging?l=english)
- [12 月 6 日晚间双轮、三份 PC 模块日志及本地配置响应](../../docs/research/evidence/20261206-steam-startup/version-host-and-platform.json)。在线和离线均观察到版本主机的 TLS ClientHello、ServerHello 和后续双向数据。每轮有 12 个非空 TCP 数据段。除服务端握手所在段相差 2 字节外，长度和方向逐项吻合。加密内容、HTTP 状态和版本检查业务结果未知。
- 三次在线进大厅均有游戏专属的 `APIModule_GetVersionCpp` 和 `APIModule_InitializeCpp` 日志，三次离线标题样本均未在同目录找到对应运行日志。21:09 在线的初始化进入时刻为 21:09:52.710，此前版本主机最后一段 TCP 正文在 21:09:52.640，稍后 21:09:55.524 才进入 BaseSDK 初始化。时间顺序不能单独证明前置条件。
- 独立访问旧包中的 `epic7-sc` 清单 URL，公开 JSON 与 Steam 两份 TFLite 清单逐字节相同，按清单核对六项已安装选禁和战斗模型文件均通过。本轮在线首次记录大厅后才收到该主机 JSON 200，本轮 URI 的路径字段为空。该请求降低优先级。
- 三份成功日志都记录同一个公开 `ServerDefaultConfig_0.0.0.json` 配置 URL。C# 服务可以用保存的 949 字节提供同路径本机响应。测试走环回 HTTP，原版使用的公开 URL 为 HTTPS。尚无原版离线访问此配置或从本地服务读取账号的证据。[配置复测与限制](../../docs/research/Steam旧备份与STOVE连接对照.md#版本主机和平台配置的实测对照)
- OpenMFF 冷离线成功证据位于 `F:/Codex/openmff/work/progress.md:441-457`，缺少哈希路径 `server_info.txt` 导致三个 404、修复后从 `CheckAccount` 到英雄数据请求的本地链路，以及客户端显示状态均有记录；`work/task_plan.md:271` 记录对应故障和修复。当前仓库的 `findings.md` 仅概述功能，不是这次冷启动的原始依据。
- [Steam 离线启动对照](../../docs/research/Steam旧备份与STOVE连接对照.md)
- [项目当前优先事项和本地服务边界](../../README.md)

## OpenMFF 路线复核（2026-12-07）

- 源码核对 `F:/Codex/openmff/server/scripts/connect-mumu.ps1`：MuMu hosts 临时映射游戏主机到环回地址，ADB reverse 转发 TCP 18080/18443，Android iptables 按游戏 UID 将 80/443 转向这两个端口，并为本地 HTTPS 临时挂载 CA。
- 源码核对 `server/app/server.py`、`server/app/mff_protocol.py` 与 `server/scripts/start-server.ps1`：本地 HTTP/HTTPS 服务处理构建哈希路径的 `server_info.txt`、`/NM/PreLogin` 和 `/NM/FF`。MFF 消息使用自身 AES-CBC 与可选 Snappy 编解码，不能据此推断 E7 的密码学格式。
- `F:/Codex/openmff/work/progress.md:441-457` 记录首次 VPN-off 冷启动遇到三个 `server_info.txt` 404，修复后本地日志完整出现 CheckAccount、PreLogin、GetVersion、Login、IamAlive、Login2、SyncData、AttendanceInfo 和英雄数据请求，并记录客户端显示正确的本地账号状态。
- 可迁移的是“路由/传输/协议/业务状态分层”、本地提供启动配置与逐步通过启动登录链，以及以服务日志和客户端状态双重验证的办法。不可迁移的是 MFF 的主机、端口、HTTP 接口、AES/Snappy 算法参数、密钥、Android ADB/iptables 配置与账号数据。
- E7 是 Windows 原生客户端，首选 STOVE 的 TCP 3333 仍缺少完整有效负载。先以 TUN 下被动全流采样确定实际协议，再实现 C# 兼容入口。平台离线启动依赖与业务协议是两项独立阶段门。

## Fable 审查线索的本机核验（2026-12-07）

- 当前 STOVE 客户端为 `EpicSeven.exe` FileVersion `1.0.1031.0` / ProductVersion `epicseven@stove_epic7live-1.0.1031`，SHA-256 `09CA7B4B14863EB98D6E3C0F1650F27D89CC2401ED73E6C744ABE7D859CAC275`，与项目已固定的构建 23 启动基线一致。
- 直接读取 PE `.rdata` 确认截图里的字符串真实存在且聚集于文件偏移 `0x1A1D298`–`0x1A1DAF8`：`su.GatewayCryptoContext`、`:new(key_id:string, server_public_key_raw:string)`、`createClientHello(protocol_version:number, suite:string)`、`acceptServerHello(protocol_version:number, suite:string, key_id:string, server_nonce:string, server_proof:string)`、`activateAfterFinishQueued`、`sealFrame(plain_flags:number, plaintext_body:string)`、`openFrame(full_frame:string)`，以及 `x25519-hkdf-sha256-chacha20poly1305-v1`、`EPIC7-GATEWAY-HS-V1`、`EPIC7-GATEWAY-FRAME-V1`、C2S/S2C KEY/NONCE、SERVER-FINISH、CLIENT-FINISH 和错误标签。
- 字节级存在证明了客户端包含这套 GatewayCryptoContext Lua 接口和协议相关标签。它尚未单独证明 ClientHello/ServerHello 的线缆字段布局、序列化、KDF 输入编码、proof 验证算法、frame 长度/nonce/tag 位置或完整调用时序。
- 已有 Ghidra 工程确实加载 `/EpicSeven.exe`。定点查字符串地址时当前 Listing 将其保留为 undefined byte，脚本因此没有给出 xref；这说明已有工程缺少该段数据定义/引用分析，不能解读为这些字符串无人使用。下一步应搜 `.rdata` 中的注册表指针与 Lua binding 初始化，再反编译命中的函数。
- `gameres/manifest.ssra` 自报 SSRA v4、resource build 23、177 个分块和 100,363 个路径。安装目录确认包含 `base_b00_0.ssrc`–`base_b03_0.ssrc` 与 `story_scripts_b00_0.ssrc`–`story_scripts_b03_0.ssrc`，证明目标分块在本机可供后续解析；尚未提取并定位 Gateway Lua 调用脚本。
- 因此 Fable 对“此前过度聚焦平台 SDK、漏查游戏本体协议”的批评成立。它给出的协议摘要是准确的强线索，但服务端完整握手、数据包格式和离线启动补丁方案仍需分别用调用点、资源和实流验证。当前 C# 服务尚未实现该握手。
- 2026-12-07 19:25 左右启动的 `/EpicSeven.exe` 全量 Ghidra 自动分析被用户要求暂停，上一轮记录其退出码为 1。`local/ghidra-stove-profile/gateway-crypto-analysis.log` 结束于 19:31 的 `DemangledVariable` 地址错误，没有完整分析完成标记；同目录 `gateway-crypto-xrefs.log` 为 0 字节，更新时未发现对应 Ghidra 进程。分析日志还有无效 PNG、地址空间和反编译警告，当前数据库可能已部分写入，后续应复制工程后局部分析。
- 研究现暂停等待 Fable 对协议调用链、SSRC 脚本位置、公钥/key_id 来源和在线实流验证顺序的复核。交接文档 `docs/research/Fable复核交接-GatewayCrypto-2026-12-07.md` 汇总了项目目标、当前实现、证据边界、文件索引和审查问题。README 与路线评估文档已增加入口。

## GatewayCryptoContext 原生实现反汇编结论（2026-12-07，Fable 复核；2026-12-07 修订）

以下结论来自对 STOVE `EpicSeven.exe`（SHA-256 `09CA7B…AC275`，image base `0x140000000`）的直接 capstone 线性反汇编，不依赖未完成的 Ghidra 全量分析。反汇编脚本与原始输出未入库，结论以本节记录为准，后续可按给出的 VA 复核。**2026-12-07 修订：修正 acceptServerHello/createClientHello 核心 VA 和 HKDF 标签 VA，补充 AD 填充路径、转录字段顺序、createClientHello 输出格式、close() 核心 VA 及完整错误字符串表。**

### 函数地址表（包装 VA 已确认；核心 VA 见验证状态）

| Lua 方法 | 包装函数 VA | 核心实现 VA | 验证状态 |
|:---------|:-----------|:-----------|:--------|
| `acceptServerHello` | `0x14018bb40` | `0x1401900c0` | ✅ 包装+核心本会话反汇编确认 |
| `activateAfterFinishQueued` | `0x14018c360` | `0x140191a60` | ⚠️ 包装已确认；核心 VA 未在本会话独立反汇编 |
| `createClientHello` | `0x14018c950` | `0x140191b10` | ✅ 包装+核心本会话反汇编确认 |
| `openFrame` | `0x14018cdd0` | `0x140193a60` | ⚠️ 包装已确认；核心 VA 未在本会话独立反汇编 |
| `sealFrame` | `0x14018cfb0` | `0x140194350` | ⚠️ 包装已确认；核心 VA 未在本会话独立反汇编 |

其他关键内部函数（全部本会话 capstone 确认）：
- HKDF-SHA256 派生助手：`0x140192190`（四次调用；旧记录 `0x140192d90` 有误）
- ChaCha20-Poly1305 加解密分发器：`0x140193290`
- 帧组装/输出缓冲：`0x140192420`
- 握手转录累加器 append：`0x140193ee0`
- proof MAC 数据构造器：`0x140192600`（MAC 输入 = AD 32B ‖ 标签字节）
- 状态对象 teardown：`0x1401919d0`（释放 EVP_PKEY、三个 AEAD ctx、清零 key/nonce）
- 输出缓冲 reserve：`0x140193630`
- **`close()` 核心：`0x140191af0`**（state==4 guard + teardown 分发；已确认）

### HKDF 标签（字符串 VA 精确确认，PE 文件偏移 0x1A1D988 起）

**注意：旧记录 VA 以 0x141a1e5xx 为基础，均差 -0xC00，已全部更正。**

| 标签字符串 | 正确 VA | 派生产物写入 state 偏移 |
|:-----------|:--------|:----------------------|
| `EPIC7-GATEWAY-V1 C2S KEY` | `0x141a1d988` | `[state+0xf0]` (32B) |
| `EPIC7-GATEWAY-V1 S2C KEY` | `0x141a1d9a8` | `[state+0x110]` (32B) |
| `EPIC7-GATEWAY-V1 C2S NONCE` | `0x141a1d9c8` | `[state+0x130]` (4B) |
| `EPIC7-GATEWAY-V1 S2C NONCE` | `0x141a1d9e8` | `[state+0x134]` (4B) |
| `SERVER-FINISH` | `0x141a1da08` | proof 验证输入（S2C KEY 签名） |
| `CLIENT-FINISH` | `0x141a1da18` | proof 生成输入（C2S KEY 签名） |

HKDF 调用顺序（`0x140192190`，acceptServerHello 内顺序调用四次）：
1. C2S KEY (32B) → `[state+0xf0]`；2. S2C KEY (32B) → `[state+0x110]`；3. C2S NONCE (4B) → `[state+0x130]`；4. S2C NONCE (4B) → `[state+0x134]`
salt = `[state+0xd0]` AD（32B），IKM = ECDH 共享秘密；派生后共享秘密清零。

### 状态结构体内存布局（相对外层对象内 state 指针，即 `[outer+0x58]`）

| 偏移 | 内容 | 大小 | 来源 |
|:-----|:-----|:-----|:-----|
| `+0x00` | 状态字 (uint32)：0=未初始化, 1=ClientHello 已发, 2=ServerHello 已接受（密钥已派生）, 3=Active（activateAfterFinishQueued 后业务帧可用）, 4=Closed | 4B | 全生命周期 |
| `+0x08` | key_id 字符串（SSO 对象头） | 16B | createClientHello 入参 |
| `+0x18` | key_id 数据指针（SSO 长字段） | 8B | createClientHello |
| `+0x28` | suite 字符串（SSO，`0x140134f10` 存入） | 16B | createClientHello 写入 |
| `+0x48` | protocol_version (uint16) | 2B | createClientHello 写 1 |
| `+0x50` | EVP_PKEY 临时私钥句柄 | 8B | createClientHello keygen 后写入，teardown 释放 |
| `+0x58` | AEAD ctx #0（seal/open 主 ctx） | 8B | acceptServerHello |
| `+0x60` | AEAD ctx #1（server proof 验证） | 8B | acceptServerHello |
| `+0x68` | AEAD ctx #2（client proof 生成） | 8B | acceptServerHello |
| `+0x70` | 服务器 X25519 公钥（`acceptServerHello` 入参） | 32B | acceptServerHello 写入 |
| `+0x90` | 客户端临时 X25519 公钥 | 32B | createClientHello keygen 导出 |
| `+0xb0` | 客户端随机 nonce（32B） | 32B | createClientHello，`0x1408f47f0` 生成 |
| `+0xd0` | AEAD AD = SHA256(握手转录) | 32B | acceptServerHello 计算 |
| `+0xf0` | C2S KEY | 32B | HKDF 派生 |
| `+0x110` | S2C KEY | 32B | HKDF 派生 |
| `+0x130` | C2S NONCE 初始值 | 4B | HKDF 派生 |
| `+0x134` | S2C NONCE 初始值 | 4B | HKDF 派生 |
| `+0x138` | C2S 帧计数器（sealFrame 用，防重放） | 8B | 初始化为 0 |
| `+0x140` | S2C 帧计数器（openFrame 用，防重放） | 8B | 初始化为 0 |

### 加密帧线缆格式（core_sealFrame / core_openFrame 反汇编确认）

```
[0:4]   total_body_len (LE uint32) = payload_len + 26 (0x1a)
[4:6]   flags (BE uint16)；bit2=方向位（sealFrame 固定置 4，openFrame 合法值 4/5），bit0=用户标志
[6:14]  nonce 计数器 (BE uint64)，防重放，必须严格递增且 ≠ -1
[14:]   ChaCha20-Poly1305 密文 + 16B AEAD tag
```

- 最小帧 30B（0x1e），头 14B（0xe），AEAD 开销 26B（0x1a）。
- AD 固定取 `[state+0xd0]` 32 字节，不随帧变化。
- sealFrame 调用 `0x140193290`（ChaCha20-Poly1305）时：`rcx`=输出缓冲，`rdx`=AD 指针，`r8b`=1（加密方向），`[rsp+0x20]`=flags 字，`[rsp+0x28]`=nonce 计数器。

### ChaCha20 12 字节 nonce 构造（sealFrame 字节移位序列 `0x1401944a1`–`0x140194503` 确认）

- nonce[0:4] = HKDF 4 字节 nonce 种子（C2S 用 `[state+0x130]`，S2C 用 `[state+0x134]`），小端存放
- nonce[4:12] = 帧计数器（`[state+0x138]`），大端串行化

即线缆帧 [6:14] 的大端计数器与 AEAD nonce 的后 8 字节内容一致。C2S/S2C 各自独立计数，分别防重放。

### .NET 实现可行性（Q6）

HKDF-SHA256 与 ChaCha20-Poly1305 有 `System.Security.Cryptography` API；API 存在不代表当前 OS 后端支持。项目主机为 Windows 10 build 19045，实测 `ChaCha20Poly1305.IsSupported == false`。因此 .NET 10 的完整网关密码学依赖尚未解决。当前 PowerShell 使用 .NET 11，对 `ECDiffieHellman.Create(ECCurve.CreateFromFriendlyName("curve25519"))` 做过临时 key agreement，返回 32 字节且双方结果匹配；这不是目标 net10 应用的原始 32 字节公钥导入/导出互操作验证。Microsoft 的跨平台表将 Windows ChaCha20-Poly1305 支持下限列为 Windows 10 build 20142，X25519 专用托管 API列为 .NET 11 新增。需在项目目标框架和发行 Windows 上实测后，决定是否采用随包密码学实现或本机库。[Microsoft 跨平台密码学支持表](https://learn.microsoft.com/dotnet/standard/security/cross-platform-cryptography) · [.NET 11 X25519 API](https://learn.microsoft.com/dotnet/core/whats-new/dotnet-11/libraries#x25519-diffie-hellman-key-exchange)

### AD 填充与握手转录（acceptServerHello 内 `0x1401905a4`，已确认）

`[state+0xd0]` 的 32B AD = SHA256(握手转录)，经 `0x1408e9510`（hash ctx）+ `0x1408e65c0`（digest）计算。转录由累加器 `0x140193ee0` 依序拼装：

```
transcript = "EPIC7-GATEWAY-HS-V1"          (18B 域分离标签)
           ‖ 00 00 01                        (固定字节 00 00 + suite 数量 01)
           ‖ protocol_version               (2B BE)
           ‖ suite                          (字符串字节)
           ‖ key_id_len (2B BE) ‖ key_id
           ‖ client_pubkey                  (32B, [state+0x90])
           ‖ server_pubkey                  (32B, [state+0x70])
           ‖ client_nonce                   (32B, [state+0xb0])
           ‖ server_nonce
```

### createClientHello 完整流程（`0x140191b10`，已确认）

1. X25519 keygen：`EVP_PKEY_CTX_new_id(0x40a)`（VA `0x1408f3ee0` 附近 BoringSSL 导出序列）；私钥句柄 → `[state+0x50]`。
2. 原始公钥导出（`0x1408eb350` 变体）→ `[state+0x90]` (32B)。
3. `0x1408f47f0` 生成 32B 随机 nonce → `[state+0xb0]`。
4. protocol_version (uint16) → `[state+0x48]`；suite 字符串经 `0x140134f10` 存入 `[state+0x28]`。
5. 状态字 `[state+0x00]` → 1。
6. 返回 ClientHello 载荷 = client_pubkey(32B) ‖ client_nonce(32B)。

### proof MAC 数据构造（`0x140192600`，已确认）

- MAC 输入 = AD(32B，即 `[state+0xd0]`) ‖ 标签字符串字节。
- `SERVER-FINISH`：用 S2C KEY 做 AEAD 验证服务器 proof（acceptServerHello 内关闭 SERVER-FINISH 逻辑）。
- `CLIENT-FINISH`：用 C2S KEY 生成客户端 proof。

### 错误字符串 VA 表（区域 `0x141a1d930`–`0x141a1dbe8`，PE 偏移已核对）

| 错误/标签字符串 | VA |
|:----------------|:---|
| `EPIC7-GATEWAY-HS-V1` | `0x141a1d930` 附近（域分离标签，转录首段） |
| `EPIC7-GATEWAY-V1 C2S KEY` | `0x141a1d988` |
| `EPIC7-GATEWAY-V1 S2C KEY` | `0x141a1d9a8` |
| `EPIC7-GATEWAY-V1 C2S NONCE` | `0x141a1d9c8` |
| `EPIC7-GATEWAY-V1 S2C NONCE` | `0x141a1d9e8` |
| `SERVER-FINISH` | `0x141a1da08` |
| `CLIENT-FINISH` | `0x141a1da18` |
| 其余网关错误标签（`invalid_state`、`frame_too_short`、`replay_detected` 等） | `0x141a1d930`–`0x141a1dbe8` 区间内，按 PE 偏移逐条核对 |

**BoringSSL 导入函数 VA（本会话反汇编确认，供复用）：** `EVP_PKEY_free`=`0x1408ea070`；`EVP_PKEY_CTX_free`=`0x1408ef410`；随机数=`0x1408f47f0`；SHA256 ctx/digest=`0x1408e9510`/`0x1408e65c0`；strlen=`0x14109a460`；AEAD ctx free 两个变体=`0x1408e2690`/`0x1408e2e40`；清零=`0x140001f00`；X25519 keygen(`new_id(0x40a)`)=`0x1408f3ee0`；HKDF(`new_id(0x40c)`)；raw pubkey export=`0x1408eb350`。

**teardown（`0x1401919d0`，本会话反汇编确认）字段释放顺序：** `EVP_PKEY_free([+0x50])` → AEAD ctx `[+0x60]`、`[+0x68]`、`[+0x58]` 依次释放（`0x1408e2690`/`0x1408e2e40`）→ `[+0x70]` 服务器公钥、`[+0x90]` 客户端公钥、`[+0xb0]` 客户端 nonce、`[+0xd0]` AD 依次 32B 清零（`0x140001f00`）。该顺序反向印证结构体布局表。

### 仍未解决（S2 完成后的剩余缺口）

已解决（本节修订移出）：AD 填充（`0x1401905a4` SHA256(transcript)）、close() 核心 VA（`0x140191af0`）、createClientHello 完整输出、proof MAC 构造、HKDF 标签 VA、状态结构体完整布局。

仍开放：
- **Q2**：构建 23 SSRC / `bin64/game.bin` 内 Lua 调用顺序未恢复（高熵待解包）。
- **Q4**：server_public_key / key_id 来源与轮换，需 S3 实流提取。
- **Q5**：TCP 3333 完整双向实流未采到（Meta TUN + `tools/Capture-E7ServerTraffic.ps1`，需用户在线进一次大厅）。
- `activateAfterFinishQueued`（`0x140191a60`）、`openFrame`（`0x140193a60`）、`sealFrame`（`0x140194350`）核心 VA 待独立反汇编复核（当前仅有包装确认 + 帧格式间接印证）。
- ServerHello 线缆字段的外层封包（4B 长度前缀/类型字节）与转录累加器拼装顺序的最后核对，建议 S3 实流交叉验证。

## S3 TCP 3333 实流分析结论（2026-12-07）

**采集文件**：`local/protocol-captures/stove-tcp3333-20261207-213333.pcapng`，487,340 字节，223 帧，46 秒。
**完整性确认**：`frame.len == frame.cap_len` 对全部帧成立，无截断。
**流数量**：12 个 TCP 流，客户端 `198.18.0.1`，服务端 `198.18.0.41:3333`（Meta TUN 映射的 `epic7-sc.game.playstove.com`）。

### 客户端外层帧格式（已确认）

| 字节偏移 | 内容 |
|:---------|:-----|
| `[0:2]` | 常量魔数 `3b65`（12 个流首包均有） |
| `[2:4]` | BE uint16 XOR `0xd79e` = 该 TCP 段总长（三流精确验证：s0=717、s2=1373、s3=468） |
| `[4:]` | 服务类型前缀：流 0–1 为 `80cedc0acf`（5B），流 2–11 为 `87c9cf06df55`（6B） |

s11 首字节为 `3e03`，唯一异常（可能为重连或不同协议变体），不影响其余结论。

### 服务端外层帧格式（部分确认，仍有缺口）

12 个流的服务端首包首字节无全局常量魔数，大多数流首字节唯一。
唯一例外：**流 5 和流 8** 均以 `5b43` 开头（长度分别 107 B、678 B）。

对这两个流的前 64 字节做逐位 XOR（s5 ⊕ s8），**22 个位置为零（相同）**，包括：
- `[0:2]` = `5b43`（恒定 2 字节头）
- `[6:8]` = `a97b`（恒定）
- `[10:12]` = `af4e`（恒定）
- `[15:21]`、`[23:28]` = 共 13 字节恒定（连续常数块）

**关键推断**：两条流使用各自独立的客户端 X25519 临时密钥对，导出的 ECDH 共享密钥不同，对称密钥也不同。在不同密钥流下，密文字节相同的概率为 1/256^22 ≈ 0，可忽略。因此上述相同字节段**必定是明文字段**，服务端握手响应（ServerHello）以明文结构化头部开始，`[0:2]` 为帧类型/魔数，其余常数位置为固定协议字段。可变位置（`[2:6]`、`[8:10]`、`[12:14]`、`[22]`）对应长度、序号或随会话变化的字段。

**流 0（服务端 294 B）和流 1（服务端 131 B）**属于 `80ce` 服务类型，首字节分别为 `82 9f` 和 `c5 4c`，互不相同，尚无足够样本交叉验证。
131 B 与 ServerHello 理论大小（套件 37 B + key_id + nonce 32 B + proof 32 B + 头 ≈ 115–135 B）吻合。

### 关键发现：server_public_key 不在 TCP 3333 包内

Lua 构造器签名 `GatewayCryptoContext:new(key_id:string, server_public_key_raw:string)` 表明
**客户端在建立 TCP 3333 连接之前已持有服务器公钥**。公钥通过其他渠道获取，TCP 3333 包内不含该值，无法直接从本次抓包提取。

已知线索：
- 在线大厅运行时，客户端在进入大厅后约 1.4 秒内对 `epic7-sc.game.playstove.com`（同 TCP 3333 主机）发出一次 HTTP GET，获得 392 B JSON 响应（`content_type: application/json`，本地 TUN 实验观测）。该响应疑似含 `gateway_key_id` 和 `server_public_key`，但 URL 路径未记录，内容未保存。
- 或公钥硬编码于构建 23 的 SSRC / `bin64/game.bin` Lua 脚本中，在资源解包后可直接读出。

### 抓包脚本评估

`tools/Capture-E7ServerTraffic.ps1` 逻辑正确，无 bug。接口通过 GUID 匹配 Meta TUN，BPF 过滤 `tcp port 3333`，快照长度 262144 B（实测最大帧 9000 B 以内，充裕），`duration` 参数可用。本次采集时长 46 s（默认 240 s）原因为用户 Ctrl-C 或 TUN 提前断开，不影响采集质量。

### Q4 获取建议（优先级排序）

| 方案 | 操作复杂度 | 是否需要用户实机 | 结果可信度 |
|:-----|:----------|:----------------|:-----------|
| **B. SSRC/game.bin 资源解包**，在 Lua 脚本中直接读 `:new()` 参数 | 低（工具已有） | 否 | 高（源码直读） |
| **A. x64dbg hook `0x1401900c0`**（acceptServerHello 核心），运行后读 `state+0x08`（key_id）和 `state+0x70`（server_pubkey） | 中（单次 hook） | 是（进一次在线大厅） | 高（运行时内存直读） |
| **C. HTTP 探测** `epic7-sc.game.playstove.com` 配置端点 | 低 | 否 | 中（需找到正确路径） |

**立即可执行**：方案 B（SSRC 解包），方案 C（HTTP 探测）。方案 A 需用户实机配合，作为 B/C 失败时的保底。

## S3 新采集分析结论（2026-12-07，第二轮；旧采集对照）

**采集文件**：`local/protocol-captures/stove-gameserver-20261207-225231.pcapng`，1.68 MB。
**TCP 3333 流**：6 条（stream 66/75/76/86/95/98），客户端 `198.18.0.1`，服务端 `198.18.0.127:3333`（本次 TUN 映射地址，每次会话可能变化）。
**对照文件**：`local/protocol-captures/stove-tcp3333-20261207-213333.pcapng`（第一次采集，12 条流）。

### 新采集外层帧格式（本会话分析）

| 偏移 | 内容 |
|:-----|:-----|
| `[0:2]` | 常量魔数 `a5b4`（全部 6 条流一致；旧采集为 `3b65`，魔数随会话变化） |
| `[2:4]` | BE uint16（长度编码，具体 XOR 键待确认） |
| `[4]` | 分组字节：Group A `0x63`，Group B `0x64`（旧采集同位 `0x80`/`0x87`，说明此字节是会话级编码，不是固定服务 ID） |
| `[5:12]` | **7B 会话级常量 `ef89f2b2625a9a`（全 6 流相同）**；旧采集同位各流不同，新旧之间也不同，确认为逐会话值（会话标识或服务端 nonce 前缀）。 |

### server_pubkey 提取结果（Q4 更新）

**新采集已成功从 ClientHello 中提取两个明文 server_pubkey**：

| 分组 | 流 | ClientHello 大小 | server_pubkey 偏移 | server_pubkey（32 字节，hex） |
|:-----|:---|:----------------|:------------------|:------------------------------|
| **Group A** | s66, s95, s98 | 717B / 6000B / 419B | `[27:59]`（三流完全一致） | `4740fc10eead2a4d756e417f8ee287d0d87c23b05cb3c130f7c37a5b64b431f0` |
| **Group B** | s75, s76 | 771B / 1373B | `[18:50]`（两流完全一致） | `bda54c0709d0f7f9d40204f100bf78241b72370226d1b4ddd5d07723ec05b200` |
| **Group B（s86）** | s86 | 468B | `[19:21]` 附近分歧 | 待精确定位（可能是第三把公钥或 s86 专用头） |

**读取原理**：Lua 层 `createClientHello` 在新建连接时将上次会话缓存的 `server_public_key_raw`（`state+0x70` 32B）明文拼入 ClientHello 载荷；首次建立时公钥由 ServerHello 加密传递，之后复用。因此新采集的 ClientHello 中 `[27:59]`/`[18:50]` 为可信服务端公钥。

**key_id 仍未提取**：`state+0x08` 对应的 key_id 字符串未在 ClientHello 中明文找到，仍需 SSRC 解包（方案 B）或运行时 hook（方案 A）。

### 旧采集对照分析（第一次会话，2026-12-07 分析）

| 检查项 | 结果 |
|:-------|:-----|
| 旧采集 `[27:59]` 各流是否一致 | ❌ 11 条 `3b65` 流各自不同；s6/s7 例外共享 64B（疑似重试用同一客户端密钥对） |
| GA/GB 是否出现在旧采集任意位置 | ❌ 全 11 条流完整搜索，均未命中 |
| 旧采集零游程共享区 | `[4:9]` 5B（0x80 组）、`[4:10]` 6B（0x87 组），无 ≥32B 共享块 |
| 旧采集与新会话 7B 常量是否一致 | ❌ 全部缺失，确认 7B 常量为逐会话值 |

**结论**：旧采集首包全文逐流混淆（每连接各异），GA/GB 不以明文形式存在。第一次会话 ClientHello 不含可提取的明文 server_pubkey，属于首次握手（服务端在加密 ServerHello 中下发公钥）。第二次会话（新采集）客户端已缓存公钥并在 ClientHello 明文回传，即为现在提取的 GA/GB。

### 本地文件搜索结论（全面否定）

| 搜索目标 | 结果 |
|:---------|:-----|
| `EpicSeven.exe`（82MB PE，完整） | GA、GB、7B 常量全部 ABSENT |
| `.ssrc` 游戏资源（109 个，原始二进制） | GA、GB ABSENT；`bin64_b01_0.ssrc` 有未知加密格式无法排除 |
| STOVE AppData 缓存（945 个文件） | GA、GB ABSENT |
| `buildInfo.json`（HTTP 200 明文） | 仅含 pcsdk 版本，无密钥 |
| `STOVE_EPIC7_54_v2.json`（304，本地缓存未找到） | 未传输实体，缓存文件在磁盘上未定位 |

**总结**：GA/GB 不储存于本机任何已知明文文件中。公钥在每次会话由服务端下发，客户端缓存在进程内存中，不落盘。

### Q4 当前状态（已部分解决）

- ✅ **server_public_key**：GA = `4740fc10…` (Group A)，GB = `bda54c07…` (Group B)，均已从新采集 ClientHello 提取，可直接用于 C# emulator 实现 acceptServerHello 路径。
- ❓ **key_id**：仍需方案 B（SSRC 解包）或方案 A（x64dbg `state+0x08`）提取。
- ❓ **s86 的第三把公钥候选**：分歧点在 `[19:21]`，需专项分析确认是否是第三个 key_id 对应的不同 server_pubkey。

## 项目阶段突破时间线（完整汇总，2026-12-08 交接整理）

本节按时间顺序汇总项目从启动到当前的所有突破性阶段变化，供交接模型快速建立全局图景。每条细节在上方对应章节展开。

### 阶段 B1：双发行版启动对照（2026-11-30 ~ 12-06）

- **突破**：确认 Steam 离线模式进程停留在标题画面约 8 分 49 秒后退出，日志仅有 `BaseSDK is not initialized`；在线轮完整走 `Base_InitializeEx` → `Base_GetUser` → `Base_SetGameProfile` 进入大厅。离线停滞范围收窄到标题画面至平台 SDK 初始化之间。
- **次要发现**：在线两轮日志均有 `Base_GetVersion` + `Base_RestartAppIfNecessaryAsyncEx2`（启动检查至初始化间隔 511/504 ms），离线轮无此二标记，调查起点可提前至这两项调用之前。
- **服务侧**：C# loopback HTTP/JSON 账号原型跑通，`ServerDefaultConfig_0.0.0.json`（949B）可本地 200 响应；STOVE 本地 TCP 转发实验使游戏连上本机 3333 监听器但客户端显示 `code:302`，未完成协议交换。
- **x64dbg 附加轮失败**：重复实例弹窗 `Already Running : stove_epic7/live`（WELLBIA 0xE0191014，XIGNCODE3 重复运行检测）中断断点采集，自动附加脚本停用。

### 阶段 B2：OpenMFF 架构对照（2026-12-07）

- **突破**：从 `F:/Codex/openmff` 提取冷离线成功范式：hosts 映射 + ADB reverse + 按 UID NAT + 本地 CA + 分层（路由/传输/协议/业务状态）+ 服务日志与客户端状态双验证。确认 MFF 的 AES/Snappy 参数、主机、Android 工具链**不可迁移**；可迁移的是分层方法与阶段门思路。
- **重排**：放弃 x64dbg 自动附加路线，改为优先采集 TCP 3333 实流。

### 阶段 B3：GatewayCryptoContext 静态发现（2026-12-07，Fable 复核触发）

- **突破**：字节级验证 STOVE `EpicSeven.exe` `.rdata`（PE 偏移 0x1A1D298–0x1A1DAF8）存在完整 Lua 绑定字符串簇：`su.GatewayCryptoContext:new(key_id, server_public_key_raw)`、`createClientHello`、`acceptServerHello`、`sealFrame`、`openFrame`、`activateAfterFinishQueued`，以及 suite `x25519-hkdf-sha256-chacha20poly1305-v1`、`EPIC7-GATEWAY-HS-V1`、C2S/S2C KEY/NONCE、SERVER/CLIENT-FINISH 标签。
- **定位修正**：Ghidra 全量分析（19:25 启动）失败（退出码 1，DemangledVariable 错误，xref 空），Listing 中目标字符串为 undefined byte。**不能**据此判定字符串无引用。

### 阶段 B4：S2 完整静态反汇编（2026-12-07，本项目最重静态成果）

- **突破**：绕过 Ghidra，用 capstone 线性反汇编完成整个网关加密层原生实现还原。关键成果（详见上方"GatewayCryptoContext 原生实现反汇编结论"节）：
  - 全部核心函数 VA（createClientHello `0x140191b10`、acceptServerHello `0x1401900c0`、close `0x140191af0`、HKDF 助手 `0x140192190`、ChaCha 分发器 `0x140193290` 等）
  - 状态结构体 0x00–0x140 完整布局（key_id、EVP_PKEY、三个 AEAD ctx、双方公钥/nonce、AD、四个 HKDF 派生物、双计数器）
  - HKDF-SHA256 派生顺序与标签、salt=AD、IKM=ECDH
  - 加密帧线缆格式（14B 头：LE32 长度 + BE16 flags + BE64 计数器 + 密文）
  - ChaCha20 12B nonce 构造（4B HKDF 种子 LE + 8B 计数器 BE）
  - AD = SHA256(转录)，转录拼装顺序完整还原
  - proof MAC 构造（AD ‖ 标签，SERVER/CLIENT-FINISH）
  - **密码学框架 API 初步核对**：HKDF/ChaCha API 可从 `System.Security.Cryptography` 调用；Windows 10 build 19045 的 ChaCha 后端实际不支持，且 net10 X25519 原始 key 互操作仍未验证（原时间线结论已更正）

### 阶段 B5：S3 第一次实流采集（2026-12-07 21:33）

- **突破**：`stove-tcp3333-20261207-213333.pcapng`（12 条流）确认客户端外层帧魔数 `3b65` + BE16 长度（XOR 0xd79e）+ 服务类型前缀（`80cedc0acf` 5B / `87c9cf06df55` 6B 两组）。
- **关键否定**：ServerHello 大部分密文态；流 5/8 两流 22 字节位相同（含 `5b43` 头、`a97b`、`af4e`、13B 连续常数块），证明 ServerHello 有明文结构化头部，但完整布局未还原。
- **关键发现**：**server_public_key 不在 TCP 3333 线缆内**（构造器签名证明连接前已持有），引出 Q4。

### 阶段 B6：S3 第二次实流采集 + GA/GB 提取（2026-12-07 22:52，Q4 重大进展）

- **突破**：`stove-gameserver-20261207-225231.pcapng`（6 条流）发现新会话 ClientHello 魔数 `a5b4`（魔数逐会话变化），7B 会话常量 `ef89f2b2625a9a`，分组字节 0x63/0x64。
- **核心成果**：从 ClientHello 明文提取两把 server_pubkey —— GA（`4740fc10…`，偏移 [27:59]，Group A）与 GB（`bda54c07…`，偏移 [18:50]，Group B）。原理：第二次会话客户端缓存了首次握手下发的公钥并明文回传。
- **对照否定**：第一次采集 11 条流 GA/GB 全文搜索零命中，确认首次握手公钥在加密 ServerHello 内下发。
- **磁盘搜索全灭**：EXE、109 个 .ssrc 原始字节、STOVE AppData 缓存 945 文件、`buildInfo.json` 均无 GA/GB/7B 常量。公钥只存在于进程内存。

### 阶段 B7：Q4 来源排查（2026-12-07 深夜 ~ 12-08，当前会话）

- **排除项**（全部为否定性成果，避免后续重复排查）：
  - `xnina_x64.xem`（1,818,624B）与 `xmag_x64.xem`（12,251,136B）：XIGNCODE3 反作弊组件，加密态，**非** Lua 脚本容器
  - `temp/inet/*.c0`：CDN 图片缓存（PNG/JPEG），非脚本
  - `base_b*_0.ssrc`：PNG 魔数 = 图片图集
  - `/manifest/manifest.json` HTTP 响应（stream 87/96，392/395B gzip）：解压后为 **TFLite AI 模型清单**，非网关密钥配置
  - `bin64_b01_0.ssrc`（magic `1b5307df080cdf35`）：唯一未排除的候选，疑为加密 Lua 字节码容器，格式未解析
- **新发现**：`su.xorMask(data, key)` Lua 绑定（`su.xorMask has wrong arguments` 错误串 @ 0x1a1d190）与 `yuna2d` 模块名（@ 0x1a1d654）——传输层可能存在 XOR 掩码层，可解释新旧采集明文/密文差异；`su.TCPStream` 为 TCP 连接类（`:new/:open/:send/:setDataCallback`）。
- **剩余阻塞**：key_id 未提取；HTTP 配置端点 URL 未记录（392B JSON 疑似含 `gateway_key_id`/`server_public_key`，进大厅后 ~1.4s 发往同主机）；s86 第三公钥候选未确认。

### 待办快照（交接时的精确状态）

| 优先级 | 任务 | 阻塞点 | 推荐路径 |
|:-------|:-----|:-------|:---------|
| P0 | key_id 提取 | 未知来源 | bin64_b01_0.ssrc 解包 / EXE .rdata URL 扫描 / x64dbg 运行时读 `[state+0x08]` |
| P0 | HTTP 网关配置端点定位 | URL 路径未记录 | EXE .rdata 扫 `gateway`/`/config`/`key_id` 字符串 |
| P1 | TCP 3333 stub 实现 | key_id | C# .NET 10（B4 成果直接支撑） |
| P1 | TUN 重定向到 stub | stub 未建 | 更新 Meta TUN 目标 |
| P2 | s86 第三公钥 | 偏移分歧 [19:21] | 专项分析 |
| P2 | ServerHello 完整布局 | 仅 22B 明文区 | stub 实现时在线对照 |
| P2 | `su.xorMask` 作用确认 | 未知 | 解包 Lua 或反汇编 su.TCPStream send 路径 |

## 2026-12-08 Fable 推进后的复核与当前状态

- Fable 复核后，S2 网关密码层静态分析有较大推进：记录了 `createClientHello`、`acceptServerHello`、`close`、HKDF 派生、转录/AD、finish proof 和加密帧布局。分析依据是 capstone 线性反汇编，原始反汇编脚本和输出尚未入库，且 `activateAfterFinishQueued`、`openFrame`、`sealFrame` 的核心函数仍需独立复核，Lua 资源层调用顺序也未还原。
- 两份本机 TCP 3333 采样已在 `local/protocol-captures/`，包含完整 Meta TUN 流量，相关 TCP 3333 流已从中筛出。新会话 ClientHello 中提取了 GA/GB 两个 32 字节 server public key 值，旧会话无该明文值，支持客户端在后续会话缓存并回传公钥的解释。抓包没有被提交，原始材料中有非本项目网络流量。
- Q4 尚未完成：`key_id` 未知，第一次 ServerHello 的完整线缆布局、配置 HTTP 端点及 s86 的第三公钥候选仍待确认。第二轮采集中看到 392 字节 gzip JSON 经解压为 TFLite 模型清单，不能作为网关配置证据。
- 当前 `src/E7.Server` 仍只有 loopback HTTP/JSON 账号与英雄原型，没有 TCP 3333 listener、握手或网关帧服务。S4 stub、TUN 重定向、S5 首条本地业务消息都未实现或验收。Steam/STOVE 冷离线大厅依然是独立未通过阶段门。
- 修正前文 .NET 10 密码学判断：本机 Windows 10 build 19045 的 `ChaCha20Poly1305.IsSupported` 实测为 false。当前 PowerShell 为 .NET 11.0.0，临时 curve25519 ECDH 只能证明此 PowerShell 运行环境中的双向共享秘密匹配，不能证明 net10 发布应用的原始公钥互操作。见本节 Q6 记录及 Microsoft 支持表。

## 2026-12-08 深夜会话：HTTP 配置端点排查（P0）

### 阶段 B8：EXE .rdata / pcap / BaseSDK 全面排查

- **EXE .rdata URL 扫描**（`tools/scan_rdata_urls.py`，三正则：gateway 关键词 / http(s) URL / playstove-onstove 主机名）：无任何网关配置 URL 命中。`onstove.com` @0x1a1ec70 为 SDK 内嵌浏览器事件回调 URL 白名单（`onStoveExternalUrl`/`onStoveViewUrl`/`gate8.com`），非网关配置。`http://devpatch:3001/devpatch/` @0x1a460 为 dev-only 补丁环境。
- **cap2 TShark 全量 TLS SNI 时间线**（50+ 流）：TCP3333 (stream 66, t=25.50s) 之前的 TLS 候选：`api.onstove.com`(34/38), `s-api.onstove.com`(36), `ak-live-version.game.playstove.com`(49, t=23.15s), `epic-down.game.playstove.com`(53, t=23.37s), `static-resource.onstove.com`(55, t=23.53s)。TCP3333 之后：`apis.playstove.com`(88, t=35.58s), `live-e-gate-epic.game.playstove.com`(93, port 5443, t=37.14s) — 后两者为业务流而非配置源。HTTP 明文请求亦无网关路径。
- **BaseSDK.dll 字符串扫描**（`local/basesdk_strings.txt`）：找到 `ServerConfigService::GetServerConfigSync` 与模板 `{}/application_no/STATIC/pcsdk/pcsdkConfig/ServerDefaultConfig_3.4.1.json`，以及 `/game/v2.2/meta/{}?&ts={}` 等 API 路径。无硬编码域名（全部来自运行时配置）。

### 阶段 B9：ServerDefaultConfig 内容获取与否定（关键节点）

- **URL 确认**（BaseSDK 日志 `C:\Users\Winter\AppData\Local\STOVEPCSDK3\logs\STOVE_EPIC7\BaseSDK_2026_12_07_639322519760960000.log`）：
  `https://static-resource.onstove.com/live/application_no/STATIC/pcsdk/pcsdkConfig/ServerDefaultConfig_3.4.1.json`（t=14:52:56.117，成功 200）
- **内容已拉取并解析**：仅含 PCSDK API base URL 表（api/auth/bill/s-api/sdk-page/member/pay/cs/accounts + sentry DSN + 81plug/smilegate 日志地址，vn 镜像组）、debug 日志配置、restApi 重试/超时参数、`WithdrawGame` 路径模板。**无任何** `gateway`/`key_id`/`server_public_key`/`3333` 字段。
- **BaseSDK 日志全量通读**（181 行）：`GetServerConfigSync` → `GetGameMetaService`（`/game/v2.2/meta/STOVE_EPIC7`，game_no=141）→ `translateLanguage` → IPC → `Base_Initialize` → `Base_SetGameProfile`（world_eu, character_no=164188636）→ bill-store products 查询。**全日志零网关字样**。
- **StoveLauncher 日志 "gateway" 命中**：均为 NetworkChangeDetector 的 IP/网关路由信息（198.18.0.2），与游戏网关无关。

### B8–B9 结论（P0 状态更新）

**网关 key_id / server_public_key 配置不经 PCSDK SDK 路径下发**。`ServerDefaultConfig` 仅是 PCSDK 自身的 API 路由表。TCP3333 建立时客户端已持有公钥（构造器签名 B5 结论），剩余候选：
1. `s-api.onstove.com`（stream 36）/ `api.onstove.com`（stream 34/38）TLS 响应体内（pcap 无法解密，需 MITM 才能确认）
2. `ak-live-version` / `epic-down` 内容链（版本 JSON 或 ssra 补丁配置内）
3. 硬编码于加密 Lua（`bin64_b01_0.ssrc`，需解包）
4. 运行时 x64dbg 在 `GatewayCryptoContext.new` 断点读参数（最直接，绕过来源问题）

**行动建议**：x64dbg 断点路线成本最低且不依赖来源定位 — 在 `GatewayCryptoContext:new` Lua 绑定入口下断点，直接读栈上 key_id 与 server_public_key 字符串参数；或断 `createClientHello`（VA `0x140191b10`）读 `[state+0x08]`（key_id）与 `[state+0x70]`（pubkey）。同时保留 MITM `s-api` 路线作为旁证。
