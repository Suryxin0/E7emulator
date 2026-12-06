# STOVE 大厅关闭 TUN 后查看英雄

2026 年 12 月 6 日，STOVE 大号，执行官维德瑞。本机日常通过 VPN 的 TUN 模式连接游戏。用户负责游戏操作和开关 TUN。下列网络事件来自 Windows `Microsoft-Windows-NetworkProfile/Operational` 中名称匹配 Meta 的 10000（连接）、10001（断开）事件。关闭 TUN 时物理网卡仍启用。时间均为北京时间，截图时间取原始文件的最后写入时间。

| 时点 | 操作和画面 |
|---|---|
| 15:33:17 | 本轮游戏进程启动。用户正常进入大厅。 |
| 15:33:43.257 | Windows 记录 Meta 断开。用户随后首次打开英雄列表并选中执行官维德瑞。 |
| 15:34:05.248 | 维德瑞装备页出现中央等待图标。背景已显示 `Lv. Max/60`、战斗力 135,695、攻击力 3482、速度 234 和装备，与此前在线详情读数一致。距网卡事件约 22 秒。[图 3](evidence/20261206-stove-tun-hero-detail/vildred-wait.png) |
| 15:34:18.506 | 同一英雄页上覆盖“网络连接异常，请重新连接。”“点击重试”。距网卡事件约 35 秒。这两个时间差描述截图时刻，无法还原界面首次变化的精确时刻。[图 4](evidence/20261206-stove-tun-hero-detail/vildred-retry.png) |
| 15:43:15.084 至 15:43:40.210 | Meta 重新连接后又断开。按用户回报，本轮在恢复后返回大厅，再关闭 TUN。游戏 PID 与启动时间均和首次测试相同。 |
| 第二次断开后 | 用户在大厅静置约一分钟，随后打开列表停在默认英雄洁若米亚，两个阶段均报告未见等待图标和报错。随后在同一进程再次选中维德瑞。 |
| 15:50:29.469 | 图 5 显示维德瑞正常装备页，等级 `Lv. Max/60`、战斗力 135,695、攻击力 3482、速度 234，画面没有等待图标或弹窗。该截图比第二次断开晚约 6 分 49 秒。期间未观察到 Meta 重新连接记录。[图 5](evidence/20261206-stove-tun-hero-detail/vildred-reopened.png) |
| 图 5 之后 | 用户另行打开秘密商店，观察到加载图标及与第一次相同的报错弹窗。此项来自用户报告，缺少对应请求记录和截图。 |

按构建 23 的 `text/zhs/text.db` 检索，弹窗正文精确匹配 `game_connect_try`。`pre_retry` 和 `tab_to_retry` 的中文均为“点击重试”。弹窗文本没有给出失败操作、消息名或错误编号。

在第一次弹窗停留期间，15:39:56 至 15:40:01 的五次 TCP 快照均在游戏进程下看到端口 5443 的 Established 条目。此处仅记录套接字状态。上述时段没有逐请求收发观测，不能由此判断服务器成功返回过英雄数据，也不能把弹窗归因于某个端口。

两次选择都已画出正确的英雄详情，只有第一次观察到弹窗。第二次是在同一进程中重新联网、返回大厅后复访，可能复用了先前取得的角色状态。首次取得的时刻、数据位于内存还是磁盘，以及两次网络状态的具体差别，仍未确定。秘密商店的对照说明本次英雄页能够显示时，尝试其他操作仍可能遇到网络错误。关服后的独立启动和原版读取本地存档仍须分别验收。

