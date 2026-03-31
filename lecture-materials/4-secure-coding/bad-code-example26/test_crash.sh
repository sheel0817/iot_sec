#!/usr/bin/env bash
set -euo pipefail


# Oversized input reliably triggers the vulnerable strcpy into a 16-byte buffer.
payload=$(printf 'AAABCKISSAKAVELEETIKAPUITAPITKINTAIVAASENAIKAPITAINPUTAAAAA')

echo "Running sanitized binary with oversized input to force a crash..."
./bad_code_example26-gcc-sanitize "$payload" 1
