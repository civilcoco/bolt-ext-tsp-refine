# BOLT ExtTSP 块链局部精修（`-ext-tsp-refine`）

本项目为《系统优化》课程项目（一），对应课件 `L7-Code Layout Optimization.pdf` 第 31 页要求：基于 LLVM BOLT 主线提交 `93941bb7d0382605754ab1d0912231d72f67ffe6` 设计并实现可选的后处理布局优化 Pass 选项 `-ext-tsp-refine`。在 `computeExtTspLayout()` 输出的初始基本块排列基础上，算法对长度 1–3 的连续热块链执行有限预算的确定性插入搜索，并严格使用主线 `calcExtTspScore()` 控制每一步接受条件。

## 核心结果

- **功能补丁与选项控制**：新增 1 个总开关及 6 个 `-ext-tsp-refine-*` 细粒度控制选项，默认关闭，支持按块数阈值、链长、移动预算与最小增益回退至主线原生行为；补丁涉及 3 个文件，净增 **+231 / −0** 行（其中功能代码 +222 行，修改声明注释 +9 行）。
- **完整编译验证**：基于 GCC 11.4 / CMake 3.22 / Ninja 在 Release + assertions 模式下真实编出 LLVM 24.0.0git 版本的 `llvm-bolt`、`merge-fdata` 与 `bolt_rt`。
- **布局评分与消融验证**：在真实 `llvm-bolt` 产出的布局上，`branchy/flow_0` 的 ExtTSP 评分提升 **+0.2291606%**，`footprint/flow_0` 提升 **+0.1801756%**，两者的最终 ELF SHA-256 均发生改变；而单块消融（`-ext-tsp-refine-max-chain=1`）在全部 5 个负载上均未改动布局，说明长度 1–3 的块链移动确实能够越过单块插入的局部最优。
- **端到端实验与无回退门控**：在 5 个负载 × 4 个变体 × 15 次重复（共 **300 条**正式 CPU 计时）中，5 个负载上 `refined` 与 `ext_tsp` 的配对耗时置信区间均跨零（在共享服务器噪声带内无显著额外运行开销），ExtTSP 相对未优化基线的收益（如 `branchy` −1.4%、`footprint` −45.3%）完整保留；150 条功能一致性校验、20/20 选项回归门、5/5 无 profile 完整 ELF 一致性、64/64 Python 边界断言及 30/30 离线代理实验均全部通过。
- **可运行容器交付**：提供 **78,040,175 字节**的离线 Docker 归档（SHA-256：`6da2aad2…d59f47`），内含编译好的 `llvm-bolt`、runtime、测试负载与复现脚本，加载后无需重编 LLVM 即可直接复现。

## 优化方法

### 问题动机

BOLT 的 `ExtTSPReorderAlgorithm::reorderBasicBlocks()` 直接采用 `codelayout::computeExtTspLayout()` 的输出。该贪心链合并算法仅在合并过程中评估链间增益，求解完成后不再针对全局最终排列做局部调整；而简单的单块迁移容易打断已经形成的热 fall-through 链，往往难以找到正增益改进。

### 算法流程

1. **触发条件**：仅当启用 `-reorder-blocks=ext-tsp`、存在有效 profile 且函数基本块数处于 `[min_blocks, max_blocks]`（默认 8–128）时触发；入口基本块位置 0 始终固定。
2. **候选块链枚举**：按执行频次降序选取至多 `K=16` 个热块作为链首，枚举长度 `1..L`（默认 `L=3`）的连续块链（保持链内块序不变），将其从当前排列中摘除并尝试插入剩余排列的 `1..N-length` 位置。
3. **主线评分门控**：每个候选排列均调用主线 `codelayout::calcExtTspScore()` 进行完整评分，仅当 `trial_score > current_score × (1 + min_gain)`（默认 `min_gain=0.001`）且非负/非 `NaN`/非无穷时接受移动，每函数至多接受 `M=16` 次移动；`max-chain=0` 或移动预算为 0 时直接返回原排列。
4. **回退与开销**：只重排基本块索引，不改动指令与控制流边，沿用 BOLT 后续分支修复与对齐流程。算法时间复杂度上界为 `O(M · K · L · N · (N+E))`；单次调用实测编译期开销为 `branchy`（ExtTSP 22.1 ms / single 27.3 ms / refined 39.1 ms）与 `footprint`（36.8 / 38.2 / 56.0 ms，含进程启动与 I/O），默认预算 16 兼顾了编译耗时与精修空间。

更详细的源码实现与边界分析见 [设计文档.md](设计文档.md)。

## 实验结果

实验环境为 AMD EPYC 7302 16-Core（Linux 6.8.0-78，Ubuntu 22.04 容器，限制 2 CPU / 8 GiB，子进程绑核 CPU 31，未使用 GPU）。因服务器环境禁用硬件 `perf` 事件，正式实验以子进程 CPU 时间（`user + system`）为主指标，同时记录墙钟时间。

| 负载 | baseline | ExtTSP | single | refined | 中位差（vs ExtTSP） | 配对中位变化 [95% 区间] | 最终布局 |
|---|---:|---:|---:|---:|---:|---|---|
| skewed | 379.5 ms | 388.4 | 385.2 | 391.9 | +0.885% | +0.571% [−2.742%, +3.447%] | SAME |
| flat | 544.3 ms | 539.1 | 548.4 | 540.3 | +0.214% | +0.090% [−1.062%, +1.367%] | SAME |
| small | 133.7 ms | 127.2 | 122.7 | 122.2 | −3.944% | −1.913% [−17.710%, +2.966%] | SAME |
| branchy | 149.0 ms | 146.9 | 146.9 | 146.7 | −0.111% | +0.143% [−0.931%, +1.468%] | **CHANGED** |
| footprint | 282.5 ms | 154.7 | 154.5 | 154.5 | −0.171% | +0.897% [−4.558%, +2.966%] | **CHANGED** |

