# Progress Log

## Continuation: 2026-12-07 cross-chat review and startup branch audit

### Actions Taken
- Read the complete visible history of the same-project chat “审查分析1”, including its project audit, Ghidra work, changed planning files, and final diagnostic protocol.
- Compared that chat’s conclusions with current network/Steam IPC evidence and the project requirements. The live version-host connection contradicts the claim that the offline game made no server contact. Its callback hypothesis remains unproven.
- Confirmed the Steam EXE hash still matches the analyzed sample.
- Reused the saved Ghidra project to inspect config lookup helpers. `FUN_14045efe0` asks the in-memory config map for a key and uses an empty default on a miss. `FUN_1401de030` accepts only `sandbox` or `live` for `stove.environment` and requires a nonempty `stove.game_id`.
- Mapped the distinct static error labels: config predicate failure writes `Client:stove_config_invalid`; callback failure writes `SteamTicket:issue_failed`; the later PC module parameter failure is labeled `Client:stove_init_param_failed`.
- Checked common application and software paths for x64dbg/WinDbg. No debugger executable was found there. No client or network state was changed.
- Checked the Steam `config.db` with SQLite and confirmed it is not a SQLite database by its `PLPcK` file signature. Did not modify it.

### Current Decision
- Treat the final objective as a local private server. Keep the first milestone bounded to cold offline startup and one original-client request accepted by the local service.
- Replace generic version-host blocking as the next test with the paired runtime comparison already described in the report, expanded to record the actual config keys and distinguish config, Steam readiness, ticket callback, and PC module branches.
- Static evidence now identifies what the test must distinguish. It does not prove which branch the offline run takes or that the callback is Steamworks’ ticket callback.

### Test Results
| Test | Result |
|---|---|
| Complete visible history of “审查分析1” | Read; its main findings are cross-checked against project artifacts |
| Steam sample hash | Matches `d7032ca5…d228a62` |
| Runtime config-map call path | Passed; missing keys use the empty default |
| SQLite opening of game `config.db` | Failed as expected for PLPcK data; signature identified and no writes performed |
| Debugger availability in common paths | No x64dbg or WinDbg found |
| Game/client or network modification | Not performed |

## Continuation: 2026-12-07 x64dbg availability

### Actions Taken
- Confirmed the user prepared `F:/Software/x64dbg/release/x64/x64dbg.exe`.
- Confirmed the Steam client remains the hash-pinned sample used by the static analysis: `d7032ca58977613b13411e98529ad7da373fb144a5b7be0e9ec52f341d228a62`.

### Current Decision
- Proceed with the paired x64dbg runtime comparison described in `reports/project-status-decision-20261206.md`.
- Use breakpoints only for observation. Do not patch bytes or alter Steam state in this round.
- Prepared `tools/Attach-EpicSevenWithX64dbg.ps1` plus the breakpoint command file to reduce attach timing loss. PowerShell syntax validation passed.

## Continuation: 2026-12-07 first x64dbg attach

### Actions Taken
- Reviewed the user's screenshot `F:/Codex/picture/7.PNG`.
- Confirmed x64dbg attached to `EpicSeven_Steam.exe` PID 18872 and is paused at the initial system breakpoint in `ntdll.dll`. The game window is visible behind the debugger.

### Current Decision
- Treat the attach as valid so far. The next user action is to confirm the four breakpoint rows, then press F9 once and report the first target address where execution stops.

## Continuation: 2026-12-07 second x64dbg run

### Actions Taken
- Reviewed screenshots `F:/Codex/picture/9.PNG` and `F:/Codex/picture/10.PNG`.
- The breakpoint list contains the four enabled `EpicSeven_Steam.exe` breakpoints. Their hit counts are still zero in screenshot 9.
- Screenshot 10 shows x64dbg paused at a `basesdk.dll` TLS callback, not at one of the four target breakpoints.

