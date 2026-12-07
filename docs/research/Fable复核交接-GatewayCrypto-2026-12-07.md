# Fable 复核交接：GatewayCryptoContext 与项目当前状态

更新日期为 2026-12-07。本文汇总截至本次暂停时的目标、已验证事实、未完成工作和建议复核点。外部截图中的分析仅作为线索，所有本机验证结果均单独标出。

## 项目目标与已确定事项

- 长期目标是开发《第七史诗》本地私服。保存的 Windows 原版客户端和游戏资源继续用于游玩，必要时可以分析或修改客户端，只要实际内容与体验不受影响。
- 首个验收是没有旧 Steam/STOVE 会话且断开外网时，从冷启动进入本地大厅，并让本地服务提供启动所需的账号状态。之后还要验证本地存档、关卡和单机玩法。
- 实时多人玩法无需支持断网运行。异步 PVP 仍需可玩，没有真人对手时可由本地幽灵玩家模拟。
- 长期希望跟进最新版本。STOVE 与 Steam 都是候选客户端，最终以哪个更容易稳定接入本地服务为准。
- 正式服务端已决定使用 C#/.NET 10 与 SQLite。Python 仅用于资源分析、开发辅助和回归脚本。
- 游戏内实机操作由用户完成。技术路线和工具侧调查由项目负责人判断。

## 当前阶段判断

项目有继续验证的价值，但尚未证明 E7 原版客户端能在冷离线状态进大厅，也尚未证明原版接受过本地业务响应。当前 C# 服务和资源读取器已经能支持开发实验，尚不能称为原版游戏私服。

需要把两个阶段门分开看。第一是绕过或本地替代平台启动依赖，让客户端无旧会话、断网进入大厅。第二是还原 E7 自身的网关协议并让原版完成至少一项本地业务请求。协议可以用正常在线会话研究，不能据此宣称冷离线启动已解决。

## Fable 截图中的网关线索

截图给出的关键接口与协议字符串如下。本机 STOVE 可执行文件中已逐字找到这些字符串。

| 项目 | 字符串或签名 |
|---|---|
| Lua 类型 | `su.GatewayCryptoContext` |
| 构造器 | `:new(key_id:string, server_public_key_raw:string)` |
| 客户端初始消息 | `createClientHello(protocol_version:number, suite:string)` |
| 处理服务端握手 | `acceptServerHello(protocol_version:number, suite:string, key_id:string, server_nonce:string, server_proof:string)` |
| 握手状态与帧接口 | `activateAfterFinishQueued`、`sealFrame(plain_flags:number, plaintext_body:string)`、`openFrame(full_frame:string)` |
| 密码套件标识 | `x25519-hkdf-sha256-chacha20poly1305-v1` |
| 域分离与协议标签 | `EPIC7-GATEWAY-HS-V1`、`EPIC7-GATEWAY-FRAME-V1`、`EPIC7-GATEWAY-V1 C2S KEY/NONCE`、`EPIC7-GATEWAY-V1 S2C KEY/NONCE`、`SERVER-FINISH`、`CLIENT-FINISH` |

### 本机验证记录

- STOVE 游戏目录为 `F:\Software\STOVE\Games\EpicSeven`。目标程序是 `EpicSeven.exe`，文件版本 `1.0.1031.0`，SHA-256 为 `09CA7B4B14863EB98D6E3C0F1650F27D89CC2401ED73E6C744ABE7D859CAC275`。
- 字符串位于 PE 文件偏移 `0x1A1D298` 至 `0x1A1DAF8` 的同一字符串区。Ghidra 映射地址从 `0x141A1DE98` 起。
- 这些字节证明当前 STOVE 客户端内含该 Lua 接口和协议相关标签。它们本身没有证明握手线缆字段布局、序列化方式、KDF 输入编码、proof 计算、frame 长度编码、nonce/tag 位置或完整调用顺序。
- 服务端公钥和 `key_id` 的来源、是否固定、如何轮换，尚未查明。也没有证据证明截图中所有接口均对应 TCP 3333，需用原生引用和实流关联。

## Ghidra 状态与限制

