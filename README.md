# L7 课程项目：BOLT ExtTSP 块链局部精修

依据 `L7-Code Layout Optimization.pdf` 第 31 页，实现可选的 `-ext-tsp-refine`：从主线 ExtTSP 的最终排列出发，对长度 1–3 的连续块链做确定性插入搜索，以主线自己的评分函数严格控制接受条件。

**实际结论：代码、CPU 端到端实验和可运行 Docker 已完成；真实函数布局评分得到改善，但本次实验没有证明新优化相对 ExtTSP 有统计上明确的运行时间收益。** 因此不能把本项目描述成已经满足“证明实际加速”的强版本要求。评分改善与运行时间的区别、负结果和局限性均写入设计文档。

## 提交内容

| 内容 | 文件 |
|---|---|
| 补丁 | `patch/0001-bolt-ext-tsp-refine.patch`，3 文件，+231/−0（含9行修改声明） |
| 可直接使用的 Docker | `docker/bolt-ext-tsp-refine.tar.gz`；校验文件 `docker/image.sha256` |
| 完整设计与实验解释 | `设计文档.md` |
| 工程验证记录 | `验证报告.md` |
| 正式实验原始数据 | `results/timings.csv`、`correctness.csv`、`option_gates.csv` |
| 性能报告与区间 | `results/perf_report.md`、`perf_summary.csv`、`paired_intervals.json` |
| 真实布局与逐函数得分证据 | `results/layout_identity.txt`、`*.function_gain.txt`、`*.refined.log` |
| 之前的实验 | `results/round1_single/`、`results/round2_chain/`，保留零效果结果 |
| 负载、脚本、源文件 | `workloads/`、`docker/`、`experiment/`、`src/post_patch/` |

固定上游提交：`93941bb7d0382605754ab1d0912231d72f67ffe6`（2026-11-09 使用的 main 快照）。实际版本为 LLVM 24.0.0git、Release with assertions。`results/source_provenance.json` 记录三个源文件的 SHA256。

本目录已整理为本地 Git 仓库。上传步骤见 [GITHUB上传说明.md](GITHUB上传说明.md)。

## 离线复现

在 Linux x86-64、有 Docker 的机器上进入本目录：

```bash
bash docker/load_and_run.sh
```

脚本先校验并加载交付镜像，随后复现五负载 × 四变体 × 15 次实验，结果单独写入 `results/reproduction/`。镜像已内含 llvm-bolt、merge-fdata、BOLT 运行库、测试二进制及脚本，无需下载 LLVM 或联网安装依赖。默认限制 2 CPU、8 GiB，不申请 GPU。

不运行实验也可核验交付：`python docker/audit_delivery.py`，检查镜像内部关键文件、许可层、原始证据、压缩ELF与样本完整性。最终所有文件的校验清单为 `SHA256SUMS.txt`。

若需要从固定源码重新编译：`bash docker/build.sh`（需要联网及编译时间）。Python 模型可用 `python experiment/edge_tests.py` 和 `python experiment/run_offline_validation.py` 复现。

## 已验证的数据

- 正式运行：300 条计时、150 条功能校验记录、20 项真实 C++ 选项门、5 组无 profile 完整 ELF SHA256 一致性。
- 边界测试：64/64；代理布局实验：30/30 评分不回退。代理布局数据不代表真实 ExtTSP 的改进幅度。
- `branchy/flow_0` 评分 +0.2291606%；`footprint/flow_0` +0.1801756%；各接受一次块链移动。单块消融在五个负载上均不改布局。
- 三个原始负载精修前后可执行内容相同；另两个负载的 CPU 时间配对区间均包含零。没有明确加速证据。
- 服务器禁止 perf 硬件计数器；本报告只有真实 CPU 时间和墙钟时间，不含 cycles、I-cache miss 的伪造或推算值。

按课件要求，提交方式为 GitHub/网盘链接，截止 2026 年 12 月 20 日之前。本目录是提交材料；未代替学生上传、发邮件或提交。

## 许可证

Copyright 2026 myang。原创贡献采用 **Apache-2.0 WITH LLVM-exception**，全文见 [LICENSE](LICENSE)。LLVM/BOLT的原始许可文件保留在 [LICENSES](LICENSES)，来源、修改说明和第三方许可边界见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) 与 [NOTICE](NOTICE)。Ubuntu等第三方组件继续遵循各自许可。

2026-11-10已为镜像追加许可层，在 `/usr/local/share/licenses/bolt-ext-tsp-refine/` 和 `/work/` 提供许可文件。三个修改后的LLVM源文件各新增3行修改声明，补丁同步更新；可执行文件、测试负载和原始实验数据未变。历史源码及镜像哈希保留，当前许可更新记录见 `results/licensing_update.json`，当前镜像归档校验以 `docker/image.sha256` 为准。