### Current Decision
- The second run has not failed. Continue with F9 through automatic TLS-callback pauses until x64dbg stops at one of the four `EpicSeven_Steam.exe` target breakpoints.
- Record the exact target RVA shown in the status bar and take a screenshot before stepping.
- User is unfamiliar with debugger/register terminology. From here, ask for one F9 action at a time and use full-window screenshots to read hit addresses and registers, rather than asking the user to interpret them.

## Continuation: 2026-12-07 duplicate-instance interruption

### Actions Taken
- Reviewed user screenshots 13 and 14. Screenshot 13 says `Already Running : stove_epic7/live`; screenshot 14 is paused at a first-chance `0xE06D7363` C++ exception in `kernelbase.dll`.
- User clarified the `Already Running` dialog appears only after a delay in each attempt, rather than immediately at launch.
- The earlier live process snapshot contained two `EpicSeven_Steam.exe` processes. PID 6380 listed x64dbg PID 18048 as its parent, while PID 20004 was a separate game process. No game or x64dbg process remains running in the latest check.
- Searched the Steam EXE and found `Already Running : ` at file offset `0x1AAE298`, adjacent to application settings strings. The exact code path and delay source are not yet identified.
- Looked up `0xE0191014` in WELLBIA's official FAQ. It denotes duplicate execution of the game executable or XIGNCODE3 process.
- Tested x64dbg `-pid` and `-cf` syntax using Notepad only. It attached to the existing PID and did not create a second Notepad process. This validates the generic command-line syntax but does not resolve the game's launch/anti-cheat behavior.

### Current Decision
- Treat the game debugging round as invalid because a duplicate-instance condition was reached before collecting the target breakpoint data. The delayed popup means the precise trigger time and causal path remain unknown.
- Stop using the current auto-attach script and do not ask the user to retry F9 through this state. First determine the Steam launcher/game PID chain and evaluate a single-instance, lower-impact observation method.
- The `0xE06D7363` first-chance exception may be handled C++ control flow. The explicit `Already Running` message is the actionable startup blocker. Do not describe it as an immediate launch-time conflict without a timestamped process trace.
- Corrected earlier causal wording: the observed duplicate PIDs establish overlap when sampled, while the user's timing shows the popup is delayed. The current evidence does not establish whether the game creates a second process early, detects one later, or reaches its instance check only after startup initialization.

## Continuation: 2026-12-06 project review and decision

### Actions Taken
- Re-read the active plan, findings, project requirements, current project review, README, C# server routes, startup evidence and Git state before choosing the next experiment.
- Reused the saved Steam Ghidra project (`local/ghidra-steam-analysis`) without re-running full analysis. Queried callers/decompilation for `FUN_1401dfde0`, `FUN_1401e15c0`, `FUN_1401de030`, `FUN_1401db870` and related functions. Outputs: `reports/pre-module-callers.log`, `reports/callback-origin.log`, `reports/callback-functions.log`.
- Confirmed from decompilation that `FUN_1401e15c0` checks config via `FUN_1401de030`, then registers `FUN_1401dfde0` as an asynchronous completion callback. The callback's success path writes converted UTF-8 text into context and calls `FUN_1401dd9b0`; the failure path records an error and terminates that operation.
- Mapped constants referenced by `FUN_1401de030` to read-only strings in the hash-pinned Steam EXE: `stove.environment`, `stove.game_id`, `sandbox`, `live`. This is static config validation evidence, not proof that missing config causes the offline stall.
- Rechecked server boundary: `Program.cs` listens only on `127.0.0.1` and maps HTTP/JSON account and hero routes plus optional module-config JSON. It does not currently implement the original client's TCP 3333/TLS business protocol.
- Ran `dotnet build src/E7.Server -c Release --nologo`: success, 0 warnings, 0 errors.
- Recorded a conditional go decision and debugger-assisted online/offline test protocol in `reports/project-status-decision-20261206.md`; updated the active plan and findings to defer the lower-information version-host blocking test.

