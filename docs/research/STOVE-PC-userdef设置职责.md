# userdef.xmb 用来做什么

2026-11-30 · STOVE PC 1.0.1031.0 · x64 · Ghidra 12.2

固定版游戏主程序将 `userdef.xmb` 与 Cocos 的 `cc.UserDefault` 对象关联起来。已经确认游戏代码通过这个对象存取语言和窗口设置。这个发现解释了启动初期读取文件的一项实际用途。已检查的调用没有证明文件提供业务主机地址，也没有覆盖脚本可能动态传入的全部键。[启动时的文件观测](STOVE-PC-首次业务连接前的文件读取.md)

## 怎样确认设置职责

在版本副本的主程序中先定位两个引用完整文件名的 x64 指令，再根据 PE 异常目录的函数范围，使用 Ghidra 做定向反汇编和反编译。下列位置是相对于本构建映像基址的 RVA，用于复核。

| 代码位置 | 检查结果 |
|---|---|
| `0x3888D0` | 同一函数引用 `userdef.xmb` 和 `userDefaultRoot`，负责取得共享设置对象。另一函数 `0x388F60` 也引用完整文件名 |
| `0xC6F020` | `cc.UserDefault:getInstance` 绑定调用上述函数，并将返回对象按 `cc.UserDefault` 类型交给脚本层 |
| `0x11EED0` | 将 `user.language` 直接传给返回对象的方法 |
| `0x141750` | 通过返回对象查询 `window.is_full_screen`，返回值传给下一次调用。同函数的 `device.max_fps` 走另一个函数，不能由此认定它也是这个存储的键 |
| `0x14F4F0` | 分别通过返回对象查询 `window.left`、`window.top`、`window.width`、`window.height`，调用中还传入默认值 |

这些键名来自可执行文件及其调用关系。没有从用户当前的 XMB 正文导出存储值。代码中存在查询路径也不能证明每个键在当前文件里都有显式设置，窗口查询本身支持默认值。

## 运行记录的边界

上一轮同 PID 的文件采样中，`userdef.xmb` 有 147 个打开事件、136 个读取事件。首次读于 22:02:15.299，末次读于 22:02:35.104。读取请求长度有 1,412、1,428、1,436 字节三种。本轮检查时文件大小为 1,540 字节，最后写入时间为 22:05:13。上轮采样只导出打开与读取事件，没有保留该文件在各时点的正文或写入事件。不能用读取长度差异给某项设置变更定时。

## 复核

工作副本位于 Git 忽略目录 `local/ghidra-stove-profile`。项目已导入固定版 EXE，脚本先检查其 SHA-256，再分析六个指定函数。用以下命令可从项目根目录重复核验，无需启动 STOVE 或游戏。脚本报告指令引用及直接调用；若追加本地输出目录参数，可在该目录生成六个函数的反编译文本，用于核对参数究竟传给哪个对象。[Ghidra 核验脚本](../../tools/UserDefaultReferences.java)

```powershell
$project = (Resolve-Path local/ghidra-stove-profile).Path
& F:/Software/ghidra/support/analyzeHeadless.bat $project E7UserDefault -process EpicSeven.exe -noanalysis -scriptPath (Resolve-Path tools).Path -postScript UserDefaultReferences.java
```

这条线索的优先级可以降低。下一项更有区分力的问题是 `world_id` 的直接引用在平台资料构造过程中承担什么职责，以及能否在同一条调用路径找到明确的地址选择证据。
