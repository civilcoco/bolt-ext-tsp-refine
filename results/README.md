# 实验数据索引

主目录是最终五负载、四变体、15重复的正式CPU实验：300条计时、150条功能记录、20项选项门、5组无profile一致性检查。

- `perf_report.md` / `perf_summary.csv`：CPU纳秒与墙钟纳秒；服务器不允许硬件perf事件。
- `timings.csv`：全部原始样本；`paired_intervals.json`：配对bootstrap区间。
- `correctness.csv` / `option_gates.csv` / `layout_identity.txt`：功能和二进制一致性证据。
- `*.fdata` / `*.log` / `*.function_gain.txt`：profile、优化日志、逐函数评分变化。
- `environment.json`：CPU、版本、迭代数、绑核、负载、计量方式。
- `source_provenance.json` / `final_server_checks.json`：源码哈希与真实C++验证。
- `round1_single/`：原单块版本首轮，180条计时，全部布局不变。
- `round2_chain/`：块链版本第二轮，240条计时，branchy布局变化但无明确加速。
- `smoke/`：导出镜像重新加载后的短输入复现，不混入正式计时。
- `optimized_binaries.zip`：全部原始ELF证据的压缩存档，解压到本目录可恢复原相对路径；逐文件哈希见 `optimized_binaries_manifest.json`。正式复现仍由镜像重新生成二进制。
- `runtime_payload_equivalence.json`：最终封装仅更新离线验证资料、清除缓存；工具、负载和测量脚本与正式运行镜像哈希相同。
- `licensing_update.json`：2026-11-10追加许可层和源码修改声明的哈希记录；`source_provenance.json`保持原编译时源码哈希，许可更新后的源码哈希单独记录。
- `license_image_smoke.json`：含许可的新镜像加载、文件校验和CPU运行验证，未混入正式计时；后续清理见 `cleanup_report.md`。
- `evidence_manifest.json`：服务器回传证据的原始字节校验。后续更新的说明文档和本地补充验证以最终 `SHA256SUMS.txt` 为准。

评分改善不等于实际加速。五个负载的配对时间区间均包含零；同一二进制之间的时间差是噪声。详见上一级设计文档。
