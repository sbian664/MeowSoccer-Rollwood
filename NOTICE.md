# 来源与发布范围

## 上游代码

[规则引擎和命令行复盘工具](engine/) 来自 meow-ai-arena 的 soccer-train 工作区。[回放室页面](viewer/index.html) 由其播放器改编，文件头保留了原许可。上游版权声明为 Copyright (c) 2026 meow-ai-arena contributors。许可全文见 [engine/LICENSE](engine/LICENSE)。

## 球员、权重与数据

- [MS9](player.cpp)、[可读版](src/MS9.cpp)和[历史对手](docs/history.md)来自本项目的研发版本。历史对手均为可独立运行的项目球员。
- [模型目录](models/)提供 MS9 的推理值、接应网的原始浮点参数与训练记录、[MS3 的四套终防权重](models/MS3-keeper.npz)。终防文件中的 `names` 分别为 ref16、partial16、ref48 和 partial48。
- [训练集](training/data/)来自本项目球员间的分叉模拟。仅保留训练接应网所需的四个分片。旧版先知训练保留目标计算、增强方法和合成自检。
- [示例回放](replays/)是本地新生成的 MS9 与 MS4 对局。内置样例也取自其中。公开天梯查询使用访问者主动提供的对局号。
- [报告](reports/)记录离线实验和程序指纹。历史对局原始输入、完整旧版训练档、账号配置及本地导出目录不在分发范围内。

## 许可范围

上游引擎和播放器沿用原有的 MIT 许可。项目自有代码、模型权重、训练数据和文档的对外许可尚待作者选定。