既有 Ghidra 工程位于 `local/ghidra-stove-profile/E7UserDefault`。用 `tools/ghidra/InspectStringXrefs.java` 查询目标字符串时，相关地址在 Listing 中仍是 undefined data，脚本未得到引用结果。零引用目前只能说明工程内尚未建立这些字符串的有效数据和 xref，不能视为未使用。

2026-12-07 19:25 左右曾对 `/EpicSeven.exe` 启动全量自动分析。日志 `local/ghidra-stove-profile/gateway-crypto-analysis.log` 在 19:31 的 demangled-variable 错误处结束，没有完整分析成功标记或目标 xref 输出。`gateway-crypto-xrefs.log` 当前为零字节，更新时没有发现仍在运行的对应 Ghidra 进程。此前用户要求暂停该次分析，命令以退出码 1 结束。日志中另有无效 PNG、地址空间和反编译警告，因此这次全量分析不能作为完成结果，工程数据库也可能保留了部分分析写入。

现存的 Ghidra 脚本和输出包括 `InspectStringXrefs.java`、`CallersByAddress.java`、`DumpFunctions.java`、`FocusedCallers.java`、`ImportRefCheck.java` 以及 `gateway-crypto-analysis.log`。这些工具和结果目前分散在工作区，尚未全部纳入 Git。

## 资源包检查

- 本机 `F:\Software\STOVE\Games\EpicSeven\gameres\manifest.ssra` 为 SSRA v4，资源构建号 23，清单含 177 个分块和 100,363 条路径。
- 目标安装目录有 `base_b00_0.ssrc` 至 `base_b03_0.ssrc`，也有 `story_scripts_b00_0.ssrc` 至 `story_scripts_b03_0.ssrc`。
- 当前索引检查没有找到独立 `.lua` 或 `.luac` 路径。Lua 调用脚本可能被打包在 `bin64/game.bin` 或其他资源中，这仍是待检假设。
- 尚未从上述资源块中提取并定位 `GatewayCryptoContext` 的构造、握手调用和请求流程。`tools/inspect_startup_resources.py` 是现有资源分析入口。

## 已有服务与客户端联调证据

- `src/E7.Server` 是 C#/.NET 10 与 SQLite 的本地原型，监听 `127.0.0.1:8765`，提供项目自有的 HTTP/JSON 账号和英雄管理接口。此前 Release 构建通过。
- 构建 23 的英雄资源读取、英雄等级存档及本地 HTTP API 已完成独立验证。部分历史 Lua 构造逻辑也已用本地状态进行对照。
- 该服务没有实现 E7 原版 TCP 3333 网关握手、帧加密或业务消息，游戏画面也尚未显示由该服务返回的状态。当前实现不能作为“原版已接入本地服”的证据。
- 先前本地转发实验显示客户端连接到本机 TCP 3333 后出现 `code:302`。探测代理只接受 HTTP CONNECT 并回送 `200 Connection Established` 后关闭连接，因此 `code:302` 不是已确认的 HTTP 状态码，也不能说明协议握手成功。
- `tools/Capture-E7ServerTraffic.ps1` 可在 Meta TUN 网卡上被动采集 TCP 3333。脚本做过语法检查，但本次暂停时 TUN 未开启，尚未取得完整的正常在线双向业务负载。

## 冷离线启动与调试器路线

- Steam 在线启动可以进大厅，离线模式目前停在标题。现有 SDK 日志只能缩小范围，无法确定离线等待的确切条件。
- STOVE 退出启动器后曾出现 BaseSDK 启动器 IPC 连接失败。它与 Steam 离线标题问题属于不同平台启动路径。
- x64dbg 启动附加实验曾延迟弹出 `Already Running : stove_epic7/live`。截图对应的进程快照存在两个游戏进程，但尚未证明重复实例弹窗的根因就是调试器链。自动附加路线目前暂停，不应直接重复此前流程。
- 允许对客户端做可撤销的本地适配或修改，这是用户已确认的项目约束。仍需证据选择最小修改点，平台启动适配不会自动解决 TCP 3333 协议。

## OpenMFF 可迁移的结论

