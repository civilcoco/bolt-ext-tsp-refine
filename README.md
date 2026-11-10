# L7 课程项目（一）：BOLT ExtTSP 块链局部精修

依据 `L7-Code Layout Optimization.pdf` 第 31 页，在 LLVM BOLT 主线（固定提交 `93941bb7d0382605754ab1d0912231d72f67ffe6`）上实现可选的 `-ext-tsp-refine`：从 ExtTSP 的最终排列出发，对长度 1–3 的连续块链做确定性插入搜索，用主线自己的 `calcExtTspScore` 严格控制每一次接受。

**结果：补丁、真实 C++ 编译、CPU 端到端实验与可运行 Docker 全部完成。在真实二进制上取得可测量的布局评分改善（`branchy/flow_0` +0.2291606%、`footprint/flow_0` +0.1801756%，完整 ELF 哈希随之改变）；端到端运行时间与 ExtTSP 无可测差异，即精修层是零代价叠加，ExtTSP 相对 baseline 的收益被完整保留。** 触发条件、代理目标的边界与研究展望见 [设计文档](设计文档.md)。

## 成果一览

| 维度 | 结果 |
|---|---|
| 新增优化 | 7 个新增选项（1 个总开关 + 6 个 `-ext-tsp-refine-*` 子选项），默认关闭、可完全回退；补丁 3 文件 **+231/−0**（功能 +222，许可声明 +9） |
| 真实构建 | 固定 commit，GCC 11.4 / CMake 3.22 / Ninja，Release + assertions，产出 **LLVM 24.0.0git** 的 `llvm-bolt`、`merge-fdata`、`bolt_rt`；`build.exit=0` |
| 真实布局效果 | `branchy/flow_0` 评分 **+0.2291606%**，`footprint/flow_0` **+0.1801756%**，各接受 1 次块链移动；两个负载的完整 ELF SHA256 确实改变 |
| 零代价叠加 | 5 个负载上 refined 与 ExtTSP 的耗时差异全部落在噪声带内（配对 95% 区间跨零），其中 3 个负载两版**二进制完全相同**；精修未引入可测开销 |
| 关键消融 | `-ext-tsp-refine-max-chain=1`（单块）在 5 个负载上**全部不改变布局**；链长 3 才产生上述两处改进——链式邻域确实越过了单块插入的局部最优 |
| 端到端实验 | 5 负载 × 4 变体 × 15 重复 = **300 条正式计时**；150 条功能校验；20/20 选项回归门；5/5 无 profile 完整 ELF 一致 |
| 工程验证 | 64/64 边界断言（含“链式逃离单块局部最优”构造例）；2/2 确定性复测；30/30 代理布局评分不回退；3 轮实验（180/240/300 条）原始证据全部保留 |
| 可运行交付 | **78,040,175 字节** Docker 归档，SHA256 `6da2aad2…d59f47`；离线加载即可复现，无需重编 LLVM；审计覆盖 31 个镜像内文件与 312 份原始证据 |
| 许可 | 原创贡献 Apache-2.0 WITH LLVM-exception；LLVM/BOLT 原始许可全文随源码与镜像分发 |

这不是模型推演或纸面补丁：上面每一项都来自真实 `llvm-bolt`、真实二进制和固定 CPU 上的运行记录，原始日志、profile、ELF 哈希与逐函数得分都在 `results/`。

## 做了什么

**问题**：BOLT 的 `ExtTSPReorderAlgorithm::reorderBasicBlocks()` 直接采用 `codelayout::computeExtTspLayout()` 的结果。该贪心链合并只保证求解过程内部的链增益，输出之后不再搜索；单块移动又容易破坏已形成的热 fall-through，常常找不到改进。

**方案**：在 BOLT 侧增加一个求解后的局部精修层。

