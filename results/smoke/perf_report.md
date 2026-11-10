# 端到端实验结果

测量方式：`CPU time + wall time（硬件计数器不可用）`；主指标：`cpu_ns`；重复次数由环境变量 `REPEAT` 控制。

## 主指标中位数与相对 baseline 的变化

| 负载 | baseline | ext-tsp | single | refined | refined vs baseline | refined vs ext-tsp |
|---|---:|---:|---:|---:|---:|---:|
| footprint | 922000.0 | 749000.0 | 709000.0 | 715000.0 | -22.451% | -4.539% |

## 验收检查


配对 CPU 时间变化（每轮 refined/ext-tsp，bootstrap 95% 区间；负数更快）：

- `footprint`：-4.539% [-4.539%, -4.539%]。
- 区间只描述本次运行的样本波动，无法排除共享机器的系统性干扰。
- 功能等价（30 条运行校验记录，包含各输入的 baseline 记录）：通过
- C++ 选项回归门（负增益、零移动预算、零链长、块数排除）：4/4 通过。
- 无 profile 完整 ELF 的 SHA256 一致性（所有变体统一 -bolt-info=false）：1/1 通过
  - `footprint noprofile_gate=PASS off=2349cb0e7e8322fbe702f85eef24c807fdb99dac00036c4c55ddec76a89226e8 on=2349cb0e7e8322fbe702f85eef24c807fdb99dac00036c4c55ddec76a89226e8`
  - `footprint ext_tsp_vs_refined=SAME`
  - `footprint ext_tsp_vs_single=SAME`

> 主指标越小越好。CPU 时间不等于 cycles；共享服务器仍存在频率和缓存干扰。布局没有变化的变体之间出现的时间差应解释为噪声，不是优化收益。每个负载的是否改动及接受移动数见 layout_identity.txt 与 *.refined.log。
