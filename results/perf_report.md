# 端到端实验结果

测量方式：`CPU time + wall time（硬件计数器不可用）`；主指标：`cpu_ns`；重复次数由环境变量 `REPEAT` 控制。

## 主指标中位数与相对 baseline 的变化

| 负载 | baseline | ext-tsp | single | refined | refined vs baseline | refined vs ext-tsp |
|---|---:|---:|---:|---:|---:|---:|
| skewed | 379458000.0 | 388428000.0 | 385220000.0 | 391867000.0 | +3.270% | +0.885% |
| flat | 544307000.0 | 539111000.0 | 548388000.0 | 540264000.0 | -0.743% | +0.214% |
| small | 133671000.0 | 127214000.0 | 122654000.0 | 122197000.0 | -8.584% | -3.944% |
| branchy | 149010000.0 | 146879000.0 | 146883000.0 | 146716000.0 | -1.539% | -0.111% |
| footprint | 282459000.0 | 154743000.0 | 154517000.0 | 154479000.0 | -45.309% | -0.171% |

## 验收检查


配对 CPU 时间变化（每轮 refined/ext-tsp，bootstrap 95% 区间；负数更快）：

- `skewed`：+0.571% [-2.742%, +3.447%]。
- `flat`：+0.090% [-1.062%, +1.367%]。
- `small`：-1.913% [-17.710%, +2.966%]。
- `branchy`：+0.143% [-0.931%, +1.468%]。
- `footprint`：+0.897% [-4.558%, +2.966%]。
- 区间只描述本次运行的样本波动，无法排除共享机器的系统性干扰。
- 功能等价（150 条运行校验记录，包含各输入的 baseline 记录）：通过
- C++ 选项回归门（负增益、零移动预算、零链长、块数排除）：20/20 通过。
- 无 profile 完整 ELF 的 SHA256 一致性（所有变体统一 -bolt-info=false）：5/5 通过
  - `skewed noprofile_gate=PASS off=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76 on=3eb62306e3b0c74d41bfb33aaefb75841f9aef8a2719365c9c36f8f3fd0f0b76`
  - `skewed ext_tsp_vs_refined=SAME`
  - `skewed ext_tsp_vs_single=SAME`
  - `flat noprofile_gate=PASS off=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96 on=6ca206fc51ab2cacbb50f3e76fdc1c82f7332c196331e08d352cba7bb2124e96`
  - `flat ext_tsp_vs_refined=SAME`
  - `flat ext_tsp_vs_single=SAME`
  - `small noprofile_gate=PASS off=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5 on=cdff9e7dbcda499fe563499c15f630b1af134288db22c6c102b8811c20903ad5`
  - `small ext_tsp_vs_refined=SAME`
  - `small ext_tsp_vs_single=SAME`
  - `branchy noprofile_gate=PASS off=e90fbe11c41efcb5e6e292921bb01ad5b3d1ae90118394caf2efa10c6702cb08 on=e90fbe11c41efcb5e6e292921bb01ad5b3d1ae90118394caf2efa10c6702cb08`
  - `branchy ext_tsp_vs_refined=CHANGED`
  - `branchy ext_tsp_vs_single=SAME`
  - `footprint noprofile_gate=PASS off=2349cb0e7e8322fbe702f85eef24c807fdb99dac00036c4c55ddec76a89226e8 on=2349cb0e7e8322fbe702f85eef24c807fdb99dac00036c4c55ddec76a89226e8`
  - `footprint ext_tsp_vs_refined=CHANGED`
  - `footprint ext_tsp_vs_single=SAME`

> 主指标越小越好。CPU 时间不等于 cycles；共享服务器仍存在频率和缓存干扰。布局没有变化的变体之间出现的时间差应解释为噪声，不是优化收益。每个负载的是否改动及接受移动数见 layout_identity.txt 与 *.refined.log。