`F:\Codex\openmff` 的冷离线成功记录证明了“原版客户端、目标流量本地路由、兼容协议服务”这一项目形态可以在另一款游戏中工作。可借鉴分层、逐步重放启动登录链以及同时用服务日志和客户端画面验收的方法。

MFF 的 Android ADB/iptables、HTTP 路径、AES 参数、Snappy 格式、密钥和业务对象都属于漫威未来之战，不能用作 E7 的实现参数。E7 是 Windows 客户端，必须依据自己的启动代码、TCP 3333 实流和资源格式取证。

## 请 Fable 重点复核

1. 从字符串所在 PE 段追到指针表、Lua 注册入口和原生实现，给出可复核的函数地址与反编译依据。说明正确的 Ghidra 分析策略，避免依赖不稳定的整程序自动分析结果。
2. 从构建 23 的 SSRC 与 `bin64/game.bin` 确认脚本实际位置，恢复 `GatewayCryptoContext` 的构造参数来源和调用顺序。
3. 逐项区分已知协议标签与尚未恢复的实际线缆格式。确定 ClientHello、ServerHello、finish 和加密帧的字段编码、长度边界、KDF 输入、proof 验证与 nonce/tag 规则。
4. 确认服务器公钥和 `key_id` 的获取方式、是否固定或随环境变化，并将静态结论与一次正常 STOVE TCP 3333 完整双向实流相互印证。
5. 判断这套握手是否确实承载当前已观测到的 3333/TCP 连接，以及平台 SDK 初始化在连接前后的依赖关系。
6. 评估现有 C#/.NET 10 是否能原样实现该协议所需的 X25519、HKDF-SHA256 和 ChaCha20-Poly1305 API。把需要外部密码学依赖的部分与业务服务拆开说明。
7. 给出最短的可证伪阶段顺序，分别覆盖协议识别、第一条本地请求/响应和无旧会话冷离线进大厅。指出哪一步需要用户实机操作，哪一步可完全离线静态完成。

## Fable 复核结果（2026-12-07）

以下问题已通过直接 capstone 反汇编 `EpicSeven.exe`（STOVE，SHA-256 `09CA7B…AC275`）逐字节确认，不依赖未完成的 Ghidra 全量分析。

### Q1（已解决）：Lua 绑定表 → 原生函数地址

| Lua 方法 | 包装 VA | 核心实现 VA |
|:---------|:--------|:-----------|
| `acceptServerHello` | `0x14018bb40` | `0x1401900c0` |
| `activateAfterFinishQueued` | `0x14018c360` | `0x140191a60` |
| `createClientHello` | `0x14018c950` | `0x140191b10` |
| `openFrame` | `0x14018cdd0` | `0x140193a60` |
| `sealFrame` | `0x14018cfb0` | `0x140194350` |

HKDF 助手：`0x140192190`（旧记录 `0x140192d90` 有误）；ChaCha20-Poly1305：`0x140193290`；帧组装：`0x140192420`；proof MAC 构造：`0x140192600`；teardown：`0x1401919d0`；`close()` 核心：`0x140191af0`（已确认）。

Ghidra 策略：不跑全量自动分析。在已知包装 VA（如 `0x14018bb40`）处单独调用 `analyzeHeadless -noanalysis -postScript CallersByAddress.java`；对核心实现 VA 单独跑 `Decompile` 脚本即可。已有 `CallersByAddress.java`、`FocusedCallers.java` 可直接用。

### Q3（已解决）：加密帧线缆格式

```
[0:4]   total_body_len (LE uint32) = payload_len + 26
[4:6]   flags (BE uint16)；bit2=方向位（seal 置 4），bit0=用户标志
[6:14]  nonce 计数器 (BE uint64)，严格递增且 ≠ -1
[14:]   ChaCha20-Poly1305 密文 + 16B tag
```

12 字节 ChaCha nonce：`[state+0x130/0x134]` 4B 种子（LE）+ `[state+0x138/0x140]` 计数器（BE）。
AD 固定取 `[state+0xd0]` 32B；**AD 构造来源已确认**：SHA256(握手转录)，在 `acceptServerHello` 内 `0x1401905a4` 计算，转录字段顺序见 findings.md。

