# 端到端实验结果

测量方式：`CPU time + wall time（硬件计数器不可用）`；主指标：`cpu_ns`；重复次数由环境变量 `REPEAT` 控制。

## 主指标中位数与相对 baseline 的变化

| 负载 | baseline | ext-tsp | single | refined | refined vs baseline | refined vs ext-tsp |
|---|---:|---:|---:|---:|---:|---:|
| skewed | 396589000.0 | 385729000.0 | 393473000.0 | 391617000.0 | -1.254% | +1.526% |
| flat | 540630000.0 | 541312000.0 | 550143000.0 | 548274000.0 | +1.414% | +1.286% |
| small | 134706000.0 | 124010000.0 | 122720000.0 | 121609000.0 | -9.723% | -1.936% |
| branchy | 147618000.0 | 146504000.0 | 146516000.0 | 146550000.0 | -0.723% | +0.031% |

## 验收检查


配对 CPU 时间变化（每轮 refined/ext-tsp，bootstrap 95% 区间；负数更快）：

- `skewed`：+2.979% [-0.999%, +4.224%]。
- `flat`：+1.476% [-1.144%, +3.088%]。
- `small`：-1.171% [-18.088%, +8.390%]。
- `branchy`：+0.059% [-0.238%, +0.697%]。
- 区间只描述本次运行的样本波动，无法排除共享机器的系统性干扰。
- 功能等价（120 条运行校验记录，包含各输入的 baseline 记录）：通过
- C++ 选项回归门（负增益、零移动预算、零链长、块数排除）：16/16 通过。
- 无 profile 完整 ELF 的 SHA256 一致性（所有变体统一 -bolt-info=false）：4/4 通过
  - `skewed noprofile_gate=PASS off=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76 on=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76`
  - `skewed ext_tsp_vs_refined=SAME`
  - `skewed ext_tsp_vs_single=SAME`
  - `flat noprofile_gate=PASS off=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96 on=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96`
  - `flat ext_tsp_vs_refined=SAME`
  - `flat ext_tsp_vs_single=SAME`
  - `small noprofile_gate=PASS off=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5 on=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5`
  - `small ext_tsp_vs_refined=SAME`
  - `small ext_tsp_vs_single=SAME`
  - `branchy noprofile_gate=PASS off=7fda72705ba55968efde79171fcd1ef64b6671857aff8bb364360bf3c9c2f15c on=7fda72705ba55968efde79171fcd1ef64b6671857aff8bb364360bf3c9c2f15c`
  - `branchy ext_tsp_vs_refined=CHANGED`
  - `branchy ext_tsp_vs_single=SAME`

> 主指标越小越好。CPU 时间不等于 cycles；共享服务器仍存在频率和缓存干扰。布局没有变化的变体之间出现的时间差应解释为噪声，不是优化收益。每个负载的是否改动及接受移动数见 layout_identity.txt 与 *.refined.log。
