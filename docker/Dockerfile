# syntax=docker/dockerfile:1
FROM ghcr.io/astral-sh/uv:latest AS uv

# ジャッジ: C++23 (GCC 15.2.0), CPython 3.13.7, PyPy 3.11-v7.3.20
FROM gcc:15.2.0

ARG ACL_VERSION=1.6
ARG CPYTHON_VERSION=3.13.7
ARG PYPY_VERSION=3.11-v7.3.20

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    TZ=Asia/Tokyo

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        gdb \
        tzdata \
        bash-completion \
        less \
        libgmp-dev \
        libboost-dev \
        libeigen3-dev \
    && rm -rf /var/lib/apt/lists/* \
    && echo 'add-auto-load-safe-path /usr/local/lib64' >> /etc/gdb/gdbinit

RUN git clone --depth 1 --branch "v${ACL_VERSION}" https://github.com/atcoder/ac-library.git /opt/ac-library \
    && rm -rf /opt/ac-library/.git
ENV CPLUS_INCLUDE_PATH=/opt/ac-library:/usr/include/eigen3

COPY --from=uv /uv /usr/local/bin/uv
ENV UV_PYTHON_INSTALL_DIR=/opt/python \
    UV_LINK_MODE=copy \
    UV_COMPILE_BYTECODE=1 \
    VIRTUAL_ENV=/opt/venv \
    PATH=/opt/venv/bin:$PATH
COPY requirements.txt /tmp/requirements.txt
RUN uv venv --seed --python "${CPYTHON_VERSION}" /opt/venv \
    && uv pip install --no-cache --python /opt/venv/bin/python -r /tmp/requirements.txt

COPY requirements-pypy.txt /tmp/requirements-pypy.txt
RUN curl -fsSL "https://downloads.python.org/pypy/pypy${PYPY_VERSION}-linux64.tar.bz2" | tar -xj -C /opt \
    && mv "/opt/pypy${PYPY_VERSION}-linux64" /opt/pypy \
    && ln -s /opt/pypy/bin/pypy3 /usr/local/bin/pypy3 \
    && pypy3 -m ensurepip \
    && pypy3 -m pip install --no-cache-dir --root-user-action=ignore --no-warn-script-location \
        -r /tmp/requirements-pypy.txt

# atcoder-env は compose.yaml の additional_contexts から渡す
COPY --from=atcoder-env pyproject.toml README.md LICENSE /opt/atcoder-env/
COPY --from=atcoder-env src /opt/atcoder-env/src
RUN uv pip install --no-cache --python /opt/venv/bin/python /opt/atcoder-env \
    && atcoder --version

WORKDIR /workspace
CMD ["bash"]
