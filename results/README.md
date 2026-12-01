# 实验数据索引

本目录保存 `bolt-ext-tsp-refine` 的正式 CPU 实验数据、历史迭代轮次与交付审计证据。主目录对应最终 5 负载 × 4 变体 × 15 重复的正式实验，包含 300 条正式计时、150 条功能校验、20 项选项回归门以及 5 组无 profile 一致性检查。

- `perf_report.md` / `perf_summary.csv`：主指标 CPU 纳秒（`user + system`）与墙钟纳秒汇总（实验服务器禁用硬件 `perf` 事件）。
- `timings.csv` / `paired_intervals.json`：300 条原始采样计时与配对 `refined / ext_tsp` 4000 次 bootstrap 95% 置信区间。
- `correctness.csv` / `option_gates.csv` / `layout_identity.txt`：功能等价性、选项门控与完整 ELF 哈希一致性记录。
- `*.fdata` / `*.log` / `*.function_gain.txt`：BOLT 采样 profile、优化过程日志与逐函数布局评分变化明细。
- `environment.json`：测试主机 CPU 型号、内核版本、容器配置、绑核信息与计量方式快照。
- `source_provenance.json` / `final_server_checks.json`：编译时刻源码哈希与服务端 C++ 校验记录。
- `round1_single/`：首轮单块精修实验记录（180 条计时，全部负载布局保持 `SAME`）。
- `round2_chain/`：第二轮 1–3 块链实验记录（240 条计时，`branchy` 产生布局变化）。
- `smoke/`：容器镜像重新加载后的短输入冒烟复现记录（独立于正式计时）。
- `optimized_binaries.zip` / `optimized_binaries_manifest.json`：全部正式实验产出 ELF 文件的压缩存档与逐文件校验清单，正式复现时由镜像重新生成。
- `runtime_payload_equivalence.json` / `licensing_update.json` / `license_image_smoke.json`：最终容器镜像中可执行运行时等价性校验、许可层追加记录与加载后冒烟测试结果。
- `evidence_manifest.json`：核心实验产物的原始字节长度与 SHA-256 校验清单。
- `cleanup_report.md`：编译与实验完成后的临时构建产物清理记录。

说明：在当前共享服务器环境下，布局评分改善未转化为超出测量噪声的运行时间加速（五个负载的配对时间区间均跨越零）；详细分析见上级 [设计文档.md](../设计文档.md)。
