FROM ubuntu:24.04@sha256:168a88cc61bdd95c8f871e3903d4e0a525e340c2b28a70dadd6d1503ecc7c391
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc make libc6-dev libreadline-dev python3 \
 && rm -rf /var/lib/apt/lists/*
RUN useradd -u 10001 -m fuzz
COPY src /opt/src
COPY docker/build-minishell.sh /opt/build-minishell.sh
RUN sh /opt/build-minishell.sh /opt/src /opt/bin
COPY fuzz /opt/fuzz
COPY corpus /opt/corpus
COPY tests /opt/tests
ENV PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=/opt
USER 10001
WORKDIR /work
