# 端到端实验结果

测量方式：`CPU time + wall time（硬件计数器不可用）`；主指标：`cpu_ns`；重复次数由环境变量 `REPEAT` 控制。

## 主指标中位数与相对 baseline 的变化

| 负载 | baseline | ext-tsp | refined | refined vs baseline | refined vs ext-tsp |
|---|---:|---:|---:|---:|---:|
| skewed | 397736000.0 | 402423000.0 | 395825000.0 | -0.480% | -1.640% |
| flat | 542003000.0 | 549141000.0 | 560296000.0 | +3.375% | +2.031% |
| small | 138601000.0 | 126055000.0 | 122593000.0 | -11.550% | -2.746% |
| branchy | 148610000.0 | 146527000.0 | 146904000.0 | -1.148% | +0.257% |

## 验收检查


配对 CPU 时间变化（每轮 refined/ext-tsp，bootstrap 95% 区间；负数更快）：

- `skewed`：-0.210% [-2.824%, +0.447%]。
- `flat`：+1.077% [-0.890%, +4.247%]。
- `small`：+0.192% [-5.388%, +4.871%]。
- `branchy`：+0.593% [-0.199%, +2.319%]。
- 区间只描述本次运行的样本波动，无法排除共享机器的系统性干扰。
- 功能等价（100 条运行校验记录，包含各输入的 baseline 记录）：通过
- C++ 选项回归门（负增益、零移动预算、块数排除）：12/12 通过。
- 无 profile 完整 ELF 的 SHA256 一致性（所有变体统一 -bolt-info=false）：4/4 通过
  - `skewed noprofile_gate=PASS off=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76 on=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76`
  - `skewed ext_tsp_vs_refined=SAME`
  - `flat noprofile_gate=PASS off=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96 on=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96`
  - `flat ext_tsp_vs_refined=SAME`
  - `small noprofile_gate=PASS off=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5 on=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5`
  - `small ext_tsp_vs_refined=SAME`
  - `branchy noprofile_gate=PASS off=7fda72705ba55968efde79171fcd1ef64b6671857aff8bb364360bf3c9c2f15c on=7fda72705ba55968efde79171fcd1ef64b6671857aff8bb364360bf3c9c2f15c`
  - `branchy ext_tsp_vs_refined=SAME`

> 主指标越小越好。CPU 时间不等于 cycles；共享服务器仍存在频率和缓存干扰。布局没有变化的变体之间出现的时间差应解释为噪声，不是优化收益。每个负载的是否改动及接受移动数见 layout_identity.txt 与 *.refined.log。
