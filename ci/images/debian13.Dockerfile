# Build image for the Debian package (runner label linux-debian).
#
# Build it inside the runner's docker-in-docker container (see CONTRIBUTING.md):
#   docker exec -i docker_dind docker -H tcp://localhost:2375 build -t local/qt-builder:debian13 - < debian13.Dockerfile
#
# Uses Debian's own Qt, which the package then depends on. Pin the Debian release: a package is
# for the release it was built on.
FROM debian:13

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        git nodejs ca-certificates \
        cmake ninja-build build-essential \
        # reuses compiler results from earlier CI runs (see the workflow)
        ccache \
        qt6-base-dev qt6-svg-dev \
        # the translations: lupdate/lrelease with their CMake package, and Qt's own texts
        # (qtbase_de.qm, for standard buttons), which the build puts into Aion
        qt6-tools-dev qt6-l10n-tools qt6-translations-l10n \
        # the plugins Qt loads at runtime; nothing else in this list brings them
        libqt6sql6-sqlite qt6-svg-plugins \
        # the package (scripts/package-deb.sh)
        dpkg-dev file \
        # fetching Typst, for the user manual (below)
        curl xz-utils \
    && rm -rf /var/lib/apt/lists/*

# Typst, which makes the user manual (cmake/Manual.cmake). The distribution doesn't package it, so
# it's the one static program from Typst's releases, checked against its checksum.
ARG TYPST_VERSION=0.15.1
ARG TYPST_SHA256=a6d077d0a95eed5a2eba715b2dae06be954f624ccbf85758a03f389ded33118c
RUN curl -fsSL -o /tmp/typst.tar.xz \
        "https://github.com/typst/typst/releases/download/v$TYPST_VERSION/typst-x86_64-unknown-linux-musl.tar.xz" \
    && echo "$TYPST_SHA256  /tmp/typst.tar.xz" | sha256sum -c - \
    && tar -xJf /tmp/typst.tar.xz -C /usr/local/bin --strip-components=1 typst-x86_64-unknown-linux-musl/typst \
    && rm /tmp/typst.tar.xz \
    && typst --version

ENV QT_QPA_PLATFORM=offscreen
