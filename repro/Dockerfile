# ---------------------------------------------------------------------------
# MAP associative processor — REPRODUCTION image
#
# Belongs to the reproduction track. Builds the 2002-2008 sources from
# archive/ and reproduces the published measurements. Nothing from the
# research track (src/, bench/, tools/) is involved.
#
# Build from the REPOSITORY ROOT, not from this directory:
#
#   docker build -f repro/Dockerfile -t map-ap .
#   docker run --rm map-ap                    # full reproduction, ~1 min
#   docker run --rm map-ap ./pi 40            # digits of pi
#   docker run --rm map-ap ./add_scaling      # addition scaling curve
#
# The image pins Ubuntu 24.04 and the distribution's gcc. Results do not
# depend on either: cycle counts are produced by a counter inside the
# simulator, not measured against a clock, so any conforming C compiler
# yields identical numbers. Verified with gcc 13 and clang 18.
# ---------------------------------------------------------------------------
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential clang perl python3 python3-mpmath ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
COPY archive /work/archive
COPY repro   /work/repro

# Line endings: the repository may be checked out on Windows with CRLF.
RUN sed -i 's/\r$//' repro/build.sh repro/verify/verify_pi.py repro/verify/reproduce.sh \
    && chmod +x repro/build.sh repro/verify/verify_pi.py repro/verify/reproduce.sh

RUN ./repro/build.sh repro/bench/pi.cpp             pi \
    && ./repro/build.sh repro/bench/add_scaling.cpp add_scaling

RUN ln -s /work/repro/verify/reproduce.sh /usr/local/bin/reproduce

CMD ["reproduce"]
