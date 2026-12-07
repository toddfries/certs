# Future todo

## ML-DSA server, then the LibreSSL client

Parked 2026-12-07. Do not install a patched libcrypto or libssl on this host. `certs` can keep naming the algorithms while the handshake change waits for a safe fallback.

A signature scheme the client did not offer is skipped. A certificate slot is skipped only when another loaded certificate can still complete the handshake. An ML-DSA-only server has no fallback. A CertificateVerify this stack cannot parse fails the client, so `0x0904`, `0x0905`, and `0x0906` stay out of ClientHello until verify works.

1. Server. Read an RFC 9881 public key, sign with FIPS 204 and an empty context, and select that certificate only when the client offered the matching scheme: ML-DSA-44 `0x0904`, ML-DSA-65 `0x0905`, ML-DSA-87 `0x0906`. Otherwise keep the current choice, ECC then RSA.
2. Client. Advertise those three numbers and verify the peer certificate and CertificateVerify with the same empty context.
3. Leave the patch uninstalled until a client that does not offer ML-DSA still finishes on the classical certificate.

RFC 9881 certificate OIDs and the TLS scheme numbers are separate registries. This LibreSSL has no `signature_algorithms_cert` path. httpd still has one primary keypair, plus extra keypairs taken from other host blocks.
