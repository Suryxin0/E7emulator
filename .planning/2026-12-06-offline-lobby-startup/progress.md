# Progress Log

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