### Current Decision
- Continue only through two gates: repeatable cold-offline startup into the PC module/lobby, then a first original-client business request reaching and being accepted by the local service.
- Hold broad gameplay expansion until both gates pass. If either stays blocked after a bounded diagnostic round, reassess Steam versus STOVE versus a standalone client instead of accumulating more passive metadata.
- User performs game interaction. Current requested user action, if proceeding, is the paired debugger run described in the decision report.

### Test Results
| Test | Result |
|---|---|
| Saved-project Ghidra caller analysis | Passed; callback registration and config precondition recovered. Exact Steam API result linkage remains unproven. |
| C# release build | Passed; 0 warnings, 0 errors. |
| Game-client modification / live run | Not performed. Original client file hash unchanged; no runtime test in this continuation. |

## Session: 2026-12-06

### Current Status
- **Phase:** 2 - 平台 SDK 与启动链定位
- **Started:** 2026-12-06

### Actions Taken
- 核对 `.planning/.active_plan` 和全部命名计划后，按用户指出改用当前离线大厅目标，并建立新的独立计划。
- 复核 README 的当前优先事项和 Steam 离线启动对照报告。当前证据显示 Steam 离线模式可启动主程序，但在平台 SDK 初始化前停在标题画面。
- 记录现有 STOVE 本地 TCP 转发已达本机监听器、但原版显示 `code:302` 且未交换业务消息的边界。
- 核对提交 `fc7b52c`、项目需求基线和活动指针。12 月 6 日中午的目录审阅已经完成。当前专题是无旧会话断网首次进大厅。
- 在离线轮的游戏目录发现 4 项媒体缓存活动，并从恢复在线轮的原版诊断中读到大厅场景及点击时间。查现存目录无法补回离线轮的场景记录，已扩展现有场景采样器支持 Steam。
- 20:36（北京时间）开启限时采样并请用户在 TUN 可用时从离线 Steam 启动一次游戏。场景输出位置为 `local/steam-title-20261206-203648/scope.jsonl`。主机采样等待 Meta 网卡出现。本条只记录准备情况。
- 20:39 用户提前退出一次在线启动，此轮只作开头连接对照。20:40 重新开启独立采样，核对了用户图 6、Steam 平台断开时间、127 次游戏连接快照、95 秒场景观察、退出事件和 SDK 日志。20:45:33 进程已正常退出。摘要写入 `docs/research/evidence/20261206-steam-startup/title-rerun.json`。

### Test Results
| Test | Expected | Actual | Status |
|------|----------|--------|--------|
| 计划选择与目标核对 | 当前活动计划指向本任务，目标覆盖首次无平台会话离线进大厅 | 新计划 `2026-12-06-offline-lobby-startup` 已建立并成为活动计划，目标与 README 当前验收一致 | passed |
| Steam 离线启动日志复核 | 找到在线与离线启动的首个已知差异 | 在线调用 SDK 初始化、取用户和提交区服资料；离线样本缺失这些调用且停在标题 | passed |
| 两个发行版的场景筛选 | 跳过旧快照和另一发行版的新快照 | 两组临时目录测试均读到对应发行版的新运行；真实 Steam 在线快照读到 `lobby` 和 `lobby_update` | passed |
| Steam 离线且 TUN 开启 | 独立记录启动到标题或大厅的状态 | 停在标题，游戏已建立发行方连接，离线轮没有产生可用于定因的 SDK 初始化结果；本地大厅尚未实现 | observed |
| SDK 启动检查筛选 | 同时识别 STOVE 已有调用和 Steam 的异步变体 | 两份 Steam 成功样本有版本查询和启动检查，两份离线样本和提前退出的在线样本缺失；三份 Steam 归档的既有调用时间保持一致，六份 STOVE 启动仍能读出已知启动检查 | passed |

### Errors
| Error | Resolution |
|-------|------------|
| 旧计划指针加上多计划状态导致默认解析结果为空 | 查明无 PLAN_ID 时存在多计划拒绝逻辑，依据用户纠正创建并固定新的离线大厅计划 |

### 21:09 在线和 21:13 离线对照

