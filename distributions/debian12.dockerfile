FROM debian:bookworm-slim
RUN apt-get update && apt-get upgrade -y
RUN apt-get install -y --reinstall ca-certificates
RUN apt-get install -y --no-install-recommends \
	build-essential git cmake ninja-build asciidoctor pkg-config \
	qt6-base-dev qt6-svg-dev \
	libcbor-dev libfmt-dev && \
	apt-get clean
WORKDIR /src/k584-studio
USER 1000:1000
COPY src /src/k584-studio/src
COPY help /src/k584-studio/help
COPY packaging /src/k584-studio/packaging
COPY CMakeLists.txt /src/k584-studio
WORKDIR /out/k584-studio
RUN mkdir -p /out/pkg
ENTRYPOINT cmake -S /src/k584-studio -B /out/k584-studio -G Ninja && \
	cmake --build . -t package && \
	cp /out/k584-studio/*.deb /out/pkg
