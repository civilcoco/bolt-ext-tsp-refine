# Rebuild the exact upstream revision used in the submitted experiment.
FROM ubuntu:22.04 AS builder
ARG DEBIAN_FRONTEND=noninteractive
ARG LLVM_REV=93941bb7d0382605754ab1d0912231d72f67ffe6
ARG BUILD_JOBS=2
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates curl git build-essential cmake ninja-build python3 \
    zlib1g-dev libzstd-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /build
RUN curl -fL --retry 3 https://codeload.github.com/llvm/llvm-project/tar.gz/${LLVM_REV} -o source.tar.gz && \
    mkdir source && tar -xzf source.tar.gz -C source --strip-components=1 && rm source.tar.gz
COPY patch/0001-bolt-ext-tsp-refine.patch /build/refine.patch
RUN cd source && git apply --check ../refine.patch && git apply ../refine.patch
RUN cmake -G Ninja -S source/llvm -B obj \
    -DLLVM_ENABLE_PROJECTS=bolt -DLLVM_TARGETS_TO_BUILD=X86 \
    -DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON \
    -DLLVM_FORCE_VC_REVISION=${LLVM_REV} \
    -DLLVM_FORCE_VC_REPOSITORY=https://github.com/llvm/llvm-project \
    -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_BENCHMARKS=OFF \
    -DLLVM_INCLUDE_DOCS=OFF -DLLVM_INCLUDE_EXAMPLES=OFF \
    -DLLVM_PARALLEL_LINK_JOBS=1 && \
    cmake --build obj --target llvm-bolt merge-fdata bolt_rt -j ${BUILD_JOBS}
COPY workloads/ /build/workloads/
RUN make -C workloads all && mkdir -p /install/bin /install/lib && \
    cp obj/bin/llvm-bolt obj/bin/merge-fdata /install/bin/ && \
    strip /install/bin/llvm-bolt /install/bin/merge-fdata && \
    cp obj/lib/libbolt_rt*.a /install/lib/

FROM ubuntu:22.04
ARG DEBIAN_FRONTEND=noninteractive
ENV CUDA_VISIBLE_DEVICES="" OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
RUN apt-get update && apt-get install -y --no-install-recommends \
    python3 binutils libstdc++6 zlib1g libzstd1 libtinfo6 linux-tools-generic && \
    rm -rf /var/lib/apt/lists/* && \
    ln -s "$(find /usr/lib -path '*linux-tools*' -name perf | head -1)" /usr/local/bin/perf
COPY --from=builder /install/ /usr/local/
COPY --from=builder /build/workloads/bin/ /work/bin/
COPY workloads/ /work/workloads/
COPY docker/*.py docker/*.sh /work/
COPY experiment/ /work/experiment/
COPY patch/ /work/patch/
COPY LICENSE NOTICE THIRD_PARTY_NOTICES.md /work/
COPY LICENSES/ /work/LICENSES/
RUN mkdir -p /usr/local/share/licenses/bolt-ext-tsp-refine && \
    cp /work/LICENSE /work/NOTICE /work/THIRD_PARTY_NOTICES.md /usr/local/share/licenses/bolt-ext-tsp-refine/ && \
    cp -r /work/LICENSES /usr/local/share/licenses/bolt-ext-tsp-refine/
WORKDIR /work
ENTRYPOINT ["bash", "/work/run_experiment.sh"]
