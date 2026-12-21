# MeowArena 2v2 足球 AI

**进了这一球，最后一攻归谁？** 两名球员各自读入相同局面的不同视角，计算整队的动作，再各自执行其中一份。MS9 会在抢攻、保球和终场防守间切换。最后一脚还没踢出时，无球人就能改变下一次射门的角度。

[MS0 到 MS9](docs/history.md) 按研究进展编号。MS 是 Milestone 的缩写。想改球员就读 [MS9 可读版](src/MS9.cpp)，想重训接应网就从 [MS8 基座](src/MS8.cpp) 开始。

| 想做什么 | 从这里开始 |
|---|---|
| 看一场球 | 打开 [回放室](viewer/index.html)，内置 MS9 对 MS4 的先手局。拖入 [后手局](replays/MS9-vs-MS4-B-first.txt) 可看同一种子交换开球权后的变化 |
| 编译参赛版 | [player.cpp](player.cpp) 是 MS9 的原始单文件，全部推理权重内嵌 |
| 看战术 | 对照[进攻与防守价值表](docs/strategy.md)、[场地正则交互图](docs/field.html)和[接应网系数](docs/training.md#接应网的真实权重) |
| 看懂它 | 从 [MS9 的主循环](src/MS9.cpp#L9294) 读起，配合[球员与博弈](docs/strategy.md) |
| 动手改球员 | [训练与采样](docs/training.md) 演示如何改变传球飞行期间的无球跑位 |
| 重建参赛版 | [裁剪、压缩与复验](docs/build.md) 解释如何在 262,144 字符内装下推理逻辑与权重 |
| 回看演进 | [十个里程碑与三次取舍](docs/history.md) 记录了哪些局部提升没能换来更多胜场 |

本地用浏览器打开 `docs/field.html`，可以拖动接球点和队友、切换余时。在线阅读可直接看[场地图和实例](docs/strategy.md#场地正则)。

## 先跑起来

在目录根执行。基本检查和回放只依赖 Python 3.10 以上的标准库。编译需要 UTF-8 环境和 C++17 编译器。

```sh
python3 tools/check.py
mkdir -p build
c++ -std=c++17 -O2 -Iengine player.cpp -o build/player
python3 tools/play.py
```

`build/player` 按比赛协议从标准输入逐步接收局面。`tools/play.py` 会直接编译两队源码，用四个独立进程跑完同种子的两种开球顺序。在 `build/games/` 下查看 TXT、逐步 CPU 时间 CSV 和故障汇总。更换双方可以运行 `python3 tools/play.py src/MS9.cpp opponents/MS1.cpp --seed 100 --pairs 3`。只选可信的本地源码。

## 看球与复盘

```sh
python3 viewer/serve.py --open
python3 engine/replay.py info replays/MS9-vs-MS4-A-first.txt
python3 engine/replay.py verify replays/MS9-vs-MS4-B-first.txt
```

本机服务监听 [127.0.0.1 端口 8713](http://127.0.0.1:8713/)。直接打开 HTML 也能离线播放和导入多场 TXT 或 TXT.GZ。手动查询公开对局号时才向天梯回放接口请求，支持粘贴含 `m_` 对局号的网站分享文字。接口可用性取决于站点。

macOS 服务额外支持源码对打、选先手、改导出目录和配对改名。需要命令行开发工具和 `sandbox-exec`。默认保存到 `viewer/matches/`，导出偏好独立存放在 `~/Library/Application Support/MeowSoccer/`。Linux 上可用命令行对打，需要可读的 `/proc/<pid>/schedstat`。

## 两种复现

```sh
python3 -m pip install -r requirements.txt
python3 training/export.py
python3 codec/pack.py
python3 tools/compare.py --base build/MS9-full.cpp
```

导出脚本把[接应网权重](models/MS9-support.npz)装入 MS8，得到裁剪前的 MS9。裁剪和打包后，脚本会逐字节比对原始参赛文件。导出和压缩只需 NumPy。重训时另需 PyTorch，按[训练说明](docs/training.md)从 11,894 个决策点开始。重训覆盖接应网，主干及防守沿用已有权重。不同设备上的优化轨迹可能不同。

所有生成文件默认写入 `build/`。检验原样快照的 `tools/check.py` 会核对 [SHA256SUMS](SHA256SUMS)，自行修改文件后应改用针对性复验。上游许可、权重来源与发布范围见 [NOTICE.md](NOTICE.md)。
