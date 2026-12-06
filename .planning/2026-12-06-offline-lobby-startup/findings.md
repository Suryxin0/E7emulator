# Findings & Decisions

## Requirements
- 用户目标是关服后可以在本机首次启动并游玩原版客户端。
- 本任务的第一项交付验收为没有旧平台登录会话、断开外网后，从启动进入大厅，并由本地服务提供启动所需的账号数据。
- 用户负责实际游戏内操作。项目技术路径及工具侧调查由 Codex 判断和执行。
- 遇到平台 SDK、启动器或协议方面的实质阻塞时，需要及时报告具体证据和影响。

## Research Findings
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
- OpenMFF 的参照记录在同机 `F:/Codex/openmff/work/progress.md` 的第 441 行起。首次关闭 VPN 冷启动时，缺少 `server_info.txt` 产生三个 404，补齐后原版继续预登录、版本检查、登录、同步并显示既有存档。其 MuMu/ADB 路由不可直接用于 Windows 原版。
- [Steam 离线启动对照](../../docs/research/Steam旧备份与STOVE连接对照.md)
- [项目当前优先事项和本地服务边界](../../README.md)