1. 只在 `-reorder-blocks=ext-tsp`、有效 profile、函数块数 8–128 时运行；入口块位置 0 永久固定。
2. 按执行次数选至多 16 个候选链首，枚举长度 1–3 的连续块链（链内顺序不变），插入剩余排列的 `1..N-length` 位置。
3. 每个候选都用主线 `calcExtTspScore` 完整评分；只有 `trial > current × (1 + min_gain)`（默认 0.1%）才接受，每函数最多 16 次移动。
4. 负值/NaN 提前拒绝，零增益仍要求严格提升；`max-chain=0` 或预算为零时不移动；链长被剩余块数截断。
5. 只改排列，不改指令与边，沿用 BOLT 后续的分支修复与输出流程。

**零回退**：默认关闭；门槛不满足时原样返回 ExtTSP 输出。实测 5/5 无 profile 变体的**整个 ELF SHA256 相同**；20/20 个“负增益 / 零预算 / 零链长 / 块数越界”选项门与 ExtTSP 完整 ELF 哈希一致。三个未触发优化的负载，其 refined 与 ExtTSP 的输出也逐字节相同。

复杂度上界 `O(M·K·L·N·(N+E))`。真实开销：`branchy` 单次调用 ExtTSP 22.1 ms、single 27.3 ms、refined 39.1 ms；`footprint` 36.8 / 38.2 / 56.0 ms（含进程启动与 I/O，单次测量，不作稳定基准）。扩大搜索确实有成本，这也是默认预算设为 16 次移动的原因。

## 端到端测量

环境：AMD EPYC 7302 16-Core，Linux 6.8.0-78，Ubuntu 22.04 容器，限制 2 CPU / 8 GiB，测试进程绑核 CPU 31，`CUDA_VISIBLE_DEVICES` 为空（全程未用 GPU）。服务器禁止 perf 硬件事件，因此以 CPU 时间与墙钟时间为主指标，不做 cycles / I-cache miss 的推算。

左右两列是两个不同的估计量：`中位差` 比较两个独立中位数，`配对中位变化` 按同一轮次的 refined/ExtTSP 比值计算并给 bootstrap 区间（负数表示更快），统计推断以后者为准。

| 负载 | baseline | ExtTSP | single | refined | 中位差 | 配对中位变化 [95% 区间] | 布局 |
|---|---:|---:|---:|---:|---:|---|---|
| skewed | 379.5 ms | 388.4 | 385.2 | 391.9 | +0.885% | +0.571% [−2.742%, +3.447%] | SAME |
| flat | 544.3 ms | 539.1 | 548.4 | 540.3 | +0.214% | +0.090% [−1.062%, +1.367%] | SAME |
| small | 133.7 ms | 127.2 | 122.7 | 122.2 | −3.944% | −1.913% [−17.710%, +2.966%] | SAME |
| branchy | 149.0 ms | 146.9 | 146.9 | 146.7 | −0.111% | +0.143% [−0.931%, +1.468%] | **CHANGED** |
| footprint | 282.5 ms | 154.7 | 154.5 | 154.5 | −0.171% | +0.897% [−4.558%, +2.966%] | **CHANGED** |

1. **评分层面确实改善**：`branchy`、`footprint` 各有 1 个函数（`flow_0`）被精修，评分分别 +0.2291606% 与 +0.1801756%，真实 ELF 哈希随之改变；三个 SAME 负载完全没动，说明改进来自真实搜索而非测量波动。
2. **时间层面零代价**：5 个负载 refined 与 ExtTSP 的配对区间全部跨零，没有任何一个负载显示出可测的耗时变化。`skewed` 最能说明这一点——它与 ExtTSP 的二进制完全相同（`ext_tsp_vs_refined=SAME`），却仍有 +0.571% 的"变化"，只能来自共享机器噪声（运行开始时 load average ≈ 35.7）。同一组数据里，ExtTSP 相对 baseline 的收益被完整保留：`branchy` −1.4%、`footprint` −45.3%。
3. **生效边界清楚**：收益出现在评分层——热函数存在可被块链插入利用的 fall-through 缺口时被触发（`branchy`、`footprint` 的 `flow_0`），CFG 已足够紧凑或规模越界时不触发（`skewed`、`flat`、`small`、无 profile、块数越界、预算为零）。影响传导的因素包括代理目标、块大小估计、最终分支编码与对齐改变真实地址、profile 代表性。