### Q6（原初步结论，2026-12-08 已修正）：.NET 10 密码学可行性

当时仅确认 API 类型存在，未确认目标 Windows 的平台后端支持。后续实测本机 Windows 10 build 19045 的 `ChaCha20Poly1305.IsSupported` 为 false。X25519 也尚未在 net10 发布目标上验证原始 32 字节公钥互操作。不要将这条初步结论当作已解决。

### Q2、Q4、Q5、Q7（仍待解决）

- **Q2**：`bin64/game.bin` 高熵，Lua 调用顺序未恢复；SSRC 解包脚本待运行。
- **Q4**：服务器公钥与 `key_id` 来源未定位，推测在在线 ServerHello 中，待 Q5 实流印证。
- **Q5**：TCP 3333 完整双向实流未采到。需 Meta TUN 开启后运行 `tools/Capture-E7ServerTraffic.ps1`。
- **Q7**：最短可证伪阶段顺序（见下文 Q7 小节）。已成文。

#### Q7：最短可证伪阶段顺序

| # | 阶段 | 证伪条件 | 需要用户实机？ |
|:--|:-----|:---------|:--------------|
| S1 | 静态确认协议标签→绑定→核心函数（本轮已完成） | 任何 VA 反汇编与上文表格不符 | 否 |
| S2 | 追 ClientHello/ServerHello 线缆布局 + AD 构造（纯静态，继续反汇编转录累加器路径） | 无法确定字段编码/长度边界 → 必须依赖 S3 实流 | 否 |
| S3 | 采集一次正常在线 STOVE TCP 3333 全量双向实流（Meta TUN + `Capture-E7ServerTraffic.ps1`），用 S2 的布局解析首包，提取 server_public_key 与 key_id | 首包无法按 S2 布局解析 → S2 有误，回退修正 | **是**（用户开 TUN 并正常进一次在线大厅） |
| S4 | 最小 C# 网关实现（.NET 10 内置密码学），本地 3333 回放 ServerHello / 响应 ClientHello，原版客户端完成一次 `openFrame` 成功 | 客户端 `code:302` 之外出现新错误或握手失败 → 逐字段对照 S3 样本修正 | **是**（用户用 hosts/转发指向本地后启动游戏） |
| S5 | 首条本地业务请求/响应（sealFrame 加密的业务包被服务端解密并响应） | 客户端不发业务包或拒收响应 → 检查 finish/proof 逻辑 | **是** |
| S6 | 无旧会话冷离线启动进大厅（平台门，与 S3–S5 独立，可并行调查 Steam/STOVE 入口） | 停在标题 → 平台依赖未解决，与协议层无关 | **是**（用户冷启动） |

关键依赖：S2 静态可完成，失败只说明需 S3 补数据；S3 是唯一能确定 Q4（公钥/key_id）的途径；S6 与 S3–S5 无耦合，失败不影响协议路线判定。

## 仍未追踪的细节（修订：AD fill 和 close() 已解决）

**已解决（本次修订移出未知列表）：**
- AD（`[state+0xd0]`）：SHA256(握手转录)，在 `acceptServerHello` 内 `0x1401905a4` 计算，经 `0x1408e9510`/`0x1408e65c0`（BoringSSL SHA256）写入。转录字段顺序已确认（见 findings.md "AD 填充与握手转录"节）。
- `close()` 核心 VA：`0x140191af0`（state==4 guard + teardown 分发，本会话 capstone 确认）。

**仍未追踪：**
- Q2：`bin64/game.bin` / SSRC Lua 调用顺序（高熵待解包）。
- Q4：server_public_key / key_id 来源，待 S3 实流提取。
- Q5：TCP 3333 完整双向实流未采到（Meta TUN + `tools/Capture-E7ServerTraffic.ps1`）。
- `activateAfterFinishQueued`、`openFrame`、`sealFrame` 核心 VA 待独立反汇编复核（包装已确认）。

## 建议恢复顺序

