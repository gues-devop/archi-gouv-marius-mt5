FROM mcr.microsoft.com/devcontainers/cpp:1-debian-12

RUN apt-get update \
    && apt-get install -y --no-install-recommends make ninja-build libjpeg62-turbo-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspaces/raytracer
