# session-state

handbook_index_last: 2026-10-29
ingested: 2026-12-04T15:18:37-0600
note: Full read of agent-core index, load-protocol, behavior, values, doctrine, frugality, data, autonomy, coordination, threads, pointer/AGENTS.md, and AI-CRIBNOTES-seed. No earlier session-state in this repo. Delta base is the handbook index date 2026-10-29. Project crib AI-CRIBNOTES.txt ingested the same day. Pointer installed as AGENTS.md with harness symlinks. No push. Threads convention read; no tag opened.

## 2026-12-04 15:18 CST

Installed the agent-core pointer. Local clone path is `/home/todd/git/sw/agent-core`. `/home/box/git/sw/agent-core` is absent on this host. `~/bin/showcert` is a symlink to this repo's `certs`. `~/bin/showcert.s_client` left in place.

## 2026-12-05

Pinned draft-ietf-tls-mldsa-06. `mldsa/tls-mldsa.c` round-trips ML-DSA-44, ML-DSA-65, and ML-DSA-87 over the RFC 9846 CertificateVerify content. `perl certs --self-test` prints `audit checks 61`. `mldsa/check-draft.sh` reports the pin still current. No change to `/usr/src` and no install into the running libssl.