1. 先复制现有 `E7UserDefault` 工程或新建干净副本，避免把此次未完成的全量分析结果当成可靠基线。
2. 以精确 PE 偏移和 xref 为入口，查 Lua 绑定表、注册函数及密码学方法实现，优先做局部交叉引用和局部反编译。
3. 解包构建 23 的 base 与可能承载脚本的资源，确认实际调用顺序和 key 参数来源。
4. 获得一次正常 STOVE 在线大厅的完整 TCP 3333 双向样本，先验证服务端握手和帧布局，再实现最小 C# 网关响应。
5. 让原版客户端完成一条可识别的本地业务请求与响应。平台冷离线启动保持独立阶段门，再选择最简单的 STOVE 或 Steam 入口做可回滚适配。

## 相关文件

- [当前路线评估](路线评估与下一步-2026-12-07.md)
- [阶段计划](../../.planning/2026-12-06-offline-lobby-startup/task_plan.md)
- [持续研究发现](../../.planning/2026-12-06-offline-lobby-startup/findings.md)（含完整反汇编结论，含状态结构体布局表）
- [操作和验证日志](../../.planning/2026-12-06-offline-lobby-startup/progress.md)
- [服务端与项目入口](../../README.md)
- [资源检查器](../../tools/inspect_startup_resources.py)
- [TCP 3333 被动采集脚本](../../tools/Capture-E7ServerTraffic.ps1)
- [Ghidra 字符串引用脚本](../../tools/ghidra/InspectStringXrefs.java)
- [本地 Ghidra 分析日志](../../local/ghidra-stove-profile/gateway-crypto-analysis.log)

## 2026-12-08 进度更新（覆盖上文过期的待办快照）

上文 Q6“已解决”及 S2/S3 待办表是 2026-12-07 的交接状态，现已被本节更新。

- S2 已有较完整的静态密码层记录，包括 `createClientHello`、`acceptServerHello`、HKDF 派生顺序、握手转录与 AD、finish proof、帧格式和 nonce。记录来自 Fable 的 capstone 分析。原始反汇编脚本/逐指令输出未入库，`activateAfterFinishQueued`、`openFrame` 和 `sealFrame` 核心函数仍需独立复核，SSRC/Lua 实际调用顺序仍未知。
- S3 有两份真实 TCP 3333 采样和流分析。第二次会话中，多个 ClientHello 包含相同的 32 字节服务端公钥缓存值，分为 GA/GB 两组；首次会话未观察到这些明文公钥。服务器 `key_id` 仍未提取，首次 ServerHello 完整外层格式和配置端点仍未知。392 字节 gzip 响应已辨认为 TFLite AI 模型清单，不能作网关配置证据。
- 当前主机为 Windows 10 build 19045。`ChaCha20Poly1305.IsSupported` 实测为 false，因此不能沿用上文“目标 .NET 10 无需外部密码学依赖”的结论。当前 PowerShell runtime 是 .NET 11.0.0，curve25519 ECDH 临时测试不等于 net10 发行包的 X25519 原始密钥互操作验证。S4 前需要确定能在目标 Windows 运行的密码学后端。
- `src/E7.Server` 当前仍只有本地 HTTP/JSON 与 SQLite 账号/英雄接口，没有 TCP 3333 listener、Gateway 握手或帧编解码。没有本地重定向、首条本地业务响应或冷离线进大厅的实测结果。
- `tools/Capture-E7ServerTraffic.ps1` 现限定捕获 Meta 网卡的 TCP 3333 和 80 端口。以前两轮 PCAP 曾采集整个 Meta TUN，含其他网络流量，原始 PCAP 留在本机 `local/protocol-captures/`，不纳入 Git。

### 当前建议顺序

1. 找到 `key_id` 和配置端点来源，并补齐首次 ServerHello 线缆布局。
2. 在 net10 和 Windows 发行目标上验证 X25519 原始密钥格式，再选定可用的 ChaCha20-Poly1305 实现。
3. 编写 C# TCP 3333 最小服务并用客户端完成握手和首条业务请求/响应。
4. 独立推进 Steam/STOVE 无旧会话冷离线启动。

项目事实、所有阶段证据和当前精确 Next Step 以[活动计划](../../.planning/2026-12-06-offline-lobby-startup/task_plan.md)与[研究发现](../../.planning/2026-12-06-offline-lobby-startup/findings.md)为准。
