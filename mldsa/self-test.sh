#!/bin/sh
# Build tls-mldsa against the static libcrypto and run its draft self-test.
# The ML-DSA symbols are local in libcrypto.so, so the shared library is not enough.
set -eu
cd "$(dirname "$0")"
out=$(mktemp /tmp/tls-mldsa.XXXXXXXX)
trap 'rm -f "$out"' EXIT
cc -DLIBRESSL_NEXT_API -Wall -Werror -o "$out" tls-mldsa.c /usr/lib/libcrypto.a
"$out" --self-test
