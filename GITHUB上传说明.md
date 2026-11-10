# 上传本地仓库到 GitHub

本目录已初始化为 Git 仓库，默认分支为 `main`。首次提交使用作者 `myang <hanxiaoyue991@gmail.com>`，仅设置于本仓库。

## 上传步骤

1. 在 GitHub 新建空仓库，例如 `bolt-ext-tsp-refine`。不要勾选生成 README、.gitignore 或 LICENSE，因为本地已有首次提交。
2. 在 PowerShell 执行以下命令，将地址替换为你刚创建的仓库地址：

```powershell
cd 'D:\ecnu\课程\系统优化\llvm_dataflow_sccp_presentation\作业交付'
git remote add origin https://github.com/YOUR_USERNAME/bolt-ext-tsp-refine.git
git push -u origin main
```

如已有 origin，用 `git remote set-url origin 仓库地址` 更新即可。按 Git 提示通过自己的 GitHub 账号认证。

3. 上传完成后，检查 GitHub 上能看到 `README.md`、设计文档、`results/` 和 `docker/bolt-ext-tsp-refine.tar.gz`。课程提交使用仓库链接；若设为私有仓库，需要让老师有访问权限。

Docker 归档为78,045,528字节（约74.43 MiB），在普通 Git 的 GitHub 单文件100 MiB限制内；上传可能出现50 MiB以上文件的提示。本次直接跟踪文件，未使用 Git LFS。请用 `git push`，不要用网页逐文件上传。

## 校验和复现

```powershell
python docker/audit_delivery.py
git status
```

Linux x86-64 + Docker 环境中用 `bash docker/load_and_run.sh` 复现。`.gitattributes` 保留文件原始字节，避免 Windows 换行转换破坏证据哈希；复现结果和缓存由 `.gitignore` 排除。

本地整理没有创建 GitHub 仓库、设置远程地址或推送文件。实验结论保持不变：布局评分得到改善，但尚未证明相对 ExtTSP 的实际加速。