*注：“中位差”比较两组独立中位数，“配对中位变化”则按每轮次 `refined / ExtTSP` 比值计算中位数及 4000 次 bootstrap 95% 置信区间（负数代表更快）。*

**结果解读**：

1. **评分收益与布局变化**：`branchy` 与 `footprint` 各自的 `flow_0` 函数均发生 1 次块链移动，ExtTSP 评分分别提高 `+0.2291606%` 与 `+0.1801756%`，ELF 哈希随之改变；单块消融及三个未触发精修的负载保持逐字节一致。
2. **运行耗时与边界**：所有 5 个负载的配对时间区间均包含 0，在当前共享宿主机负载（实验开始时 load average ≈ 35.7）下未观测到超过测量噪声的运行加速；与此同时，ExtTSP 相对 baseline 的加速收益得到完整保持。后续需在独占物理核和更大规模真实二进制上配合 `perf` 硬件计数器进一步评估微架构收益。

## 课程要求对照

| 课件要求 | 本项目对应实现与交付物 |
|---|---|
| 主线没有且可用 BOLT 选项控制 | 求解后块链局部精修 Pass；7 个新增选项已编译进 `llvm-bolt -help` |
| 明确有效负载与无效负载边界 | 有效：`branchy/flow_0`、`footprint/flow_0`；不触发并原样返回：`skewed`、`flat`、`small`、无 profile、块数越界、预算为零 |
| 代码实现与完备实验数据 | 真实编译构建 + 300 条正式计时 + 150 条功能检查 + 逐函数得分日志 + 原始 profile/ELF 归档 |
| 不满足条件的负载不回退 | 5/5 无 profile ELF 一致；20/20 选项门 ELF 一致；3 个未改动负载与 ExtTSP 逐字节一致 |
| 提交物（Patch / Docker / 设计文档） | `patch/0001-bolt-ext-tsp-refine.patch`、`docker/bolt-ext-tsp-refine.tar.gz`、`设计文档.md` |

## 复现与目录说明

在 Linux x86-64 + Docker 环境下可直接加载离线镜像并复现完整实验（结果默认输出至 `results/reproduction/`）：

```bash
bash docker/load_and_run.sh
```

在任意平台验证离线证据、许可层、归档 ELF 与全仓库 SHA-256 清单：

```bash
python docker/audit_delivery.py
```

如需从源码重新编译 Docker 镜像或运行离线 Python 逻辑/边界测试：

```bash
bash docker/build.sh
python experiment/edge_tests.py
python experiment/run_offline_validation.py
```

### 目录索引

| 路径 | 说明 |
|---|---|
| `patch/`、`src/post_patch/` | 独立补丁文件与修改后的完整 C++ 源文件 |
| `设计文档.md`、`验证报告.md` | 完整设计文档（五部分）与构建/实验核验记录 |
| `docker/` | 离线 Docker 镜像、构建脚本、容器运行脚本与交付审计脚本 |
| `workloads/` | 测试负载 C 源码、生成脚本与 Makefile |
| `experiment/` | 离线评分模型复现、64 项边界断言与负对照验证脚本 |
| `results/` | 正式 300 条计时、历史轮次（`round1_single/`、`round2_chain/`）、功能与回归门记录、`optimized_binaries.zip` |
| `SHA256SUMS.txt`、`LICENSE`、`LICENSES/` | 全仓库校验清单、项目许可与上游 LLVM/BOLT 许可 |

## 局限与后续方向

- **代理评分与物理执行差距**：`calcExtTspScore` 基于估计基本块大小建模，实际机器码地址受最终分支编码、指令对齐及函数排布交互影响，且短周期合成 profile 未必完全反映真实应用分支分布。
- **搜索空间与评测硬件限制**：当前候选受限于热块首个数 `K=16`、最大链长 `L=3` 及函数内预算 `M=16`；未来可探索链交换（swap）、按函数复杂度自适应预算、与 `-split-functions` / `hugify` 联合消融，并在独占 CPU 与真实大型应用（如编译器/数据库二进制）上采集 `perf` 硬件指标做端到端评估。

## AI 使用情况声明

本项目在选题调研、源码分析、测试与审计脚本编写及文档整理过程中使用了 AI 编程助手辅助：

- **AI 辅助范围**：辅助梳理 LLVM BOLT `CodeLayout.cpp` 与 `ReorderAlgorithm.cpp` 的调用链路，讨论求解后块链局部精修的设计边界与负对照用例，并协助编写实验调度脚本、离线评分模型验证脚本及文档初稿。
- **人工主导与实测**：优化方案选型、C++ 补丁代码审阅、实验负载构建（含发现单块插入无效后升级至链长 1–3 及补充 `footprint` 负载）均由本人主导；所有 LLVM 编译、Docker 容器构建、300 次 CPU 计时与回归校验均在真实服务器上实际执行并由本人核对原始日志。
- **复现独立性**：所有补丁、镜像及复现脚本均完全独立运行，不依赖任何 AI API 或外部智能体服务。

## 许可证

Copyright 2026 myang。本项目原创代码、测试负载、脚本与文档采用 **Apache-2.0 WITH LLVM-exception** 许可（详见 [LICENSE](LICENSE)）；上游 LLVM / BOLT 原始许可保留于 [LICENSES/](LICENSES/)，具体修改边界与第三方说明见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) 与 [NOTICE](NOTICE)。
