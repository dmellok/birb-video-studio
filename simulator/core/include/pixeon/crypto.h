/*
 * birb.chat cryptography (PROTOCOL.md section 3): room keys, room tags, sealing
 * and the identity key. A thin layer over mbedTLS.
 */
#pragma once
#include <stddef.h>
#include <stdint.h>

#define PX_KEY 32
#define PX_SEAL_TAG 16

void px_sha256(const void *data, size_t n, uint8_t out[32]);
void px_hmac(const uint8_t *key, size_t key_len, const void *data, size_t n, uint8_t out[32]);
void px_hkdf(const void *salt, size_t salt_len, const void *ikm, size_t ikm_len,
             const void *info, size_t info_len, uint8_t *out, size_t out_len);

/* Trim, whitespace runs to '-', lowercase ASCII, 20 bytes at most. Returns the length. */
size_t px_room_normalise(const char *in, char out[21]);

/* The three ways a room gets its secret. Names must already be normalised. */
void px_room_secret_public(const char *name, uint8_t secret[PX_KEY]);
#define PX_GROUP_ROUNDS 10000
void px_room_secret_group(const char *name, const char *passphrase, uint8_t secret[PX_KEY]);
void px_room_secret_direct(const uint8_t shared[32], const uint8_t pub_a[32], const uint8_t pub_b[32], uint8_t secret[PX_KEY]);

/*
 * The keys derived from a room secret. A mailbox is given `tag` and nothing
 * else: enough to tell which room a frame belongs to, not enough to read a
 * message, write one, or acknowledge one.
 */
typedef struct { uint8_t enc[PX_KEY], tag[PX_KEY], ack[PX_KEY]; } px_room_keys_t;
void px_room_keys(const uint8_t secret[PX_KEY], px_room_keys_t *keys);
void px_room_tag(const uint8_t k_tag[PX_KEY], const uint8_t eid[6], uint8_t tag[4]);

/* ChaCha20-Poly1305. `out` receives n + PX_SEAL_TAG bytes. */
void px_seal(const uint8_t key[PX_KEY], const uint8_t nonce[12], const void *aad, size_t aad_len,
             const uint8_t *plain, size_t n, uint8_t *out);
/* `out` receives n - PX_SEAL_TAG bytes. Returns 0, or -1 if the message is not authentic. */
int px_open(const uint8_t key[PX_KEY], const uint8_t nonce[12], const void *aad, size_t aad_len,
            const uint8_t *sealed, size_t n, uint8_t *out);

/* X25519 identity. `priv` is 32 random bytes. */
int px_x25519_public(const uint8_t priv[32], uint8_t pub[32]);
int px_x25519_shared(const uint8_t priv[32], const uint8_t peer_pub[32], uint8_t shared[32]);
void px_key_id(const uint8_t pub[32], uint8_t key_id[8]);
