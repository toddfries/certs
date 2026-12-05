#!/bin/sh
# Compare the pinned draft-ietf-tls-mldsa revision with the IETF datatracker.
# Exit 0 when the pin is still current, 1 when a newer revision is on the page,
# 2 when the page cannot be read.
set -eu
cd "$(dirname "$0")"
pin=$(awk -F': ' '$1 == "revision" { print $2; exit }' PIN)
page=$(mktemp /tmp/tls-mldsa-draft.XXXXXXXX)
trap 'rm -f "$page"' EXIT
if ! ftp -o "$page" -M https://datatracker.ietf.org/doc/draft-ietf-tls-mldsa/ >/dev/null 2>&1; then
	echo "cannot read datatracker" >&2
	exit 2
fi
newest=$(grep -o 'draft-ietf-tls-mldsa-[0-9][0-9]*' "$page" | sed 's/.*-//' | sort -n | tail -1)
if [ -z "$newest" ]; then
	echo "no revision on datatracker page" >&2
	exit 2
fi
if [ "$newest" -gt "$pin" ]; then
	echo "pinned revision $pin, datatracker has $newest"
	exit 1
fi
echo "pinned revision $pin still current"
exit 0
