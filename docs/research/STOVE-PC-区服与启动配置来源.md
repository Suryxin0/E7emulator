# 区服选择、资源下载与游戏会话

2026-11-30 · STOVE PC 主程序 1.0.1031.0 · SSRA 格式 4 · 资源构建 23

## 找到了两个来源，游戏会话仍有缺口

| 问题 | 本轮证据 | 能够得出的结论 |
|---|---|---|
| 登录界面怎样表示区服？ | 在本机实际安装的分块中读到 `wnd/login.csb`。解压后的 81,328 字节包含 `btn_select_server`、`label_selected_server`、`btn_world_1` 至 `btn_world_5`，以及五个具名区服标签 | 这个构建随包提供了区服选择界面。资源能说明界面有什么选项，无法单独确定当前选项、默认顺序或有哪些区服在线 |
| 本地有哪些下载配置？ | 清单内唯一的 `.ini` 条目为 `ini/resource.ini`。实际内容有 `rescdn` 和 `global=0` 两项，前者指向 Smilegate 的更新 CDN。上一轮另在启动器的安装清单见到分发地址 | 已定位一处随游戏资源交付的下载配置。是否在本次启动使用该值、是否存在覆盖值，以及 `global` 的具体语义均未验证 |
| 平台身份和游戏会话怎样关联？ | 固定副本中，EpicSeven.exe 的 BaseSDK 导入项包含 `Base_Initialize`、`Base_GetUser`、`Base_SetGameProfile`。正常再启动时游戏进程确实建立了连接 | 能证实主程序具有访问 STOVE 平台用户信息的集成依赖。尚未验证这些函数在特定启动阶段的调用，也没有识别把选中区服映射到游戏业务服务的实际配置或交互 |

## 五个区服的独立交叉核对

官网战绩页在公开页面数据中提供了下列 `serverName/serverValue` 对。表中本机标签来自解压后的登录布局，按名称含义配对。网页使用的值不能直接当成游戏网络字段。布局内的按钮编号与标签之间的顺序未验证。[Epic Seven 官方战绩页](https://epic7.onstove.com/en/gg/)

| 官网名称 | 官网标识 | 本机登录布局标签 |
|---|---|---|
| Korea | `world_kor` | `kor_server` |
| Asia | `world_asia` | `asia_server` |
| Global | `world_global` | `global_server` |
| Europe | `world_eu` | `europe_server` |
| Japan | `world_jpn` | `jpn_server` |

主程序中也存在可读的 `world_kor` 和 `world_id` 字符串。它们既不能证明当前账号所在区服，也不能证明消息格式。在原安装的 `config.db`、`keep_config.db`、`userdef.xmb` 三个文件中，只检查了上述五个公开标识的 ASCII 和 UTF-16LE 字面量，均未命中。没有据此排除其他编码、数值 ID 或其他存储位置。

## 如何核验资源本身

从版本副本读取 `manifest.ssra`，其 SHA-256 为 `38c210d7abe903db101caf1e297775c9b09b43abde805ab05ca00f72bbaa550d`。本构建清单中有 177 个分块名称和 100,363 条互异的资源路径。109 个分块实际安装，对应 97,957 条资源路径；另外 2,406 条位于本机没有的分块。这个构建可以正常进入大厅，未安装分块本身不能作为安装失败的判据。

核验程序检查分块大小、资源记录的名称偏移和分块边界，从固定副本读取六个指定条目，并核对解压后的长度。检查正文排除了几个由文件名引起的误判：

- `sound/startup.yml` 实际含音频表字段，`gamepad_path_map/hero_config_dedication.json` 实际含手柄焦点配置。
- `server/res/db/background_sub_5.tsv` 的列包括背景图集、图层、坐标和缩放。路径中的 `server` 没有给出业务服务地址。
- `bin64/game64_bin.txt` 的具名分段是 `BattleLogic` 和 `UNIT`。它可以作为今后调查战斗职责的线索，本轮不能用它判断战斗结算在哪一端。

在项目根目录使用已安装的 Python 3.14 即可复核。工具将结果写到标准输出，只读取清单及六个选定资源。[核验程序](../../tools/inspect_startup_resources.py) · [本次输出](STOVE-PC-启动资源核验.json)

```powershell
python tools/inspect_startup_resources.py local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/game/gameres
```

## 接下来需要验证什么

后续核对游戏专属 BaseSDK 日志后，已将区服标识定位到两次启动中的 `Base_SetGameProfile` 调用，并还原登录布局中的五个区服按钮。业务连接如何选择目的地仍待核验。[下轮启动证据](STOVE-PC-平台依赖与区服交接.md)

复查 21:02 的正常再启动。产品专属安装日志 `InstallerStable_STOVE_EPIC7_2026-11-30.log` 在北京时间 21:02:15–21:02:29 有 21 行，逐行检查均未出现上述五个官网区服标识或 `world_id`、`selected_server`、`game_session`。这里检索的是具体字面量。本次归档的启动采样只包含进程事件、四个安装或资源文件的写入时间和按进程汇总的 TCP 计数。现有时间线可以定位资源检查，无法定位官方区服与业务会话关联的时刻。

准备阶段曾把“区服配置”和“业务服务器入口”放在同一个问题里。现在可以把缺口缩小到：原版客户端取得平台用户信息并确定官方区服后，业务服务选择是在什么阶段完成，有什么产品支持的配置或诊断证据可独立核验？

优先使用正常启动的产品诊断资料或官方集成说明对齐这个交接点。区服按钮、更新 CDN 和公开战绩页都不足以证明零售客户端支持自定义后端。在取得更强证据前，可以继续使用静态资产验证数据模型；应将原版客户端联调状态明确记为“未验证”。