本项目用一个本地接口提供当前样本账号的英雄资料，再按编号查看已取得的结果。`GET /heroes` 采用项目自己的 HTTP/JSON 约定，和原版协议的对应关系待核验。[本地服务复核步骤](../../README.md#本地测试账号的英雄等级)

## 退出后复核原版点击时间

STOVE 客户端在 `%LOCALAPPDATA%/epicseven/.sentry-native` 的本轮 `.run` 目录留有两份本机诊断文件。一份含 20 条 MessagePack 记录，另一份为空。将 UI 事件中的 UTC 时间转换为北京时间，与前述 Windows 网卡断开事件及截图文件写入时刻对齐。下列按钮名来自原版诊断，其中没有角色编号、英雄等级或服务器响应。[本轮筛选结果](evidence/20261206-stove-tun-hero-detail/ui-events.json) · [时间标记读取器](../../tools/inspect_hero_ui_events.py)

| 北京时间 | 界面记录 | 与实测的关系 |
|---|---|---|
| 15:33:47.604 | 大厅快捷菜单点击 `btn_unit_detail` | 第一次 Meta 断开后 **4.347 秒**进入英雄入口。图 3 写入时已显示维德瑞。第一次选中他的精确时间仍未知。 |
| 15:43:25.137 | 英雄界面的快捷菜单点击 `btn_scene_lobby` | 位于 Meta 恢复和再次断开之间，与用户报告的返回大厅一致。 |
| 15:46:55.356 | 大厅快捷菜单再次点击 `btn_unit_detail` | 第二次 Meta 断开后 **195.146 秒**才进入英雄入口。此轮默认显示洁若米亚。 |
| 15:49:57.942 和 15:49:58.025 | 英雄列表记录两次 `btn_empty`，相隔 82 毫秒 | 日志没有给出选中对象。用户报告选了维德瑞，图 5 比后一条标记晚 **31.444 秒**写入，详情正常显示。 |
| 16:06:13.593 | `app.exit` | 此进程记录的应用退出时刻。 |

以后进行在线启动对照，可以用原版点击事件划分“打开英雄列表之前”和“点击之后”的时段。诊断文件只记录了部分 UI 操作。秘密商店的错误和维德瑞等级仍以用户观察或截图为据。

## 退出后按配置索引核对英雄片段

前面的经验核对是在整个文件字节流中寻找能解析的 JSON。为区分当前记录与旧数据，本次从两份明文 PLPcK v1 设置库的哈希索引出发，遍历全部 2,048 个槽位及后续链指针。逐条校验记录类型、键值长度、文件边界、重复键和区间重叠，再将目标角色编号的偏移与索引、记录及值的区间分别比较。Steam 本机配置和同一个编号同时出现在索引内外的合成样本也用来复核读取器。[四份文件的指纹、计数与偏移](evidence/20261206-stove-tun-hero-detail/after-exit-index.json) · [索引核对工具](../../tools/inspect_cached_team_exp.py) · [外部 PLPcK 链指针格式参照](https://github.com/NineS11942/ChaosZero-Toolkit/blob/46498080aaac67b633ffbc2cf7fd90b1e102f37f/py/unpack_data.py#L222)

| 退出后的本机文件 | 当前索引可达记录 | 与本轮英雄资料有关的读数 |
|---|---:|---|
| STOVE `config.db` | 413 | 三处带引号的 `c2007` 和两处带引号的 `c1079` 全在索引和全部可达记录之外。所有可达记录值中，按不要求引号的 UTF-8 编号检索，两名英雄仍均为 0 次。 |
| STOVE `keep_config.db` | 55 | 索引内可读到详情页模式 `Equip`，与装备页截图相符；两名英雄编号均未在记录值中命中。 |
| Steam `config.db` / `keep_config.db` | 30 / 6 | 两名英雄编号均未命中。Steam 的详情页模式读数为 `Growth`，仅用于独立核对解析方法。 |

维德瑞的三处经验及装备片段仍能说明此文件曾容纳与大号角色匹配的战斗数据。在退出后的文件里，正常沿当前索引取值到不了这三处。此前的分阶段采样只保存文件指纹和片段读数，没有各阶段的完整文件，所以不能把这次的索引状态倒推到进程仍在运行时。

另查了本次进程启动到退出之间 `temp/inet` 中修改过的四个 `.c0` 文件。按文件头给出的偏移读取正文，分别出现 WebP、PNG、ID3 和 JPEG 的格式标记。至此没有找到可用作大号持有名单的落盘文件。下一步优先查正常启动时账号持有数据进入客户端的环节，以本次取得的英雄入口点击时间作分界。原版从本地读取 59/60、58/60 仍待验证。

```powershell
python -B -X utf8 tools/inspect_cached_team_exp.py F:/Software/STOVE/Games/EpicSeven/config.db c2007 c1079 --check-index
python -B -X utf8 tools/inspect_cached_team_exp.py F:/Software/STOVE/Games/EpicSeven/keep_config.db c2007 c1079 --check-index
```

点击时间读取器接受这次运行对应的单个 `.run` 目录，优先使用 Python 的 `msgpack` 包，本机也已用 pip 自带的 MessagePack 读取器复跑。`ui-events.json` 仅归档已核实的按钮、场景和退出标记，未复制原始诊断文件。

## 首次英雄入口前的 SDK 与启动器日志

12 月 6 日这次 STOVE 大号运行从 15:33:17 开始。游戏本机诊断在 15:33:45.300 记录大厅快捷菜单点击，15:33:47.604 记录首次英雄入口点击。区服调用更早，BaseSDK 在 15:33:21.152 开始的 `Base_SetGameProfile` 中记录了 `world_eu`。此前另一轮启动记录的 `world_asia` 不能用来标记本轮。

以游戏启动为起点，首次英雄入口点击为截止，在本轮 BaseSDK 及启动器的 GameInstanceManager、StoveLauncher、Api、Shared 五份日志里核对了 224 条带时间戳的记录，另检查了归属于这些记录的 9 行续行。SDK 时间从 UTC 换算到北京时间，启动器使用本地时间。英雄编号、两个样本数值及所列名单相关关键字均为零命中。日志能标记平台初始化、区服调用和 UI 时点，但不能确认客户端何时收到角色列表。正文仅对照指定的文本标记；未归档账户、会话内容或原始平台日志。[本轮窗口和逐文件计数](evidence/20261206-stove-tun-hero-detail/before-first-hero-entry.json)

后续优先用新的本地进程检查大厅所需的最少持有数据，并维持“维德瑞 59/60、58/60，洁若米亚 Max/60”的双英雄对照。核对原版表现时，只有同一运行中能把角色编号、等级和界面对应到本地输入的结果，才计入原版联调验收。

## 在打开英雄列表之前观察酒馆角色

构建 23 的两个 Windows 安装各有 100,363 条 SSRA 资源路径。按常见 Lua 源码及字节码扩展名 `.lua`、`.luac`、`.ljbc`、`.luajit` 查找均为零。两边都装有 18,742,218 字节的 `bin64/game.bin`，SHA-256 均为 `465ee528a7bdccc46f76b63f5a6c109dae8aab37ee5d86dc8d3dd01c45be94a5`。清单里的 32 位对应文件位于未安装分块。64 位包及同目录方法清单均未直接出现 ASCII 名称 `AccountData`、`addUnitsByUnitInfos`、`updateUnitSummaryData` 或 `UnitDetailEquip`。这项检索无法定位当前脚本的调用位置。

旧版普通酒馆从账号队伍取最多四个角色，按每个实例的模型显示桌边人物。绘制人物信息时读取实例的等级和上限；点击桌边人物会显示该位置的信息。自定义大厅走另一分支。在两份构建 23 资源中，`wnd/lobby.csb` 的 SHA-256 均为 `d61fdb5e174037a2046cffedbecd41fc9d1969b0284e9d09a44fc7cc497f0a09`。布局树包含 `Layer/n_zoomout/n_char1/info1` 至第 4 个对应席位；第一席下有 `name` 和 `n_lv`，后者含 `max` 和 `n_lv_num/l1`。如果本次普通酒馆在进入英雄页前能显示姓名和等级，即可确认该席位的这两项数据最迟在此时已可用。完整持有名单的创建时刻仍需其他证据。[旧版酒馆队伍](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/479.lua#L1481-L1504) · [点选桌边人物](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/479.lua#L2116-L2143) · [等级读数](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/479.lua#L2165-L2189)

STOVE 大号上一轮的 Sentry `__sentry-event` 在北京时间 16:06:08.295 最后写入，SHA-256 为 `6b428c6807661104393cee3088d4c49eab87c14b79d3498691303fa71e766e93`。其中 `scene.current=lobby`、`net.last_query_cmd=lobby_update`；同一运行的点击记录稍后在 16:06:13.593 记录应用退出。该快照比英雄入口晚了半小时，无法回溯首次进入大厅时的命令。

为采下次启动，在打开 STOVE 游戏前运行以下命令。采样器忽略启动时已存在的诊断目录，识别新的 `EpicSeven.exe` 运行，记录这两个字段的变化及本机读取时间。首次读到 `unit_ui` 后继续观察 10 秒；默认等待启动 30 分钟，识别到游戏后最多观察 10 分钟。一条命令名称只表示采到的最近命令，单独不足以确定命令返回了哪些英雄。文件的更新频率和 100 毫秒读取间隔都可能造成遗漏。采样文件里的新运行目录名可用于复核原版点击时间。[只读采样器](../../tools/observe_hero_startup.py)

```powershell
python -B -X utf8 tools/observe_hero_startup.py local/hero-startup-run01.jsonl
```

### 17:35 正常启动与首次英雄入口实测

12 月 6 日用户使用 STOVE 大号进入酒馆，点击桌边英雄后未见反应。随后打开英雄列表，默认选中洁若米亚，显示 `Lv.Max/60`。两份构建 23 的酒馆布局各有 228 个节点，四个角色席位各含一个 `btn_char1` 至 `btn_char4` 对应的 Button 节点。本轮采样窗口内，原版点击日志有 4 条，分别为好友结算界面的确认、两条快捷菜单按钮记录和英雄入口，其中没有席位按钮记录。日志并不覆盖全部鼠标输入，点击未触发可见反馈的具体原因仍未知。[采样及实机观察](evidence/20261206-stove-main-hero-load/startup-and-first-selection.json)

| 北京时间 | 观测来源 | 读数 |
|---|---|---|
| 17:35:51.707 | 诊断文件首次识别本次 STOVE 运行 | 场景和最近命令均为空 |
| 17:36:02.258 | 采样器首次读到大厅 | `lobby_update`，随后依次读到 `save_config_datas`、`update_account_growth_index_score` |
| 17:36:41.477 | 客户端点击事件 | 大厅快捷菜单的 `btn_unit_detail` |
| 17:36:42.144 | 采样器首次读到英雄场景 `unit_ui` | 最近命令 `get_contents_data`，距点击约 0.667 秒 |
| 17:36:42.648 | 采样器仍在英雄场景 | 最近命令 `market_episode_integrated`，距点击约 1.171 秒 |

17:36:52.190 采样结束。上表的两段时间差是按钮事件到诊断文件读数之差，不能用于推算请求耗时或等级首次绘制时间。稍后读取的 `config.db` 在文件系统中的修改时间为 17:36:03.588；其中仍有 374 个实例等级键。洁若米亚和执行官维德瑞各对应一条 60 级摘要，两者在本次启动前的已归档样本中也是 60 级。仅凭两个相同等级无法判定界面是否使用了磁盘摘要。[本轮文件读数](evidence/20261206-stove-main-hero-load/startup-and-first-selection.json) · [较早的等级摘要](evidence/20261206-stove-main-hero-load/instance-levels.json)

在 2023 年脚本中，创建英雄详情时会逐一初始化装备、成长、资料和故事页签。故事页签创建时检查支线进度，缺少进度时才发出 `get_contents_data`；历史响应处理函数更新支线进度和开放日程。这提供了一个即使没有主动点故事页也会出现该命令的解释。构建 23 的快照仅记录最近命令名称，不能把这两条命令指认为持有名单来源。后续优先验证进入大厅前账号资料中的持有实例如何供列表使用。[详情初始化](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/345.lua#L617-L631) · [故事页签初始化](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/805.lua#L3-L23) · [历史内容查询](https://github.com/teslabyte/Epic_Seven_LuaJit/blob/d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6/luajit-decoded/game/46.lua#L446-L470)

### 19:07 直接比较进大厅前后的英雄等级缓存

用户用 STOVE 大号正常启动并确认已到大厅。启动前，采样器从 `config.db` 的有效索引取得 374 个英雄实例的等级。用原有战斗片段中的实例编号找到执行官维德瑞和洁若米亚，两者均为 60 级。采样器逐次比较文件字节，每次观察到内容变化时，重新按完整实例编号比较所有索引等级。工具只读游戏文件。[采样器](../../tools/observe_hero_startup.py) · [本轮时间和逐项比较结果](evidence/20261206-stove-main-hero-load/startup-level-cache.json)

| 北京时间 | 实测 |
|---|---|
| 19:07:14.912 | 游戏进程启动。 |
| 19:07:18.530 | 平台 SDK 开始提交本次区服资料，调用内记录 `world_eu`。 |
| 19:07:20 | 构建 23 资源检查完成，本次下载 0 个文件。 |
| 19:07:24.626 | 采到 `config.db` 的文件指纹变化。与启动前相比，等级记录新增 0、删除 0、改级 0。 |
| 19:07:25.030 | 首次采到大厅场景和 `lobby_update`。随后依次采到 `save_config_datas` 与 `update_account_growth_index_score`。 |
| 19:07:35.099 | 采样正常结束。大厅标记后约 10 秒内未采到新的文件内容变化，两类读取错误均为 0。 |

文件内容变化和首次读到大厅标记相隔 0.403 秒，两者都是采样器的读取时刻。两份文件里的全部实例编号和对应等级逐条相同。客户端是否读回既有等级、写回相同值，以及内存中何时取得名单，仍需独立验证。复核时在临时副本上将维德瑞的索引等级从 60 改为 59，采样器报告恰好一个实例改级，洁若米亚仍为 60。

需要重做这一对照时，可在启动 STOVE 游戏前执行以下命令，进大厅后停留约 15 秒。输出路径须为新的 JSONL 文件。

```powershell
python -B -X utf8 tools/observe_hero_startup.py local/startup-levels-repeat.jsonl --config-db F:/Software/STOVE/Games/EpicSeven/config.db --stop-scene lobby
```