- 用户保持 TUN 开启，亲自从 Steam 库启动，两次结果分别为到达大厅和停在标题。游戏进程均已退出。原始帧字段、进程主机快照和场景时间位于 `local/version-online-20261206-210811/`、`local/version-offline-20261206-211159/`。已归档的 JSON 保留证据指纹及摘要，原始观测未保存应用正文。[本轮摘要](../../docs/research/evidence/20261206-steam-startup/version-host-and-platform.json)
- 从 `%LOCALAPPDATA%/STOVEPCCLIENTMODULE/logs/EpicSeven_Steam/` 核对三份成功启动的 APIModule 日志。扩展现有 SDK 日志摘要器以读取两项 PC 模块调用。以 Steam 游戏进程时间界定离线启动窗口，避免把同日另一轮在线日志归入离线样本。
- 从三份模块日志共同记录的 URL 保存公开配置到 `local/server-content/ServerDefaultConfig_0.0.0.json`。C# 发布成功。另起两个临时 SQLite 验证开启配置时同路径 HTTP 200 且 SHA-256 与公开文件一致，未传配置时同路径 404。两次原有账号名单接口都返回 200。原版两轮实机均使用原有网络路径。这项服务侧测试在原版退出后独立进行。
- 交接恢复时读取本目录的 task_plan.md、findings.md、progress.md。继续第 2 阶段，原版游戏接收本地账号响应和无旧会话首次断网进大厅两项仍待验收。

### 标题阶段的补充诊断

- 对照 OpenMFF 的历史协议记录和 E7 的原始帧字段。当前 E7 抓取仅保留时间、长度、握手和 HTTP 元数据，无法从归档恢复版本服务的响应正文。业务 TCP 3333 的首段特征不足以判定 AES。
- 复查 21:13 离线运行自己的 Sentry 快照、两版设置库索引和两轮启动窗口的 Steam 客户端常规日志。现有材料没有给出版本响应结果。官方 `log_ipc` 提供按游戏进程汇总接口调用的新观测项，已请用户做离线短测。
- 用户完成离线和在线对照。归档前逐行比对了两个 Steam 汇总与控制台中各自时刻的副本。离线汇总 12 行，在线汇总 13 行，两轮均已停止统计。用 Steam 的进程跟踪、游戏 SDK 日志和在线轮大厅点击核实各自的运行窗口。单次调用的异步完成情况仍未知。[对照结果](../../docs/research/evidence/20261206-steam-startup/steam-ipc-comparison.json)

### 外部审查后的技术决策

- 对照原始摘要、Valve 的公开文档和 STOVE 启动器退出实验，分别记录已观察到的网络活动、票据调用、原版界面，以及独立 HTTP 客户端请求本地服务的结果。此次仅评估和更新计划，未启动游戏或改动网络与客户端。
- 下次实机的单变量、有效性检查、恢复验证和分支决策见 task_plan.md 的 Next Step。票据回调的状态若可从受支持的诊断取得，可一同对照。补丁是否必要、适用于哪一版客户端仍待独立启动路径验证。
- 交接时只读检查确认 Steam 游戏进程已关闭，Meta 网卡未处于 Up 状态，当前 PowerShell 无管理员权限。本轮未执行阻断。已将“PC 模块开始初始化但未进大厅”作为单独结果写入计划。

## 2026-12-07 OpenMFF 对照与 E7 下一步重排

