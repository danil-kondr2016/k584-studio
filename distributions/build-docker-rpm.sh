#!/bin/sh

ulimit -n 64000 && \
cmake -S /src/k584-studio -B /out/k584-studio -G Ninja && \
cmake --build . -t package && \
cp -v /out/k584-studio/*.rpm /out/pkg
