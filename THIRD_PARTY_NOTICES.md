# License scope and third-party notices

## Original project contributions

Copyright 2026 myang. Original contributions in this repository, including
the refinement changes, test workloads, scripts and original documentation,
are distributed under **Apache-2.0 WITH LLVM-exception**. The complete Apache
2.0 terms and LLVM exception text are in `LICENSE`.

This grant applies only to rights in the original contributions. It does not
relicense LLVM, Ubuntu packages, quoted course material, or other third-party
content. Attribution to a work does not transfer ownership of that work.
No claim of exclusive copyright is made over factual experimental measurements.

## LLVM and BOLT

Upstream project: llvm/llvm-project. Revision used by the experiment:
`93941bb7d0382605754ab1d0912231d72f67ffe6`.

The following are verbatim copies of the upstream license files at that revision:

- `LICENSES/LLVM-LICENSE.txt` from `llvm/LICENSE.TXT`.
- `LICENSES/BOLT-LICENSE.txt` from `bolt/LICENSE.TXT`.

These preserve Apache 2.0 with LLVM exceptions, the upstream third-party
licensing statement, and the legacy University of Illinois/NCSA terms.
Existing SPDX and upstream copyright/attribution notices in source are retained.
See `LICENSES/upstream_sources.json` for exact source locations and hashes.

The three modified upstream files, also distributed as complete files under
`src/post_patch/`, are:

| Upstream path | Project modification |
|---|---|
| `bolt/lib/Passes/ReorderAlgorithm.cpp` | Optional score-guarded chain insertion search, options and statistics |
| `bolt/include/bolt/Passes/ReorderAlgorithm.h` | Declaration of refinement statistics output |
| `bolt/lib/Passes/BinaryPasses.cpp` | Statistics output after block reordering |

The functional modifications were made on 2026-11-09. Each complete modified
file now carries a prominent project modification notice. The 2026-11-10 update
adds notices only to these C++ files; the executed compiler code is unchanged.
The patch includes the notices so applying it reproduces the distributed source.

`experiment/ext_tsp_score.py` translates the default scoring logic in
`llvm/lib/Transforms/Utils/CodeLayout.cpp` and implements the project search.
Its LLVM-derived portions are covered by the retained LLVM license.

## Docker image and binary evidence

The image includes the modified `llvm-bolt`, unmodified `merge-fdata`, BOLT
runtime libraries and generated test executables. LLVM/BOLT license copies,
this notice and the project license are installed at
`/usr/local/share/licenses/bolt-ext-tsp-refine/`; they are also available under
`/work/` alongside the patch and source. The same notices accompany the
compressed optimized binaries under `results/`.

Ubuntu 22.04 and its installed packages retain their own licenses. Existing
package copyright files and common license texts remain in
`/usr/share/doc/*/copyright` and `/usr/share/common-licenses/` inside the image.
They are not relicensed by the repository's LICENSE. Consult those package
notices for component-specific terms and source requirements when redistributing
the image; this project notice is not a blanket license for the entire image.

The license-only image update preserves all existing filesystem layers and adds
a small notice/source layer. The compiler executable, runtime libraries, workload
binaries, profile data and measured samples are unchanged. Original image hashes
in historical experiment records describe the image measured on 2026-11-09;
`docker/image.sha256` identifies the current licensed archive.
