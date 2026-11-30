# 已观察主机名在本地出现在哪里

2026-11-30 · STOVE PC 1.0.1031.0 · 资源构建 23

上轮已把返回大厅窗口的收发活动归到 `epic7-sc` 和 `live-a-star-epic`，也把周期性活动归到 `live-a-gate-epic`。本轮查找这些地址首次可能来自哪一层。能定位到平台和资源下载地址出现的本地文件；三个业务候选主机的选择来源仍未确定。[返回大厅对照](STOVE-PC-返回大厅主机对照.md)

| 在哪里观察到 | 实际内容 | 支持的结论 |
|---|---|---|
| 当前安装的 `gameres/patch-meta.json` | 北京时间 21:45:30，`events_tail` 中的 `server-env` 与 `layout` 都在 `name` 字段记录了指向 `epic-down.game.playstove.com` 的 URL。本次顶层 `head_url`、`manifest_url` 和 `chunks_url` 均为空 | 正常启动的补丁诊断明确使用了这个域名记录资源环境及布局。四份临时媒体缓存的 URL 也指向它。该日志没有说明业务主机由谁下发 |
| 固定版本 `BaseSDK.dll` 及游戏专属 SDK 日志 | 程序文件中有 `api.onstove.com` 与 `static-resource.onstove.com`，检查的 7 份当日 BaseSDK 日志中均能找到这两个完整域名 | 平台域名同时有随包文本和运行日志证据 |
| 固定版本分发清单与资源 INI | `GameManifest_STOVE_EPIC7.upf` 含 `epic7pc-dl.game.onstove.com`；`ini/resource.ini` 含 `update.cdn.smilegate.com` | 两个配置各有明确的本地来源。仅凭字符串不能确认本次具体连接使用了哪个配置值 |
| 固定版本的竞技场数据 | `world_asia` 出现在 `pvp_rta_bot_character_npc_pool.db` 的 `server` 列（8 行）、`pvp_rta_fame.db` 的 `user_server` 列（4 行），以及简体中文文本表 | 在能按列定位的两张表里，区服标识是玩法记录字段。这些命中没有提供从区服到业务地址的映射 |
| 固定版本 `EpicSeven.exe` | 搜到一次 ASCII 的 `game.playstove.com` 后缀。它位于一条 `Target Server:` 诊断字符串中，完整主机与前述三个均不同 | 后缀命中无法证明当前大厅地址写死在主程序里 |

## 检索覆盖

使用已校验的版本副本，检查 25 个 EXE、DLL、XEM 文件和 5 个 JSON、UPF 元数据文件。SSRA 清单按 `.bin`、`.db`、`.dat`、`.json`、`.txt`、`.tsv`、`.ini`、`.yml`、`.opt`、`.work` 选出 1,400 条路径。其中 1,274 个资源在副本中可读，126 个位于未安装分块。可读资源中的 1,053 张 DB 包括 1,036 张按本构建表格式解码的表、14 个文本表集合和 3 个明文 PLPcK 文件。工具在外层解包后搜索全部候选，并对可识别的编码表额外搜索解码正文。

检索使用不区分 ASCII 大小写的完整域名、主机名前缀及域后缀，同时检查 ASCII 和 UTF-16LE。三个业务候选域名、各自前缀以及同样观察到的 `epic7-qa-sc`、`ak-live-version` 均未在本轮固定版本候选中命中。64 位运行包 `bin64/game.bin` 仅检查了外层解包后的字面量，其内部格式未解析。32 位运行包 `bin/game.bin` 位于未安装分块。动态构造、其他表示形式、其他未检查资源及运行时获得的值仍可能解释现有连接。

另外检查了当前安装的 `config.db`、`keep_config.db`、`userdef.xmb`、`combinedata_manifest/cacheii.db` 和补丁诊断。前两份设置库按文件内条目边界分别走过 129 和 8 项，两者都未命中上述业务地址。`userdef.xmb` 仅检查了原始字节。`cacheii.db` 的 `installed_info` 包含文件名、长度、哈希三列，共 24 行。启动器当前的六份相关日志及当日 58 份带日期的归档日志也未命中这几个完整业务域名。日志范围以本轮读取时点为准。