- 核对 OpenMFF 的 `connect-mumu.ps1`、`start-server.ps1`、`server.py`、`mff_protocol.py` 和项目交接记录。确认其本地接入由 MuMu hosts、ADB reverse、按应用 UID 的 Android NAT、临时 CA 信任、本地 HTTP/HTTPS 服务和 MFF 专属协议编解码共同完成。
- 找到 OpenMFF 冷离线的直接记录 `F:/Codex/openmff/work/progress.md:441-457`。首轮缺少哈希路径 `server_info.txt` 时返回三个 404，加入服务响应后用户在主机 VPN 关闭情况下重新冷启动成功，日志继续到 CheckAccount、PreLogin、GetVersion、Login、IamAlive、Login2、SyncData、AttendanceInfo 与英雄数据请求，客户端可见本地账号状态。
- 判断 OpenMFF 支持本地路由兼容服务的总体架构，但不能提供 E7 TCP 3333 的协议参数或 Windows 游戏进程路由代码。原计划的下一项 x64dbg 自动附加不再执行，改为优先采集正常 STOVE 大厅期间的 TCP 3333 全双向负载。
- 检查 `tools/Capture-E7ServerTraffic.ps1` 的 PowerShell AST，语法通过。当前 Meta TUN 网卡未处于 Up 状态，因此本轮没有产生 E7 抓包，也没有修改游戏、网络或本地服务。
- TShark 依赖存在于脚本配置路径 `F:/Software/Wireshark/tshark.exe`。一次把状态检查、网卡枚举和 Git 忽略查询嵌入 PowerShell 哈希表的汇总命令触发解析错误；拆分后路径检查通过，已有独立 `git check-ignore` 结果确认 PCAP 目录受 `/local/` 忽略规则覆盖。

## 2026-12-07 核验 Fable 的 E7 网关协议审查

- 按活动计划恢复 `2026-12-06-offline-lobby-startup`，检查本机 STOVE 安装及既有 Ghidra 工程。当前 `EpicSeven.exe` 版本 `1.0.1031.0`，SHA-256 `09CA7B4B14863EB98D6E3C0F1650F27D89CC2401ED73E6C744ABE7D859CAC275`。
- 对 `EpicSeven.exe` 做偏移限定的 ASCII 扫描，确认 Fable 截图的 `GatewayCryptoContext`、各 Lua 方法参数说明、X25519/HKDF/ChaCha20-Poly1305 suite 名称、协议标签、C2S/S2C key/nonce 与 finish 标签全部位于同一 `.rdata` 字符串簇。PE 文件偏移映射到当前 Ghidra 地址空间为 `0x141A1DE98` 起。
- 使用只读 `InspectStringXrefs.java` 检查既有 `/EpicSeven.exe` Ghidra 程序。目标地址仍是 undefined data，没有已建引用；下一步要先查 Lua binding 注册表和数据指针，不能把无 xref 结果当作死代码。
- 解析本地 `manifest.ssra`，验证格式 v4、资源构建号 23、177 chunks/100,363 paths，并确认 base 与 story_scripts 分块存在。尚未从分块中检索或提取 Gateway Lua 调用脚本。
- 决定先做目标 PE 的注册表/调用点和 SSRC Lua 资源分析，再用 TCP 3333 正常在线实流确定服务器公钥/key_id、finish 和帧编码。采集脚本仍作为实流阶段工具，离线平台启动保持独立阶段门。
- 两条检索曾产生无效的大输出：一次全仓库 `rg` 扫入 86,000+ 行启动 CSV，另一次 `rg -a` 将 PE 二进制行整行打印。改为限定代码文件及精确偏移扫描；未修改游戏文件或网络设置。
- 新增路线评估文档 `docs/research/路线评估与下一步-2026-12-07.md`，记录 OpenMFF/E7 可迁移边界与阶段门。随后 Fable 的 `GatewayCryptoContext` 线索在 STOVE 二进制中得到字节级验证，当前工作顺序调整为静态调用链、资源脚本和在线实流分段取证。
- 用户要求暂停研究并交由 Fable 复核。本轮创建 `docs/research/Fable复核交接-GatewayCrypto-2026-12-07.md`，将项目目标、当前 C# 原型、协议与启动双阶段门、本机已验证字符串、SSRA 资源状态、Ghidra 未完成状态、OpenMFF 可迁移边界以及具体审查问题整理为单一交接入口。README 和路线评估文档已加入链接。
- 复核 Ghidra 日志，确认 19:25 开始的全量分析没有成功完成标记，`gateway-crypto-xrefs.log` 为空，目标分析进程当前不存在。该轮以退出码 1 结束并有多个地址空间/反编译警告，故当前数据库可能部分写入。已在计划和交接文档明确记录，恢复时建议复制工程并使用局部分析。
- 本轮按用户要求暂停后续游戏操作、TUN 抓包和新分析。当前无需用户进行实机操作，等待 Fable 审查意见。