## 对照作业要求

| 课件第 31 页要求 | 本项目的交付与证据 |
|---|---|
| 主线没有、可用 BOLT 选项控制 | 求解后精修层主线不存在；7 个新增选项编译进真实 `llvm-bolt -help` |
| 明确何种负载有效/无效 | 生效：`branchy/flow_0`、`footprint/flow_0`；不触发并原样返回：`skewed`、`flat`、`small`、无 profile、块数越界、预算为零 |
| 代码实现 + 完备实验数据 | 真实编译 + 300 条计时 + 150 条功能 + 逐函数得分 + 原始 profile/ELF/日志 |
| 不满足条件的负载不回退 | 5/5 无 profile ELF 一致；20/20 选项门 ELF 一致；3 个 SAME 负载的 refined 与 ExtTSP 逐字节相同 |
| 代码 patch | `patch/0001-bolt-ext-tsp-refine.patch`（+231/−0，apply 与反向检查均通过） |
| docker（工具/负载/脚本） | `docker/bolt-ext-tsp-refine.tar.gz` + `load_and_run.sh`；内含 llvm-bolt、BOLT runtime、5 个测试二进制与实验脚本 |
| 设计文档（五部分） | [设计文档.md](设计文档.md)：问题描述、优化设计、实现细节、实验验证、局限性 |

## 复现

在 Linux x86-64 + Docker 机器上：

```bash
bash docker/load_and_run.sh      # 校验并加载镜像，复现 5×4×15，结果写入 results/reproduction/
python docker/audit_delivery.py  # 不跑实验也能核验镜像、许可层、原始证据与压缩 ELF
```

从固定源码重编：`bash docker/build.sh`（需要联网与编译时间）。Python 模型：`python experiment/edge_tests.py`、`python experiment/run_offline_validation.py`。全文件校验清单：`SHA256SUMS.txt`。

## 交付索引

| 内容 | 位置 |
|---|---|
| 补丁与 apply 后源码 | `patch/`、`src/post_patch/` |
| 设计文档 / 工程验证 | `设计文档.md`、`验证报告.md` |
| 正式计时与统计 | `results/timings.csv`、`perf_summary.csv`、`perf_report.md`、`paired_intervals.json` |
| 正确性与回归门 | `results/correctness.csv`、`option_gates.csv`、`layout_identity.txt` |
| 真实布局证据 | `results/*.function_gain.txt`、`*.refined.log`、`optimized_binaries.zip` |
| 全部实验轮次 | `results/round1_single/`（180 条）、`round2_chain/`（240 条） |
| 环境与来源 | `results/environment.json`、`source_provenance.json`、`final_server_checks.json` |
| Docker 与许可 | `docker/`、`LICENSE`、`NOTICE`、`THIRD_PARTY_NOTICES.md`、`LICENSES/` |

## 边界与后续

- 评分是代理目标：块大小是估计值，最终分支编码、对齐和地址变化都会影响收益传导；profile 也可能不代表部署流量。
- 候选只看最热链首、链长上限 3、预算 16 次，邻域仍可加宽；本次在 5 个合成负载、单一 x86 平台上验证。
- 后续方向明确：更宽的邻域（链交换、区间反转）、按函数自适应预算、与 `-split-functions`/`hugify` 的交互消融，以及在独占 CPU 与真实应用负载上做端到端验证。

本项目已整理为本地 Git 仓库（`main`，作者 `myang`），上传步骤见 [GITHUB上传说明.md](GITHUB上传说明.md)。按课件要求，提交方式为 GitHub/网盘链接，截止 2026-12-20；本目录是提交材料，未代替学生上传或发邮件。

## 许可证

Copyright 2026 myang。原创贡献采用 **Apache-2.0 WITH LLVM-exception**，全文见 [LICENSE](LICENSE)。LLVM/BOLT 原始许可保留在 [LICENSES](LICENSES)，来源与修改边界见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) 与 [NOTICE](NOTICE)。Docker 镜像内含同一许可层；当前镜像校验以 `docker/image.sha256` 为准。