## 版本信息入口与资源下载路径

同一次 22:02 启动留下了两种区服记录。游戏 SDK 在 22:02:17.943 的 `Base_SetGameProfile` 调用内记录 `world_asia`。22:02:18 的补丁诊断把资源环境记为 `epic-down.game.playstove.com/Live/world_kor`，布局记为该路径下的 `pack-23-r4282/main`。当前安装和版本副本中的 `manifest.ssra.etag` 都指向这个布局下的 `manifest.ssra`。本次补丁计划和下载量均为零。可据此将这条路径归到资源清单，不能用路径里的 `world_kor` 推断账号区服或大厅地址。

对主程序 1.0.1031.0 的定向反汇编定位到一个版本信息配置读取点。以下均为 RVA。

| 位置 | 观察 |
|---|---|
| 函数 `0x141D20` | 同一函数引用 `async_load_remote_environment`、`verinfo.status` 和 `stove.environment`。在 `0x141E44` 将 `verinfo.api` 作为参数，`0x141E4F` 发起调用，随后检查结果。空值分支使用 `verinfo.error` 和错误文字 `verinfo api is empty`。 |
| 函数 `0x137CD0` | 同一函数包含版本数据解析错误文字，并引用 `verinfo.error` 和 `verinfo.data`。下文的回调核验补充了它与远程环境加载函数的静态关系。 |
| 主程序内置启动资源 | PE 资源项中找到包含 341 个条目的启动包，其中 `pre/bin64/init.bin` 为 374,742 字节。展开启动包各条目后检索 `verinfo.api`、`ak-live-version` 的完整主机名和三个业务候选的完整主机名，ASCII 与 UTF-16LE 均未命中。该检查没有解释 `init.bin` 的内部结构。 |

`verinfo.api` 是程序实际查询的键。现有证据还不能把它的值对应到某个主机，也不能证明玩家可以设置它。客户端所使用的版本信息地址、版本响应是否提供游戏业务地址，是后续要分别验证的问题。[同一进程的启动时序](STOVE-PC-首次业务连接前的文件读取.md)

### 配置读取与版本结果回调

`0x141E44` 处的查询传入键名和空字符串作为默认值。包装函数 `0x3F81A0` 进入 `0x450200`，后者调用 `0x449F90` 按键查值。查到时取查询结果，查不到时复制调用方的默认值。这解释了为什么启动函数随后要检查结果长度。读取点本身没有给出备用服务器地址。

在同一个远程环境加载函数内，`0x142558` 处取虚函数表地址，下一条指令将其存入回调对象。表内第三项指向 `0x13E100`，该入口整理参数后在 `0x13E10A` 直接跳到版本数据处理函数 `0x137CD0`。处理函数的一条分支在 `0x138362` 将字符串按 `verinfo.data` 写入，与读取端共用同一进程内的配置对象访问函数 `0x450310`。这条静态链能区分版本信息的输入和结果。它没有给出这次会话的响应正文。

在当日 8 份游戏专属 SDK 日志、当前启动器日志目录下 68 份 `.log` 文件，以及当前安装的两份设置库、`userdef.xmb` 和两份补丁记录中，按 ASCII 和 UTF-16LE 检索 `verinfo.api`、`[app] verinfo url`、`verinfo.data`、`verinfo api is empty`、`async_load_remote_environment` 均未命中。对主程序 `.text` 中以位移结尾的 RIP 相对寻址做定向检索，两个键名字面量各找到上述一处引用，全映像未找到指向它们开头的 64 位绝对指针。此范围不涵盖运行时生成的键或间接配置装载。`verinfo.api` 的初始写入来源和实际值仍待核验。

### 启动脚本如何把配置交给原生程序

