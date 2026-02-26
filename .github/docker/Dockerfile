# =============================================================================
# Imagen CI para zephyr-workspace
#
# Basada en la imagen oficial de Zephyr que ya incluye:
#   - Python 3.12, west, cmake, ninja
#   - clang-format, ruff, pylint, junitparser, unidiff, python-magic
#   - Node.js, Zephyr SDK 0.17.4
#
# Solo añadimos lo que falta:
#   - Coccinelle (análisis estático C)
#   - dts-linter (pre-instalado en la ruta que espera el check)
#
# Imagen base: ghcr.io/zephyrproject-rtos/ci:v0.28.8
#   → compatible con Zephyr 4.3.0 + SDK 0.17.4
#
# Uso en GitHub Actions:
#   container:
#     image: ghcr.io/yohaniisaac/zephyr-ci:v4.3.0
# =============================================================================

FROM ghcr.io/zephyrproject-rtos/ci:v0.28.8

ARG COCCINELLE_VERSION=1.3.1
ARG DEBIAN_FRONTEND=noninteractive

# =============================================================================
# COCCINELLE (no incluido en la imagen oficial)
# =============================================================================
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ocaml \
    ocaml-findlib \
    libnum-ocaml-dev \
    menhir \
    libpcre3-dev \
    libpcre2-dev \
    pkg-config \
    autoconf \
    automake \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/* \
    && cd /tmp \
    && git clone --depth 1 --branch ${COCCINELLE_VERSION} https://github.com/coccinelle/coccinelle.git \
    && cd coccinelle \
    && ./autogen \
    && ./configure --prefix=/usr \
    && make -j$(nproc) \
    && make install \
    && cd / \
    && rm -rf /tmp/coccinelle \
    && spatch --version

# =============================================================================
# DTS-LINTER (pre-instalado en /workspace/scripts/checks/node_modules)
#
# El script devicetree_linting.py usa "npx --prefix ./scripts/checks dts-linter"
# por lo que busca exactamente en ./scripts/checks/node_modules/
# Al instalarlo aquí, git checkout no toca node_modules/ (está en .gitignore)
# y queda disponible sin instalar nada en el workflow.
# =============================================================================
WORKDIR /workspace/scripts/checks
COPY scripts/checks/package.json scripts/checks/package-lock.json ./
RUN npm ci && npm cache clean --force

# =============================================================================
# VERIFICACIÓN FINAL
# =============================================================================
RUN echo "=== Verificando instalación ===" \
    && echo "Base image:   ghcr.io/zephyrproject-rtos/ci:v0.28.8" \
    && echo "Python:       $(python3 --version)" \
    && echo "West:         $(west --version)" \
    && echo "CMake:        $(cmake --version | head -1)" \
    && echo "Clang-format: $(clang-format --version)" \
    && echo "Ruff:         $(ruff --version)" \
    && echo "Pylint:       $(pylint --version | head -1)" \
    && echo "Node:         $(node --version)" \
    && echo "Coccinelle:   $(spatch --version | head -1)" \
    && echo "dts-linter:   $(./node_modules/.bin/dts-linter 2>&1 | head -1)" \
    && echo "=== Todo instalado correctamente ==="

# =============================================================================
# CONFIGURACIÓN FINAL
# =============================================================================
WORKDIR /workspace

LABEL org.opencontainers.image.source="https://github.com/YohaniIsaac/zephyr-workspace"
LABEL org.opencontainers.image.description="CI image for zephyr-workspace based on zephyrproject-rtos/ci:v0.28.8"
LABEL org.opencontainers.image.version="v4.3.0"
