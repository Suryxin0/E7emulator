# Task Plan: 原版客户端首次离线进入本地大厅

## Goal
让保存的兼容版原版客户端在没有旧 Steam/STOVE 会话且断开外网时连接本机私服，创建本地账号并首次进入大厅，再确认启动所需的账号请求由本地服务完成。

## Next Step
**S2/S3 主要分析已有结果，当前仍在 S4 准备阶段。Q4 和运行时密码学可用性是开始 stub 前的阻塞项。**

已完成：
- S2 capstone 反汇编：所有核心 VA、状态结构体布局、HKDF 标签/顺序、帧格式、nonce 构造、AD/转录、proof MAC（详见 findings.md §GatewayCryptoContext 反汇编结论）
- S3 双轮实流采集：GA（`4740fc10…`）/ GB（`bda54c07…`）从新采集 ClientHello 提取；服务端公钥不落盘结论确认；TFLite manifest 和 .xem/.c0/base ssrc 全部排除
- 项目目标框架为 .NET 10；HKDF/ChaCha API 存在，但当前 Windows 10 build 19045 实测不支持 `ChaCha20Poly1305`，密码学后端方案待定

**接手需完成**：
1. **Q4 收尾**：`ServerDefaultConfig` 已确认不含网关配置（B9）。key_id/server_public_key 来源收窄至 s-api TLS 响应体 / ssra 内容链 / 加密 Lua / 运行时内存。最低成本路径：x64dbg 断 `createClientHello`（VA `0x140191b10`）读 `[state+0x08]`（key_id）与 `[state+0x70]`（pubkey），或断 `GatewayCryptoContext:new` Lua 绑定读入参。
2. **密码学后端可行性**：在 net10 发布目标上验证 X25519 原始公钥互操作和 ChaCha20-Poly1305；当前 Windows 10 build 19045 的后者为 unsupported，比较随包库/本机库实现。
3. **S4 C# TCP 3333 stub**：Q4 与密码学后端确认后，解析 ClientHello、完成 DH/HKDF、构造 ServerHello 并解密业务帧。
4. **S5 联调**：本地重定向至 stub，用户实机确认原版收到有效握手及首条明文业务请求。
5. **S6 离线启动门**：单独追踪 Steam/STOVE 平台启动依赖，验收无旧会话冷启动进入本地大厅。

## Current Phase
Phase 2

## Phases

### Phase 1: 当前目标与证据基线
- [x] 纠正旧计划指针，将任务聚焦到首次离线进入本地大厅。
- [x] 记录用户约束和可验收条件。
- [x] 汇总 Steam/STOVE 离线与在线启动的现有日志、截图和结论。
- **Status:** complete

### Phase 2: 平台 SDK 与启动链定位
- [x] 对齐一次成功与一次失败的版本主机双向 TCP/TLS 元数据、游戏场景和平台日志，并从当天三次成功启动确认更早的 PC 模块标记。
- [x] 静态定位标题至 PC 模块初始化的回调边界；成功日志已确认后续 BaseSDK 获取用户和提交区服资料调用。
- [x] 用静态分析记录当前 STOVE `EpicSeven.exe` 中 `GatewayCryptoContext` 的主要握手/帧密码逻辑；原始 capstone 输出缺失，且三个帧核心方法仍待独立复核。
- [ ] 从构建 23 的 SSRC 资源定位 GatewayCryptoContext 的 Lua 调用顺序。
- [x] 采集两轮正常 STOVE 会话并从完整 Meta TUN PCAP 中识别 TCP 3333 双向流；原始 PCAP 本地保留，包含与项目无关的 TUN 数据。
- [ ] 让原版客户端通过本地兼容服务完成一次可辨认的业务请求/响应。
- [ ] 核实 Steam 离线会话、STOVE 启动器 IPC、本地配置与 SDK 依赖的关系。
- [ ] 形成可复现的第一个阻断点和候选离线入口。
- **Status:** in_progress

### Decision checkpoint (2026-12-06)
- 继续推进到“冷离线启动”和“原版首条本地业务请求”两道阶段门；未通过前暂停扩玩法。
- 将项目对外目标表述为本机私服，第一阶段验收仍是无旧会话断网首次进入大厅并由本地服务响应。
- 当前 C# 服务是 loopback HTTP/JSON 账号原型，不是原版 TCP 3333/TLS 服务。
- Steam 票据回调仍未定因。静态分析显示回调由异步状态机注册，注册前有 `stove.environment` / `stove.game_id` 配置检查；下一步需要在线/离线运行时对照。

### Phase 3: 本地启动路径实施
- [ ] 选择证据支持的最短路径，必要时构建可撤销的本地适配或启动实验。
- [ ] 让游戏侧初始化使用本地账号并触发至少一项本地业务请求。
- **Status:** pending

