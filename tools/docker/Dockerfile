# Linux environment for native_sim, which does not build on macOS.
# Used by tools/host-tests.sh; the workspace is mounted at /workspace.
FROM ubuntu:24.04

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      build-essential ca-certificates cmake device-tree-compiler file git \
      gperf ninja-build python3 python3-venv \
 && rm -rf /var/lib/apt/lists/*

COPY requirements*.txt /tmp/req/
RUN python3 -m venv /opt/venv \
 && /opt/venv/bin/pip install --no-cache-dir \
      -r /tmp/req/requirements-base.txt \
      -r /tmp/req/requirements-build-test.txt \
      -r /tmp/req/requirements-run-test.txt

ENV PATH=/opt/venv/bin:$PATH \
    ZEPHYR_BASE=/workspace/zephyr \
    ZEPHYR_TOOLCHAIN_VARIANT=host
WORKDIR /workspace
