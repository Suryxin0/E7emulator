# STOVE 平台依赖与区服交接

2026-11-30 · 游戏主程序 1.0.1031.0 · STOVE 安装版本 54 · 资源构建 23

在两次已知可以进入大厅的正常启动中，游戏专属 BaseSDK 日志都记录了 `Base_GetUser` 和 `Base_SetGameProfile`。在后者同一线程的进入和退出标记之间，都出现了 `world_id : world_asia`。因此可以确定，**最迟在这次平台调用时，已有会话的区服标识已经可用**。这个调用的日志没有给出游戏业务服务的目标地址。之前依据 SDK 导入表提出的运行时问题，在这两个具体样本中已有直接证据。[启动可行性和进程时间线](STOVE-PC-启动与接入可行性.md)

## 对齐两次正常启动

| 北京时间 | 第一次 | 再启动 |
|---|---|---|
| 游戏进程创建 | 20:33:03.956 | 21:02:19.424 |
| 首次记录 `Base_RestartAppIfNecessary` 进入 | 20:33:04.749 | 21:02:20.041 |
| 首次记录 `Base_Initialize` 进入 | 20:33:06.126 | 21:02:21.656 |
| 首次记录 `Base_GetUser` 进入 | 20:33:06.446 | 21:02:21.976 |
| `Base_SetGameProfile` 进入，调用内出现 `world_asia` | 20:33:06.729 | 21:02:22.309 |
| 资源补丁完成记录写入 | 20:33:07.962 | 21:02:23.567 |

对齐时将本机 SDK 日志时间加八小时，与启动器本地日志、Windows 进程创建和文件写入时间比对。再启动时，启动器在 21:02:16.147 记录打开平台 IPC 成功，21:02:20.041 记录连接，21:02:21.623 记录 `sendRequiredInfo`。SDK 另有 `ServerConfigService` 与 `GetGameMetaService` 的成功标记，这两项属于平台 SDK 日志。从某项服务名或调用时刻无法推导大厅连接的用途。

来源是 `%LOCALAPPDATA%/STOVE/Logs/StoveLauncher` 中的 `GameInstanceManager.log`、`StoveLauncher.log`、`Shared.log`，以及 `%LOCALAPPDATA%/STOVEPCSDK3/logs/STOVE_EPIC7` 中本次对应的两个 BaseSDK 日志。可从项目根目录用以下命令复核 SDK 调用。工具输出已知调用名、时间及调用范围内公开的区服标识。[核验程序](../../tools/inspect_stove_profile.py)

```powershell
$sdkDir = Join-Path $env:LOCALAPPDATA 'STOVEPCSDK3/logs/STOVE_EPIC7'
python -X utf8 tools/inspect_stove_profile.py "$sdkDir/BaseSDK_2026_11_30_639316387847480000.log" "$sdkDir/BaseSDK_2026_11_30_639316405400400000.log"
```

## 固定主程序怎样交付平台资料

在 1.0.1031.0 的主程序中，RVA `0x1CD860` 开始的函数引用 `world_id` 和 `character_no`。用 Ghidra 检查该函数，并用同一副本的 PE 导入表核对调用目标，确认了以下顺序。表中地址均相对于主程序映像基址。

| 调用点 RVA | 可复核的动作 |
|---|---|
| `0x1CDCE4`、`0x1CDCF2` | 构造临时 `StovePCGameProfile`，再将资料赋给目标对象。 |
| `0x1CDD0D` | 将刚赋值的同一对象地址作为参数传入跳板 `0x324657`。跳板经导入槽 `0x1A131C0` 转到 `BaseSDK.dll` 的 `Base_SetGameProfile`。 |
| `0x1CDD18` | 调用 SDK 的 `Result::IsSuccessful` 检查此次调用结果。 |

结合两次正常启动日志，已确认客户端在此向 STOVE 提交含区服标识的游戏资料。该调用的参数和日志均未给出游戏业务主机地址。区服值最初从哪里取得、客户端在哪里选定游戏业务地址，仍是两个待解的问题。

## 零售构建暴露了什么入口