### Phase 4: 无会话断网验收
- [ ] 在无旧平台会话、无外网环境验证原版进入本地大厅。
- [ ] 对齐进程、SDK 诊断、本地服务请求响应和用户看到的大厅状态。
- **Status:** pending

### Phase 5: 交付与后续路径
- [ ] 记录已解决部分、未解决依赖和可复现步骤。
- [ ] 更新项目入口文档并报告是否需要用户做下一项实机操作。
- **Status:** pending

## Decisions Made
| Decision | Rationale |
|----------|-----------|
| 以无旧平台会话且断开外网后的首次进大厅作为主验收 | 这是项目关服后独立本地可玩的第一道门槛。已有会话中断网查看缓存页面属于另一项验收。 |
| 先复核 SDK 初始化边界，再动本地业务服务 | Steam 离线启动日志没有记录 Base_InitializeEx、Base_GetUser 或区服资料提交，尚不能确认客户端进入本地服务阶段。 |
| 由用户负责游戏内实机操作 | 用户已明确实际操作由自己执行。工具侧优先完成只读分析和可撤销准备。 |
| 当前优先级依据已提交的 `fc7b52c` 和用户最新要求确定 | 11 月 30 日的 STOVE 专题计划与 12 月 6 日中午的目录审阅均已结束。英雄等级联调和 PvE 续战在离线大厅之后。 |
| 沿用 OpenMFF 按一条请求验证的办法 | OpenMFF 的实机日志可对齐游戏请求、本地响应和界面。E7 的传输与平台依赖按本构建取证。已用独立 HTTP 客户端校验平台公开配置的本地响应，原版请求归属和界面推进留待验证。 |
| 交接继续使用本目录的三份 planning-with-files 文件 | 用户要求保留研究进度以支持压缩上下文和换会话。恢复时固定 `PLAN_ID=2026-12-06-offline-lobby-startup`，从本文件的 Next Step 继续，证据索引在 findings.md，操作和复测在 progress.md。 |
| 先判断标题阶段的 Steam 接口调用，业务包编解码留到对应业务出现时核验 | 21:09、21:13 的采样仅保存帧字段。版本服务使用 TLS，TCP 3333 的应用层编码未知。OpenMFF 的 AES 属于另一个游戏的已验证协议。 |
| 票据回调作为可并行采集的诊断，优先用可撤销的单变量实验决定路线 | Valve 公开说明可按回调 ID 范围输出事件，未承诺控制台会提供游戏进程归属和结果字段。重复同样的调用计数无法判断票据是否导致标题等待。STOVE 启动器 IPC 失败与 Steam 离线标题分属不同实验。 |
| 借鉴 OpenMFF 的分层接入方法，但先采集 E7 自身 TCP 3333 协议 | OpenMFF 的本地 hosts、ADB reverse、按应用 UID 的端口转发、TLS 和游戏专属协议处理有实际代码与冷离线成功日志；E7 是 Windows 原生客户端，目标端口和协议均不同，MFF 算法/密钥不能复用。 |
| 下一项实机操作优先于再次调试器附加 | `Capture-E7ServerTraffic.ps1` 语法检查通过，当前 TUN 未启动；完整业务样本比继续追查延迟出现的重复进程弹窗更能推进原版本地服务联调。 |
| 先分析游戏本体的 GatewayCryptoContext，再实现本地协议层 | Fable 已记录主要握手、KDF、proof 和 AEAD 帧细节，并完成两轮 TCP 3333 流分析。key_id、首次 ServerHello 外层格式、Lua 调用顺序及 net10 目标系统的 ChaCha 后端仍待确认。 |
| 按用户要求暂停并交由 Fable 复核 | 2026-12-07 本机验证了网关加密类及方法签名，但 Ghidra 全量分析未完成，脚本和线缆协议仍未知。复核文档已放在 `docs/research/Fable复核交接-GatewayCrypto-2026-12-07.md`。 |
| S3 完成，Q4 service_public_key 已提取，key_id 仍待确认（2026-12-07~08） | GA（Group A）和 GB（Group B）两把 server_pubkey 已从新采集 ClientHello [27:59]/[18:50] 提取；磁盘全面否定（EXE/ssrc/缓存）；公钥仅存进程内存。key_id 是剩余阻塞：三路径 bin64_b01_0.ssrc/HTTP 端点/x64dbg 均可尝试。 |
| 排除 PCSDK ServerConfig 作为网关配置来源（2026-12-08 深夜） | ServerDefaultConfig_3.4.1.json 实际拉取并解析，仅含 PCSDK API base URL 表，无 gateway/key_id/server_public_key 字段；BaseSDK 181 行日志零网关字样。网关配置不经 PCSDK 路径。key_id 提取转向 x64dbg 运行时断点（createClientHello 或 GatewayCryptoContext:new）为最低成本路径。 |
| 排除 .xem/.c0/base ssrc/manifest.json 作为密钥来源（2026-12-08） | .xem=XIGNCODE3 加密；.c0=图片缓存；base ssrc=PNG 图集；manifest.json=TFLite AI 清单。这些路径确认无效，避免后续重复排查。 |
| 交接所有突破性阶段至 planning-with-files 文档（2026-12-08） | 用户要求换模型继续，B1–B7 完整记录进 findings.md§阶段突破时间线，task_plan.md Next Step 更新为当前精确状态。 |
| 修正 .NET 10 密码学能力判断（2026-12-08） | 在本机 Windows 10 build 19045 查询 `ChaCha20Poly1305.IsSupported` 得到 false；此前仅依据 API 类型存在推断可用，未核对 OS 后端支持。明确将 crypto backend 设为 S4 前置验证。 |

