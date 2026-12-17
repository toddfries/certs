# session-state

handbook_index_last: 2026-10-29
ingested: 2026-12-04T15:18:37-0600
note: Full read of agent-core index, load-protocol, behavior, values, doctrine, frugality, data, autonomy, coordination, threads, pointer/AGENTS.md, and AI-CRIBNOTES-seed. No earlier session-state in this repo. Delta base is the handbook index date 2026-10-29. Project crib AI-CRIBNOTES.txt ingested the same day. Pointer installed as AGENTS.md with harness symlinks. No push. Threads convention read; no tag opened.

## 2026-12-04 15:18 CST

Installed the agent-core pointer. Local clone path is `/home/todd/git/sw/agent-core`. `/home/box/git/sw/agent-core` is absent on this host. `~/bin/showcert` is a symlink to this repo's `certs`. `~/bin/showcert.s_client` left in place.

## 2026-12-05

Pinned draft-ietf-tls-mldsa-06. `mldsa/tls-mldsa.c` round-trips ML-DSA-44, ML-DSA-65, and ML-DSA-87 over the RFC 9846 CertificateVerify content. `perl certs --self-test` prints `audit checks 61`. `mldsa/check-draft.sh` reports the pin still current. No change to `/usr/src` and no install into the running libssl.

## 2026-12-07

An unknown client signature scheme is skipped. A certificate slot is skipped only when another certificate can finish the handshake. CertificateVerify with an unimplemented scheme fails the client. Full ML-DSA support stays in `future-todo.md`: server first (RFC 9881 key, empty FIPS context, slot used only for 0x0904/05/06, else ECC then RSA), then the LibreSSL client. Do not install it. `-v` prints signature algorithm, issuer, subject, public key algorithm and size, and one line per X.509v3 extension. An SCT list is one `X509v3 SCT <name>: <value>` line per field. `perl certs --self-test` prints `audit checks 63`. The manual is `certs.1`. Origin is `toddgit@scm0.fdh.bz:fdh/certs`. Do not push to `fdh/hbe.git`.

## 2026-12-07 (key exchange group)

`-v` prints `Key Exchange Group <name>` after the `alias` lines, just above the security advice. The group comes from the IO::Socket::SSL message callback (`$ssl->set_msg_callback`), not `Net::SSLeay::set_msg_callback` on the IO::Socket::SSL object, which crashed in testing. TLS 1.3 reads key_share 0x0033 from the last ServerHello. TLS 1.2 reads the named curve from an ECDHE ServerKeyExchange. The group is not a snapshot field. It is an advice fact only with `-a`. `perl certs --self-test` prints `audit checks 95` on a Linux host (OpenSSL 3.5) before the audit peel. The SCT timestamp check now accepts the milliseconds that OpenSSL prints.

## 2026-12-17

`-a` is audit mode on `certs` and `showcert`. A poll without `-a` is one handshake. With `-a`, each successful host is probed again: for every protocol version this library can construct, the remaining cipher list is offered, the one suite the server selects is removed, and the offer repeats until the handshake fails. A multi-name refusal is split. Groups are peeled the same way on the highest accepted version. Advice uses the rule tokens (`x25519`, `secp256r1`), not the verbose names. A probe failure does not fail the host. `perl certs --self-test` prints `audit checks 104` on this OpenBSD host. Went well: mail0's CBC, static RSA, Camellia, and 3DES landed in Remove as able soon. Do better: groups are peeled only on the highest accepted version, so a group offered solely on a lower version is not listed. A name printed as `N` is not printed again as `A`.