## 2026-12-08 项目状态复核与仓库整理

- 审阅 Claude/Fable 后续本地提交：S2 静态记录新增握手转录、HKDF、proof、状态结构和 AEAD 帧布局；S3 两轮 PCAP 的 TCP 3333 流有分析记录并提取 GA/GB 两个 server public key。`key_id`、首轮 ServerHello 完整结构和 Lua 调用顺序仍未解决。
- 核对 `src/E7.Server` 只有 HTTP/JSON 和 SQLite 英雄原型，源码没有 TCP 3333 监听器或 GatewayCrypto 实现。`dotnet build src/E7.Server/E7.Server.csproj -c Release --nologo` 通过，0 warning、0 error。
- 在当前 Windows 10 build 19045 上测得 `ChaCha20Poly1305.IsSupported == false`。PowerShell 使用 .NET 11.0.0；curve25519 临时 ECDH 双端共享秘密相等，但这不能验证 .NET 10 发布程序的原始公钥互操作。前次 findings 对“目标 Windows 的 .NET 10 无需外部密码学依赖”的判断已更正为待验证。
- 发现 `Capture-E7ServerTraffic.ps1` 最近改成无 BPF 采集整个 Meta TUN。为保留动态 TUN IP 的兼容同时减少无关数据，改成仅采集 TCP 3333 和 80；PowerShell 语法及后续实际捕获仍需验证。
- 审阅本地未跟踪资产，原始 PCAP、Ghidra 数据库和聊天资料包不适合作为常规源码提交。将选择体量适当、可复核的反汇编导出、启动诊断报告和分析工具，随后校验并推送本地领先的 Git 提交。

## 2026-12-08 Q4 深入分析 + 交接文档更新

### 本次会话目标
从上轮中断点继续：确定 server_public_key / key_id 获取路径（Q4），为 TCP 3333 stub 实现做准备。

### Actions Taken

**上下文恢复**
- 恢复活动计划 `2026-12-06-offline-lobby-startup`，确认现有 findings.md 中 S3 新采集结论完整记录了 GA/GB 两个 server_pubkey。
- 确认当前进展状态：GA = `4740fc10eead2a4d756e417f8ee287d0d87c23b05cb3c130f7c37a5b64b431f0`（Group A），GB = `bda54c0709d0f7f9d40204f100bf78241b72370226d1b4ddd5d07723ec05b200`（Group B）均已提取，key_id 仍未知。

**Q4 两条候选路径确认**
- 路径 A（HTTP 探测）：findings.md 记录游戏在进入大厅后约 1.4s 内对 `epic7-sc.game.playstove.com` 发出过一次 HTTP GET（392B JSON 响应，content_type: application/json），但 URL 路径未记录、内容未保存。对 `/manifest/manifest.json`（stream 87/96）解压后确认为 TFLite AI 模型清单，**不含**网关密钥配置。
- 路径 B（SSRC 解包）：`bin64_b01_0.ssrc`（magic `1b5307df080cdf35`，高熵格式，疑含 Lua 字节码）是另一候选。
- 路径 C（EXE 字符串搜索）：当前会话开始时尝试搜索 EXE .rdata 中含 `gateway/key/public_key/.json/api` 的 URL 路径字符串，因工具错误（内部错误）未完成。

**尚未执行的关键操作**
- EXE .rdata URL 路径字符串扫描（工具错误中断）
- `bin64_b01_0.ssrc` 格式解析
- HTTP 探测 `epic7-sc.game.playstove.com` 配置端点

### Current State（截至本次交接）