在同一主程序版本里，启动函数 `0x153BC0` 对 `bin64/init.bin` 进行读取和长度检查，按结果记录成功或失败，并在 `0x153E7C` 清理这次读取的缓冲区。这段调用不能证明它执行了刚读取的脚本。稍后该函数在 `0x15494E` 调用注册函数，随后在 `0x154A5E` 传入 `application_start_contents`。这些是同一条启动代码路径上的静态顺序。

注册函数在 `0x181E1E` 取名称与函数指针表，并把该表和 `_G` 交给注册例程。表中有两个与版本信息相关的独立入口。

| 脚本接口名 | 静态调用关系 |
|---|---|
| `load_env` | 对应 `0x17A8F0`。按传入的资源名称读取内容，检查非空，再将内容交给 `0x450A60`。后者解析一批条目并逐项调用 `0x451AB0`。其多个分支把条目键和值交给 `0x452F80`，与写入 `verinfo.data` 的路径共用配置写入例程。键在输入内容中，因此无需在调用者指令里逐个引用键名字面量。 |
| `async_load_remote_environment` | 对应包装函数 `0x173CC0`，在 `0x173CF0` 调用读取 `verinfo.api` 的 `0x141D20`。 |

这说明脚本层具备从具名资源向同一配置对象批量写入的路径。注册两个接口本身不能证明零售启动调用了 `load_env`，也不能推断它先于版本查询。现有记录没有给出传入的资源名或其中的 `verinfo.api` 条目。区分下一步证据时，应寻找实际启动内容的调用点或具名输入资源。

### 启动包格式与启动事件

对照内置启动包中的 `pre/bin64/init.bin`（374,742 字节）和 SSRA 构建 23 中的 `bin64/game.bin`（18,742,218 字节），两者的前六字节相同。主程序在 `0x181C16` 取相同标记，在 `0x181C2A` 连同标记长度 6 传给虚方法。Windows RTTI 确认 `cocos2d::LuaStack` 主虚表的对应方法位于 `0xC4E0D0`。调用签名与公开 Cocos2d-x 的 Lua 脚本加载配置一致。本轮识别了外层标记，尚未解析内层脚本指令。[Cocos2d-x LuaStack 接口](https://github.com/cocos2d/cocos2d-x/blob/cocos2d-x-3.17.2/cocos/scripting/lua-bindings/manual/CCLuaStack.h#L306)

另对照了 `application_start_contents` 的用途。在 `0x154A5E` 传入名称后，`0x3E3770` 调用 `0x607530` 构造对象，再将对象交给 `0x3E3800`。构造函数设置的虚表由 RTTI 标为 `cocos2d::EventCustom`。因此该处的名称标识一个自定义事件；从这条原生调用不能确定哪个脚本接收了它，也不能将它计为执行 `load_env`。

两个资源中都未找到 `load_env`、`application_start_contents`、`async_load_remote_environment`、`verinfo.api` 的 ASCII 或 UTF-16LE 字面量。随包的 `game64_bin.txt` 仅列出 `BattleLogic` 和 `UNIT` 两段。以上产物均未给出 `load_env` 在本次零售启动时的调用记录或参数，不能据未命中判定启动流程没有调用它。

## 复跑

从项目根目录运行。输出中的 `additional[n]` 对应命令中从 0 开始的附加文件序号；`table/` 前缀表示命中解码后的表正文。当前安装的设置与诊断文件会随之后的启动变化。[来源核验工具](../../tools/inspect_host_sources.py)

```powershell
$snapshot = 'local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23'
$live = 'F:/Software/Games/EpicSeven'
$extra = @('config.db','keep_config.db','userdef.xmb','combinedata_manifest/cacheii.db','gameres/patch-meta.json') | ForEach-Object { Join-Path $live $_ }
python -B -X utf8 tools/inspect_host_sources.py $snapshot @extra
```

首次连接前的文件读取已经与进程时间线对齐。接下来优先查明 `verinfo.api` 在启动过程中从哪里取得值，再判断版本数据里是否包含业务地址。要认定地址来源，需要把配置值或产品诊断与实际选中的目的地对应起来。[启动文件对照](STOVE-PC-首次业务连接前的文件读取.md)