## Errors Encountered
| Error | Resolution |
|-------|------------|
| 未设置 PLAN_ID 时，计划解析器因存在多个命名计划而返回空结果 | 依据用户指出旧计划已过时，初始化并固定本任务专属 PLAN_ID。 |
| 交接记录中曾出现 PowerShell 查询失败及二进制检索输出过多 | 本轮按已知启动窗口读取日志，缓存格式只核验文件头与正文起始标记。 |
| 枚举客户端模块子目录时，附加显示命令对目录使用文件专属属性，导致两行路径显示报错 | 改为读取 FullName，核对两个实际目录及采样窗口内的文件写入数。 |
| 用 11 月报告引用的 STOVE 临时 SDK 日志回归时，该文件已不在本机目录 | 改用 12 月 6 日六份真实 STOVE 正常启动日志复核原有调用名，并对照三轮归档 Steam 摘要的既有字段。 |
| 首次提交时 Git 没有默认作者身份 | 单次提交沿用本仓库最近六份提交的 Codex 作者身份。 |
| 在线帧采样的首次启动把网卡 GUID 字符串当成 Guid 对象，TShark 参数不完整并退出 | 直接使用网卡提供的 GUID 字符串重启并确认正在监听 Meta 后才请用户开游戏。两轮都捕获到启动初始握手。 |
| 汇总采集依赖状态的 PowerShell 探针因在哈希表中嵌入 Git 命令而解析失败 | 将 TShark 路径与网卡状态查询拆开；单独确认 `F:\Software\Wireshark\tshark.exe` 存在，Meta 网卡本轮未启用。 |
| 全仓库协议关键词检索误扫启动文件追踪 CSV，产生超大截断输出 | 后续检索限定源代码/报告类型并排除 `docs/research/evidence/**`，不再对逐事件 CSV 做全文检索。 |
| `rg -a` 对 PE 二进制命中时输出整行二进制内容，结果不可读 | 改用文件偏移限定的 ASCII 扫描，只输出精确命中的字符串与偏移。 |
| Ghidra 全量自动分析期间用户要求暂停，进程以退出码 1 结束；日志留下反编译与地址空间错误且 xref 输出为空 | 记录为未完成分析，不以空 xref 作结论。暂停期间不重跑，后续先复制工程并按精确字符串引用做局部分析。 |
| Python stdout GBK 编码错误（`UnicodeEncodeError: 'gbk' codec`） | Windows GBK 终端无法编码二进制转 UTF-8 的结果。改用 `sys.stdout.buffer.write()` 或 `decode('ascii','ignore')` 或先写文件再读。 |
| .rdata VA 偏移计算错误（遗漏 .rdata 节对齐 gap 0xC00） | 旧算法直接 `va - ImageBase`，忽略节表 raw_off 与 va 间对齐缺口。修正为 `foff = raw_off + (rva - sec_va)`。影响多条旧 HKDF 标签 VA 记录（已全部修订）。 |
| LEA 扫描无结果（目标字符串 VA 计算错误） | 初始扫描用错误 VA `0x141a1df35`；查证字符串实际 foff=0x1a1d310，VA=`0x141a1df10`，改正后命中。 |
| manifest.json 流 body 显示二进制乱码 | 流体为 gzip 压缩（`1f8b` magic）。改用 `gzip.decompress()` 后正常解析为 TFLite 清单 JSON。 |
| Bash heredoc 命令因 internal error 未执行 | 2026-12-08 EXE .rdata URL 扫描 Python 命令因工具内部错误返回空，未实际运行。需在下一会话重试（建议用 Python 脚本文件而非 heredoc）。 |