1. **发行清单。** 安装版本 54 的 `arg_list` 是空数组。`execution` 声明加载器加游戏可执行文件。两次启动的 `ProcessRunner` 都将加载器参数记为单独的 `EpicSeven.exe`。第二次启动的 `getRunGameOptions` 明确记录 `empty options`。证据覆盖默认发布配置和这两次实际启动。
2. **游戏内区服界面。** 按 Cocos Studio 的 FlatBuffers 字段遍历构建 23 的 `wnd/login.csb`，共 239 个节点。`n_world_select` 中五个区域分别包含同编号的按钮与标签。标签默认文字依次为 Global、Asia、Korea、Europe 和 Japan。另有独立的 `n_world_select_zl` 布局。全布局唯一的 `TextField` 位于 `Layer/enter_id/textfield`，同一分支含提示 “Please enter the code to run the game.” 两个区服分支都没有文本输入控件。默认布局与运行时脚本可能有差异；该结构没有展示玩家键入自定义主机地址的路径。[Cocos Studio 字段定义](https://github.com/cocos2d/cocos2d-x/blob/cocos2d-x-3.17.2/cocos/editor-support/cocostudio/CSParseBinary_generated.h)
3. **实际游戏业务连接。** 既有采样提供 TCP 计数和时序，平台日志提供区服标识。两者没有共同的游戏业务请求标记。这台机器当前 DNS Client Operational 日志未启用，Sysmon Operational 日志不可用，无法通过这两个日志回溯本次游戏进程的域名选择。

## 完全独立运行的验收条件

需要分别验证两个问题。第一，在 STOVE 启动器退出、保留已安装游戏文件的条件下，使用发行清单所列的原有加载链，观察平台是否自动启动、是否提示登录或游戏在哪一步停下。下文记录了首次对照。

第二，当独立服务端已有可供原版客户端使用的接入路径时，由本地服务返回可辨认的测试资料，并在原版大厅或英雄列表验证相同内容。完整验收还应在缺少可复用平台会话、官方服务不可用的条件下成功复跑。现有本地英雄样本可提供对照。目前没有完成上述联调；STOVE 独立性、业务协议和自定义地址能力仍分别待验证。

## STOVE 退出后的实测

用户正常退出 STOVE。21:33:47 的启动前采样确认 `STOVE.exe`、`STOVEUpdater.exe`、原加载器和游戏主程序均未运行。加载器和主程序的 SHA-256 与版本副本一致。从原安装目录运行发行清单指定的加载器，将 `EpicSeven.exe` 作为唯一参数。本次对照只启动一次。

| 北京时间 | 结果 |
|---|---|
| 21:33:47.271 | Windows 创建原加载器进程 |
| 21:33:50.317 | 加载器创建游戏主进程，父 PID 与本轮加载器一致 |
| 21:33:50.894 | 游戏专属 SDK 日志进入 `Base_RestartAppIfNecessary`，随即记录 `IPC Connect Failed` 和 `Please run the game using the launcher.` |
| 21:33:51–53 | SDK 的部分平台网络诊断仍记录成功。21:33:53.595 退出启动检查，随后记录 `Base_UnInitialize`。本轮日志没有正常启动样本中的 `Base_Initialize`、`Base_GetUser` 或 `Base_SetGameProfile` 进入标记 |
| 21:34:00.441、21:34:01.178 | 采样分别首次看到游戏主程序、加载器已退出。加载器最终退出码为 0 |
| 21:35:02.441 | 75 秒观察结束。进程采样未见 STOVE 主程序或更新器自动启动；游戏资源补丁完成记录的写入时间仍为上一轮 21:02:23 |

用户看到 STOVE 的 UAC 管理员权限提示并选择同意，随后没有看到客户端。UAC 目标的具体进程未独立核验。采样间隔约 0.4 秒，不能排除极短的进程活动。进程、SDK 日志与界面三方面结果一致：原有加载链在启动器已退出时能创建游戏进程，但这次在平台启动检查阶段停止，未进入大厅。测试没有向独立业务服务发起联调。

可将上文复核命令的日志文件名换为 `BaseSDK_2026_11_30_639316424308920000.log`。工具还会输出本次两项启动器诊断。原始进程观测位于本地忽略目录 `local/stove-exited-20261130-213347/events.jsonl`。