| 项目 | 状态 |
|:-----|:-----|
| createClientHello 完整流程 | ✅ 已确认（state 布局 + 输出格式） |
| acceptServerHello 完整流程 | ✅ 已确认（HKDF + AD + proof + 状态机） |
| 加密帧格式（sealFrame/openFrame） | ✅ 已确认（header 14B + ChaCha20-Poly1305） |
| server_public_key（GA/GB） | ✅ 已从 pcap ClientHello 提取 |
| key_id | ❌ 未提取（需 SSRC 解包或 x64dbg hook） |
| Q4 HTTP 端点 URL | ❌ 未记录 |
| s86 第三把公钥候选 | ❌ 未确认 |
| TCP 3333 ServerHello 明文布局 | ⚠️ 部分确认（`5b43` 两流 22B 相同字段，非完整） |
| TCP 3333 stub 实现 | ❌ 未开始 |
| X25519 密钥对生成 | ❌ 未完成 |

### 下一步（给接手模型的操作建议）

优先级 1 — **key_id 提取**（三选一）：
1. `bin64_b01_0.ssrc` 解包：先读前 32B 判断格式（已知 magic `1b5307df080cdf35`），如果是自定义压缩/加密则尝试 zstd/lz4/zlib/xor 常见变体；如果是已知格式（如 oodle/kraken）调用相应工具
2. EXE .rdata 字符串扫描：用 `python -I` 对 `F:/Software/STOVE/Games/EpicSeven/EpicSeven.exe` 的 `.rdata` 节（foff `0x1a12400` 起，长 `0x689800`）搜索含 `gateway`/`/config`/`key_id` 的可打印字符串，找到 HTTP 端点 URL 后做 HTTP 探测
3. x64dbg 单次运行时 hook：在线进大厅一次，读 `acceptServerHello` 核心 `0x1401900c0` 返回后 `[state+0x08]` 的 key_id 字符串

优先级 2 — **实现 TCP 3333 stub**（key_id 获取后立即执行）：
- C# `.NET 10`，接受 ClientHello，提取 client_pubkey `[0:32]` + client_nonce `[32:64]`
- 生成服务端 X25519 临时密钥对（fake_priv/fake_pub）
- 计算 ECDH = X25519(fake_priv, client_pubkey)
- 构造 ServerHello：server_pubkey ‖ server_nonce(32B) ‖ server_proof（AEAD MAC over AD）
- 派生会话密钥（HKDF-SHA256，标签见 findings.md §HKDF 标签）
- 解密后续业务帧并记录明文

优先级 3 — **TUN 重定向更新**：
- 将 Meta TUN 目标从在线 `198.18.0.x:3333` 指向本地 stub 监听端口
- 请用户开启 TUN 后以 STOVE 启动游戏，捕获首条明文业务消息

### 文件路径参考

| 文件 | 用途 |
|:-----|:-----|
| `F:/Software/STOVE/Games/EpicSeven/EpicSeven.exe` | 目标 PE，SHA-256 `09CA7B4B…` |
| `F:/Software/STOVE/Games/EpicSeven/bin64_b01_0.ssrc` | Lua 字节码候选（magic `1b5307df080cdf35`） |
| `local/protocol-captures/stove-gameserver-20261207-225231.pcapng` | 第二次 TCP 3333 采集（GA/GB 来源） |
| `local/protocol-captures/stove-tcp3333-20261207-213333.pcapng` | 第一次 TCP 3333 采集 |
| `src/E7.Server/Program.cs` | C# 服务（尚无 TCP 3333 实现） |
| `.planning/2026-12-06-offline-lobby-startup/findings.md` | 完整协议参数与函数地址表 |
| `docs/research/Fable复核交接-GatewayCrypto-2026-12-07.md` | 上次交接文档 |

### Errors
| Error | Description |
|-------|-------------|
| Bash 工具内部错误 | 本次会话开始时执行 EXE .rdata 字符串搜索的 Python heredoc 命令返回"Tool result missing due to internal error"，未执行。需在下一会话重试。 |
| manifest.json 误判 | 此前曾怀疑 HTTP 392B JSON 响应含密钥配置；解压确认为 TFLite 清单，已排除。 |
