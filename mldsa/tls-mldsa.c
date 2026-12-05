/*
 * Copyright (c) 2026 Todd T. Fries <todd@fries.net>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

/*
 * tls-mldsa — draft-ietf-tls-mldsa-06 section 3.2, as written on 2026-12-05.
 *
 * A CertificateVerify signature is ML-DSA.Sign / ML-DSA.Verify (FIPS 204)
 * over the RFC 9846 section 4.5.2 content. The FIPS 204 context string is
 * empty. That context is not the TLS context string; the TLS context string
 * is inside the message.
 *
 * Ranks, code points, and RFC 9881 OIDs:
 *   ML-DSA-44  0x0904  2.16.840.1.101.3.4.3.17  pk 1312  sig 2420
 *   ML-DSA-65  0x0905  2.16.840.1.101.3.4.3.18  pk 1952  sig 3309
 *   ML-DSA-87  0x0906  2.16.840.1.101.3.4.3.19  pk 2592  sig 4627
 *
 * This LibreSSL builds the signature in hedged mode, so two signatures of
 * the same message differ. The check is verify, not a fixed test vector.
 * The symbols are local in libcrypto.so. Link /usr/lib/libcrypto.a and
 * compile with -DLIBRESSL_NEXT_API. This does not register the code points
 * in libssl and does not produce an X.509 certificate.
 *
 * Usage: tls-mldsa --self-test
 * Exit 0 on success, 1 on a failed check, 2 on usage.
 */

#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <openssl/mldsa.h>

#define SIGALG_MLDSA44 0x0904
#define SIGALG_MLDSA65 0x0905
#define SIGALG_MLDSA87 0x0906

static const char server_ctx[] = "TLS 1.3, server CertificateVerify";
static const char client_ctx[] = "TLS 1.3, client CertificateVerify";

static int
expect_sizes(int rank, size_t pk_len, size_t sig_len)
{
	if (rank == MLDSA44_RANK)
		return pk_len == 1312 && sig_len == 2420;
	if (rank == MLDSA65_RANK)
		return pk_len == 1952 && sig_len == 3309;
	if (rank == MLDSA87_RANK)
		return pk_len == 2592 && sig_len == 4627;
	return 0;
}

/* RFC 9846 section 4.5.2. transcript is the transcript hash. */
static uint8_t *
cert_verify_content(int server, const uint8_t *transcript, size_t transcript_len,
    size_t *out_len)
{
	const char *ctx = server ? server_ctx : client_ctx;
	size_t ctx_len = strlen(ctx);
	size_t len = 64 + ctx_len + 1 + transcript_len;
	uint8_t *msg = malloc(len);

	if (msg == NULL)
		return NULL;
	memset(msg, 0x20, 64);
	memcpy(msg + 64, ctx, ctx_len);
	msg[64 + ctx_len] = 0;
	memcpy(msg + 64 + ctx_len + 1, transcript, transcript_len);
	*out_len = len;
	return msg;
}

static int
round_trip(int rank, uint16_t scheme)
{
	MLDSA_private_key *sk = NULL;
	MLDSA_public_key *pk = NULL;
	uint8_t *encoded_pk = NULL, *seed = NULL, *sig = NULL, *msg = NULL;
	size_t pk_len = 0, seed_len = 0, sig_len = 0, msg_len = 0;
	uint8_t transcript[32];
	int ok = 0;

	memset(transcript, 0x01, sizeof(transcript));
	sk = MLDSA_private_key_new(rank);
	pk = MLDSA_public_key_new(rank);
	if (sk == NULL || pk == NULL)
		goto done;
	if (!MLDSA_generate_key(sk, &encoded_pk, &pk_len, &seed, &seed_len))
		goto done;
	if (seed == NULL || seed_len != 32)
		goto done;
	msg = cert_verify_content(scheme == SIGALG_MLDSA87 ? 0 : 1,
	    transcript, sizeof(transcript), &msg_len);
	if (msg == NULL)
		goto done;
	/* RFC 9846 section 4.5.2 example: 64 octets of 0x20, then the context. */
	if (msg[0] != 0x20 || msg[63] != 0x20 || msg[64] != 'T')
		goto done;
	if (!MLDSA_sign(sk, msg, msg_len, NULL, 0, &sig, &sig_len))
		goto done;
	if (!expect_sizes(rank, pk_len, sig_len)) {
		warnx("rank %d size pk %zu sig %zu", rank, pk_len, sig_len);
		goto done;
	}
	if (!MLDSA_public_from_private(sk, pk))
		goto done;
	if (!MLDSA_verify(pk, sig, sig_len, msg, msg_len, NULL, 0))
		goto done;
	/* A non-empty FIPS context is a different signature. */
	if (MLDSA_verify(pk, sig, sig_len, msg, msg_len,
	    (const uint8_t *)"x", 1))
		goto done;
	sig[0] ^= 0x01;
	if (MLDSA_verify(pk, sig, sig_len, msg, msg_len, NULL, 0))
		goto done;
	ok = 1;
	printf("rank %d scheme 0x%04x pk %zu sig %zu\n",
	    rank, scheme, pk_len, sig_len);

done:
	freezero(sig, sig_len);
	freezero(msg, msg_len);
	freezero(seed, seed_len);
	freezero(encoded_pk, pk_len);
	MLDSA_public_key_free(pk);
	MLDSA_private_key_free(sk);
	return ok;
}

int
main(int argc, char **argv)
{
	if (argc != 2 || strcmp(argv[1], "--self-test") != 0) {
		fprintf(stderr, "usage: tls-mldsa --self-test\n");
		return 2;
	}
	if (!round_trip(MLDSA44_RANK, SIGALG_MLDSA44) ||
	    !round_trip(MLDSA65_RANK, SIGALG_MLDSA65) ||
	    !round_trip(MLDSA87_RANK, SIGALG_MLDSA87)) {
		warnx("self-test failed");
		return 1;
	}
	return 0;
}
